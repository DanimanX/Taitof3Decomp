/* ROM 0x006CA2: AI special/normal move selection for character 1 (jump-table entry 1). */
#include "kk_auto.h"

/* ROM 0x007408: read input edge bits 6..4 of A2+0x66/0x67 into D0.w. */
static void sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 7u); /* 0x007408..0x007414 */
    uint16_t d1 = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 7u); /* 0x00740C..0x007418 */

    d0 ^= d1;                                      /* 0x00741C eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x00741E rts */
}

/* ROM 0x007420: read input edge bits 2..0 of A2+0x68/0x69 into D0.w. */
static void sKk_007420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)(rd8(m, a2 + 0x68u) & 7u); /* 0x007420..0x007428 */
    uint16_t d1 = (uint16_t)(rd8(m, a2 + 0x69u) & 7u); /* 0x007424..0x00742C */

    d0 ^= d1;                                      /* 0x007430 eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x007432 rts */
}

/* ROM 0x007434: remap D7.w via ROM table at 0x007440. */
static void sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)((uint16_t)r->d[7] * 2u); /* 0x007434 add.w d7, d7 */
    uint16_t v = rd16(m, 0x007440u + (uint32_t)(int32_t)idx) & 0x00FFu; /* 0x007436..0x00743A */

    r->d[7] = (r->d[7] & 0xFFFF0000u) | v;
    r->a[7] += 4u;                                 /* 0x00743E rts */
}

/* ROM 0x00747E: check upper-nibble bits 2..1 == 6 on A2+0x66 and 0 on A2+0x67. */
static void sKk_00747E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 6u); /* 0x00747E..0x00748A */
    uint16_t d1 = (uint16_t)(rd8(m, a2 + 0x67u) >> 4);         /* 0x007482..0x007488 */

    if (d0 != 6u) {                                /* 0x00748E..0x007492 */
        r->d[0] = 0u;                              /* 0x0074BA moveq #$0, d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[7] += 4u;                             /* 0x0074BC rts */
        return;
    }
    d1 &= 6u;                                      /* 0x007494 andi.w #$6, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 != 0u) {                                /* 0x007498 bne.b $74ba */
        r->d[0] = 0u;                              /* 0x0074BA moveq #$0, d0 */
        r->a[7] += 4u;
        return;
    }
    d0 ^= d1;                                      /* 0x00749A eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                 /* 0x00749C rts */
}

/* ROM 0x007882: shared charge-move checker (D1=forward bit, D2=back bit, D0.w=charge frames). */
static void sKk_007882(const f3mem_t *m, f3regs_t *r, uint32_t d1, uint32_t d2)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t w;

    if (rd8(m, a2 + 2u) & 0x80u) {                 /* 0x007882 btst.b #$7, $2(a2) */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x0078BC moveq #$ff, d0 */
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[7] += 4u;                             /* 0x0078BE rts */
        return;
    }

    d4 = (d4 & 0xFFFF0000u) | 7u;                  /* 0x00788A move.w #$7, d4 */
    a0 = rd32(m, a2 + 0x70u);                      /* 0x00788E movea.l $70(a2), a0 */
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0));        /* 0x007892..0x007894 */
        d3 = (d3 & 0xFFFFFF00u) | b;
        if ((d3 >> (d2 & 31u)) & 1u)               /* 0x007896 btst.l d2, d3 */
            break;
        a0 += 1u;                                  /* 0x00789A addq.w #$1, a0 */
        w = (uint16_t)((uint16_t)d4 - 1u);         /* 0x00789C dbra d4, $7892 */
        d4 = (d4 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                 /* 0x0078BC moveq #$ff, d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 0x0Au;                                   /* 0x0078A2 adda.w #$a, a0 */
    d0 = (uint16_t)(d0 - 0x0Au);                   /* 0x0078A6 subi.w #$a, d0 */
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0));        /* 0x0078AA..0x0078AC */
        d3 = (d3 & 0xFFFFFF00u) | b;
        if (((d3 >> (d1 & 31u)) & 1u) == 0u) {     /* 0x0078AE..0x0078B0 */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x0078BC moveq #$ff, d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
        a0 += 1u;                                  /* 0x0078B2 addq.w #$1, a0 */
        d0 = (uint16_t)(d0 - 1u);                  /* 0x0078B4 dbra d0, $78aa */
        if (d0 == 0xFFFFu) {
            r->d[0] = 1u;                          /* 0x0078B8 moveq #$1, d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;                         /* 0x0078BA rts */
            return;
        }
    }
}

/* ROM 0x007864: check down-up charge input. */
static void sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    sKk_007882(m, r, 1u, 0u);                       /* 0x007864..0x007868 */
}

/* ROM 0x007904: match directional sequence + hold count in A2+0x70 ring buffer. */
static void sKk_007904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t opp = rd32(m, a2 + 0x6Cu);
    uint32_t opp_x = rd32(m, opp + 4u);            /* 0x007904 move.l ([$6c, a2], $4), d0 */
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = opp_x;
    uint32_t d1 = r->d[1];
    uint16_t w;

    if ((int32_t)opp_x <= (int32_t)rd32(m, a2 + 4u)) /* 0x00790C..0x007910 */
        a1 = a0;                                   /* 0x007912 movea.l a0, a1 */

    d0 = (d0 & 0xFFFF0000u) | 9u;                  /* 0x007920 move.w #$9, d0 */
    a0 = rd32(m, a2 + 0x70u);                      /* 0x007924 movea.l $70(a2), a0 */
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu; /* 0x007928..0x00792C */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1))                       /* 0x007930..0x007932 */
            break;
        a0 += 1u;                                  /* 0x007934 addq.w #$1, a0 */
        w = (uint16_t)((uint16_t)d0 - 1u);         /* 0x007936 dbra d0, $7928 */
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x00793A rts */
            return;
        }
    }

    a0 += 1u;                                      /* 0x00793C addq.w #$1, a0 */
    a1 += 1u;                                      /* 0x00793E addq.w #$1, a1 */
    d0 = 9u;                                       /* 0x007940 moveq #$9, d0 */
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu; /* 0x007942..0x007946 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {                     /* 0x00794A..0x00794C */
            a0 += 1u;                              /* 0x007956 addq.w #$1, a0 */
            a1 += 1u;                              /* 0x007958 addq.w #$1, a1 */
            d0 = 9u;                               /* 0x00795A moveq #$9, d0 */
            if ((int8_t)rd8(m, a1) < 0)            /* 0x00795C..0x00795E */
                break;
            continue;
        }
        a0 += 1u;                                  /* 0x00794E addq.w #$1, a0 */
        w = (uint16_t)((uint16_t)d0 - 1u);         /* 0x007950 dbra d0, $7942 */
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x007954 rts */
            return;
        }
    }

    a0 += 0x0Au;                                   /* 0x007960 adda.w #$a, a0 */
    a1 += 1u;                                      /* 0x007964 addq.w #$1, a1 */
    d0 = (uint32_t)rd8(m, a1);                     /* 0x007966..0x007968 moveq #0,d0 ; move.b (a1)+,d0 */
    a1 += 1u;
    w = (uint16_t)((uint16_t)d0 - 0x0Bu);          /* 0x00796A subi.w #$b, d0 */
    d0 = (d0 & 0xFFFF0000u) | w;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu; /* 0x00796E..0x007972 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b != rd8(m, a1)) {                     /* 0x007976..0x007978 */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x007984 moveq #$ff, d0 */
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x007986 rts */
            return;
        }
        a0 += 1u;                                  /* 0x00797A addq.w #$1, a0 */
        w = (uint16_t)((uint16_t)d0 - 1u);         /* 0x00797C dbra d0, $796e */
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = 0u;                          /* 0x007980 moveq #$0, d0 */
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x007982 rts */
            return;
        }
    }
}

int Kk_006CA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22 &&    /* 0x006CA2..0x006CA8 */
        (int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0 && /* 0x006CAA..0x006CB2 */
        (int8_t)rd8(m, rd32(m, a2 + 0x30u) + 1u) >= 0) { /* 0x006CB4..0x006CBC */
        push_long(m, r, 0x00006CC2u);              /* 0x006CBE jsr $747e(pc) */
        sKk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {             /* 0x006CC2 beq.b $6ce2 */
            r->a[0] = 0x00006AF3u;                 /* 0x006CC4 lea.l $6af3(pc), a0 */
            r->a[1] = 0x00006AF9u;                 /* 0x006CC8 lea.l $6af9(pc), a1 */
            push_long(m, r, 0x00006CD0u);          /* 0x006CCC jsr $7904(pc) */
            sKk_007904(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006CD0..0x006CD2 */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006CD4 */
                wr16(m, a2 + 0x58u, 0x0042u);      /* 0x006CDA */
                r->a[7] += 4u;                     /* 0x006CE0 rts */
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006CE6u);                  /* 0x006CE2 jsr $7408(pc) */
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x006CE6 beq.b $6d5a */
        uint16_t d7w = (uint16_t)r->d[0];
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;   /* 0x006CE8 move.w d0, d7 */
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0 && /* 0x006CEA..0x006CF2 */
            (int8_t)rd8(m, rd32(m, a2 + 0x30u) + 1u) >= 0) { /* 0x006CF4..0x006CFC */
            uint16_t d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu; /* 0x006CFE..0x006D04 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 == 0u)                          /* 0x006D08 beq.w $6d5a */
                goto L_6D5A;
            push_long(m, r, 0x00006D10u);          /* 0x006D0C jsr $7864(pc) */
            sKk_007864(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006D10..0x006D12 */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006D16 */
                wr16(m, a2 + 0x58u, 0x002Eu);      /* 0x006D1C */
                push_long(m, r, 0x00006D26u);      /* 0x006D22 jsr $7434(pc) */
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006D26 */
                r->a[7] += 4u;                     /* 0x006D2A rts */
                return 0;
            }
        }
        {
            uint16_t d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu; /* 0x006D2C..0x006D32 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 != 0u) {                        /* 0x006D36 beq.w $6a6e */
                push_long(m, r, 0x00006D3Eu);      /* 0x006D3A jsr $786a(pc) */
                if (Kk_00786A(m, r) < 0)
                    return -1;
                if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006D3E..0x006D40 */
                    wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006D44 */
                    wr16(m, a2 + 0x58u, 0x0033u);  /* 0x006D4A */
                    push_long(m, r, 0x00006D54u);  /* 0x006D50 jsr $7434(pc) */
                    sKk_007434(m, r);
                    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006D54 */
                    r->a[7] += 4u;                 /* 0x006D58 rts */
                    return 0;
                }
            }
        }
        r->a[7] += 4u;                             /* 0x006A6E rts */
        return 0;
    }

L_6D5A:
    push_long(m, r, 0x00006D5Eu);                  /* 0x006D5A jsr $7420(pc) */
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x006D5E beq.w $6a6e */
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;   /* 0x006D62 move.w d0, d7 */
        d0 = rd16(m, 0x006B8Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu; /* 0x006D64..0x006D6A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {                            /* 0x006D6E beq.w $6d92 */
            push_long(m, r, 0x00006D76u);          /* 0x006D72 jsr $786a(pc) */
            if (Kk_00786A(m, r) < 0)
                return -1;
            if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006D76..0x006D78 */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006D7C */
                wr16(m, a2 + 0x58u, 0x0038u);      /* 0x006D82 */
                push_long(m, r, 0x00006D8Cu);      /* 0x006D88 jsr $7434(pc) */
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006D8C */
                r->a[7] += 4u;                     /* 0x006D90 rts */
                return 0;
            }
        }
        d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu; /* 0x006D92..0x006D98 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {                            /* 0x006D9C beq.w $6a6e */
            push_long(m, r, 0x00006DA4u);          /* 0x006DA0 jsr $7864(pc) */
            sKk_007864(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006DA4..0x006DA6 */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006DAA */
                wr16(m, a2 + 0x58u, 0x003Du);      /* 0x006DB0 */
                push_long(m, r, 0x00006DBAu);      /* 0x006DB6 jsr $7434(pc) */
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006DBA */
            }
        }
    }
    r->a[7] += 4u;                                 /* 0x006DBE / 0x006A6E rts */
    return 0;
}
