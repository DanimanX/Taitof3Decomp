/* ROM 0x00702E: check fighter special-move inputs (0x00749E/0x007904, 0x007408/0x007864/0x00786A, 0x007420/0x0078C8) and set move ID at A2+0x58 with bit 5 of A2+1.
 * ROM 0x0070C2: Ghidra's separate entry for the displacement word ($0058) of the add.w d7,$58(a2) at 0x0070C0, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x007408: edge-detect upper 3 bits of A2+0x66 vs A2+0x67. */
static int sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b0 = (uint8_t)(rd8(m, a2 + 0x66u) >> 4);                /* 0x007408, 0x007410 */
    uint8_t b1 = (uint8_t)(rd8(m, a2 + 0x67u) >> 4);                /* 0x00740C, 0x007412 */
    uint16_t d0w = (uint16_t)(b0 & 7u);                            /* 0x007414 */
    uint16_t d1w = (uint16_t)(b1 & 7u);                            /* 0x007418 */
    d0w ^= d1w;                                                    /* 0x00741C eor.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                                 /* 0x00741E rts */
    return 0;
}

/* ROM 0x007420: edge-detect lower 3 bits of A2+0x68 vs A2+0x69. */
static int sKk_007420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)(rd8(m, a2 + 0x68u) & 7u);            /* 0x007420, 0x007428 */
    uint16_t d1w = (uint16_t)(rd8(m, a2 + 0x69u) & 7u);            /* 0x007424, 0x00742C */
    d0w ^= d1w;                                                    /* 0x007430 eor.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                                 /* 0x007432 rts */
    return 0;
}

/* ROM 0x007434: map button mask D7.w through word table at 0x007440. */
static int sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)((r->d[7] & 0xFFFFu) << 1);           /* 0x007434 add.w d7,d7 */
    d7w = rd16(m, 0x00007440u + (uint32_t)(int16_t)d7w) & 0x00FFu; /* 0x007436..0x00743A */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[7] += 4u;                                                 /* 0x00743E rts */
    return 0;
}

/* ROM 0x007864: check down-to-up charge motion in input history A2+0x70 (tail shared with 0x007882). */
static int sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d1 = 1u;                                              /* 0x007864 moveq #$1,d1 */
    uint32_t d2 = 0u;                                              /* 0x007866 moveq #$0,d2 */
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a0;
    uint16_t d0w = (uint16_t)r->d[0];

    r->d[1] = d1;
    r->d[2] = d2;
    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x007882..0x007888 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x0078BC (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d4 = (d4 & 0xFFFF0000u) | 0x0007u;                             /* 0x00788A move.w #$7,d4 */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00788E movea.l $70(a2),a0 */
    for (;;) {
        d3 = (d3 & 0xFFFFFF00u) | (uint8_t)(~rd8(m, a0));          /* 0x007892..0x007894 */
        if ((d3 & (1u << d2)) != 0u) {                             /* 0x007896..0x007898 */
            break;
        }
        a0 += 1u;                                                  /* 0x00789A */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d4 - 1u);             /* 0x00789C dbra d4,$7892 */
        if ((uint16_t)d4 == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC */
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x0078BE rts */
            return 0;
        }
    }

    a0 += 0x0Au;                                                   /* 0x0078A2 adda.w #$a,a0 */
    d0w = (uint16_t)(d0w - 0x0Au);                                 /* 0x0078A6 subi.w #$a,d0 */
    for (;;) {
        d3 = (d3 & 0xFFFFFF00u) | (uint8_t)(~rd8(m, a0));          /* 0x0078AA..0x0078AC */
        if ((d3 & (1u << d1)) == 0u) {                             /* 0x0078AE..0x0078B0 */
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC (no capture reaches it yet, not counted) */
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;
            return 0;
        }
        a0 += 1u;                                                  /* 0x0078B2 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x0078B4 dbra d0,$78aa */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 1u;                                                  /* 0x0078B8 moveq #$1,d0 */
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0078BA rts */
    return 0;
}

/* ROM 0x0078C8: check button mash count >= D0.w for mask D1.b in button history A2+0x74. */
static int sKk_0078C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + 0x74u);                             /* 0x0078C8 movea.l $74(a2),a0 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3;
    uint32_t d4;
    uint32_t d5;
    uint16_t d0w;

    r->a[0] = a0;
    if (rd8(m, r->a[5] + 0x139Au) != 0u || (rd8(m, a2 + 2u) & 0x80u) != 0u) { /* 0x0078CC..0x0078D8 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x0078FC (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d5 = (r->d[5] & 0xFFFF0000u) | (uint16_t)r->d[0];              /* 0x0078DA move.w d0,d5 */
    d3 = 0u;                                                       /* 0x0078DC moveq #$0,d3 */
    d4 = 0u;                                                       /* 0x0078DE moveq #$0,d4 */
    d0w = 0x003Bu;                                                 /* 0x0078E0 move.w #$3b,d0 */
    for (;;) {
        uint8_t b = (uint8_t)((uint8_t)(~rd8(m, a0++)) & (uint8_t)d1); /* 0x0078E4..0x0078E8 */
        d2 = (d2 & 0xFFFFFF00u) | b;
        if (b != (uint8_t)d3) {                                    /* 0x0078EA..0x0078EC */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d4 + 1u);         /* 0x0078EE addq.w #$1,d4 */
            if ((int16_t)d4 >= (int16_t)d5) {                      /* 0x0078F0..0x0078F2 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                r->d[2] = d2;
                r->d[3] = d3;
                r->d[4] = d4;
                r->d[5] = d5;
                r->a[0] = a0;
                r->a[7] += 4u;                                     /* 0x0078FA rts */
                return 0;
            }
            d3 = (d3 & 0xFFFFFF00u) | b;                           /* 0x0078F4 move.b d2,d3 */
        }
        d0w = (uint16_t)(d0w - 1u);                                /* 0x0078F6 dbra d0,$78e4 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 0xFFFFFFFFu;                                         /* 0x0078FC (no capture reaches it yet, not counted) */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x007904: match directional motion sequence A0 (left-facing) / A1 (right-facing) against A2+0x70 history. */
static int sKk_007904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);               /* 0x007904 move.l ([$6c,a2],$4),d0 */
    uint32_t d1 = r->d[1];
    uint16_t d0w;

    if ((int32_t)d0 <= (int32_t)rd32(m, a2 + 4u)) {                /* 0x00790C..0x007910 cmp.l $4(a2),d0 ; bgt.b $7920 */
        a1 = a0;                                                   /* 0x007912 movea.l a0,a1 */
    }

    d0w = 0x0009u;                                                 /* 0x007920 move.w #$9,d0 */
    d0 = (d0 & 0xFFFF0000u) | d0w;
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x007924 movea.l $70(a2),a0 */
    for (;;) {
        uint8_t b = (uint8_t)((uint8_t)(~rd8(m, a0)) & 0x0Fu);     /* 0x007928..0x00792C */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {                                     /* 0x007930..0x007932 */
            break;
        }
        a0 += 1u;                                                  /* 0x007934 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x007936 dbra d0,$7928 */
        if (d0w == 0xFFFFu) {
            r->d[0] = (d0 & 0xFFFF0000u) | d0w;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                                         /* 0x00793A (no capture reaches it yet, not counted) */
            return 0;
        }
    }

    do {
        a0 += 1u;                                                  /* 0x00793C / 0x007956 */
        a1 += 1u;                                                  /* 0x00793E / 0x007958 */
        d0 = 0x00000009u;                                          /* 0x007940 / 0x00795A moveq #$9,d0 */
        d0w = 0x0009u;
        if ((int8_t)rd8(m, a1) < 0) {                              /* 0x00795C..0x00795E (checked after first iter) */
            break;
        }
        for (;;) {
            uint8_t b = (uint8_t)((uint8_t)(~rd8(m, a0)) & 0x0Fu); /* 0x007942..0x007946 */
            d1 = (d1 & 0xFFFFFF00u) | b;
            if (b == rd8(m, a1)) {                                 /* 0x00794A..0x00794C */
                break;
            }
            a0 += 1u;                                              /* 0x00794E */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x007950 dbra d0,$7942 */
            if (d0w == 0xFFFFu) {
                r->d[0] = (d0 & 0xFFFF0000u) | d0w;
                r->d[1] = d1;
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[7] += 4u;                                     /* 0x007954 (no capture reaches it yet, not counted) */
                return 0;
            }
        }
    } while (1);

    a0 += 0x0Au;                                                   /* 0x007960 adda.w #$a,a0 */
    a1 += 1u;                                                      /* 0x007964 addq.w #$1,a1 */
    d0w = (uint16_t)((uint16_t)rd8(m, a1++) - 0x000Bu);            /* 0x007966..0x00796A */
    for (;;) {
        uint8_t b = (uint8_t)((uint8_t)(~rd8(m, a0)) & 0x0Fu);     /* 0x00796E..0x007972 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b != rd8(m, a1)) {                                     /* 0x007976..0x007978 */
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x007984 (no capture reaches it yet, not counted) */
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return 0;
        }
        a0 += 1u;                                                  /* 0x00797A */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x00797C dbra d0,$796e */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 0u;                                                  /* 0x007980 moveq #$0,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x007982 rts */
    return 0;
}

int Kk_00702E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    uint16_t d7w;

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x0022) {                  /* 0x00702E..0x007034 cmpi.w #$22,$60(a2) ; bgt.b $705a */
        push_long(m, r, 0x0000703Au);                              /* 0x007036 jsr $749e(pc) */
        if (Kk_00749E(m, r) < 0) {
            return -1;
        }
        if ((uint16_t)r->d[0] != 0u) {                             /* 0x00703A beq.b $705a */
            r->a[0] = 0x00006B27u;                                 /* 0x00703C lea.l $6b27(pc),a0 */
            r->a[1] = 0x00006B2Fu;                                 /* 0x007040 lea.l $6b2f(pc),a1 */
            push_long(m, r, 0x00007048u);                          /* 0x007044 jsr $7904(pc) */
            if (sKk_007904(m, r) < 0) {
                return -1;
            }
            if ((int16_t)r->d[0] >= 0) {                           /* 0x007048..0x00704A tst.w d0 ; bmi.b $705a */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x00704C bset.b #$5,$1(a2) */
                wr16(m, a2 + 0x58u, 0x0049u);                      /* 0x007052 move.w #$49,$58(a2) */
                r->a[7] += 4u;                                     /* 0x007058 rts */
                return 0;
            }
        }
    }

    push_long(m, r, 0x0000705Eu);                                  /* 0x00705A jsr $7408(pc) */
    if (sKk_007408(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x00705E beq.b $70c6 */
        d7w = (uint16_t)r->d[0];                                   /* 0x007060 move.w d0,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d0w = rd16(m, 0x00006B7Cu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x007062..0x007068 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                           /* 0x00706C beq.w $708e */
            push_long(m, r, 0x00007074u);                          /* 0x007070 jsr $7864(pc) */
            if (sKk_007864(m, r) < 0) {
                return -1;
            }
            if ((int16_t)r->d[0] >= 0) {                           /* 0x007074..0x007076 tst.w d0 ; bmi.b $708e */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x007078 bset.b #$5,$1(a2) */
                wr16(m, a2 + 0x58u, 0x002Eu);                      /* 0x00707E move.w #$2e,$58(a2) */
                push_long(m, r, 0x00007088u);                      /* 0x007084 jsr $7434(pc) */
                if (sKk_007434(m, r) < 0) {
                    return -1;
                }
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x007088 add.w d7,$58(a2) */
                r->a[7] += 4u;                                     /* 0x00708C rts */
                return 0;
            }
        }
        /* 0x00708E */
        if (rd16(m, rd32(m, a2 + 0x2Cu) + 0x58u) != 0u) {          /* 0x00708E..0x007096 tst.w ([$2c,a2],$58) ; bne.w $6a6e */
            r->a[7] += 4u;                                         /* 0x006A6E (no capture reaches it yet, not counted) */
            return 0;
        }
        d0w = rd16(m, 0x00006BACu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x00709A..0x0070A0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == 0u) {                                           /* 0x0070A4 beq.w $6a6e */
            r->a[7] += 4u;                                         /* 0x006A6E (no capture reaches it yet, not counted) */
            return 0;
        }
        push_long(m, r, 0x000070ACu);                              /* 0x0070A8 jsr $786a(pc) */
        if (Kk_00786A(m, r) < 0) {
            return -1;
        }
        if ((int16_t)r->d[0] >= 0) {                               /* 0x0070AC..0x0070AE tst.w d0 ; bmi.b $70c6 */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));   /* 0x0070B0 bset.b #$5,$1(a2) */
            wr16(m, a2 + 0x58u, 0x003Eu);                          /* 0x0070B6 move.w #$3e,$58(a2) */
            push_long(m, r, 0x000070C0u);                          /* 0x0070BC jsr $7434(pc) */
            if (sKk_007434(m, r) < 0) {
                return -1;
            }
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x0070C0 add.w d7,$58(a2) */
            r->a[7] += 4u;                                         /* 0x0070C4 rts */
            return 0;
        }
    }

    /* 0x0070C6 */
    push_long(m, r, 0x000070CAu);                                  /* 0x0070C6 jsr $7420(pc) */
    if (sKk_007420(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0070CA beq.w $6a6e */
        r->a[7] += 4u;                                             /* 0x006A6E rts */
        return 0;
    }
    d7w = (uint16_t)r->d[0];                                       /* 0x0070CE move.w d0,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0028u;                   /* 0x0070D0 move.w #$28,d0 */
    push_long(m, r, 0x000070D8u);                                  /* 0x0070D4 jsr $7864(pc) */
    if (sKk_007864(m, r) < 0) {
        return -1;
    }
    if ((int16_t)r->d[0] >= 0) {                                   /* 0x0070D8..0x0070DA tst.w d0 ; bmi.b $70ea */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));       /* 0x0070DC bset.b #$5,$1(a2) */
        wr16(m, a2 + 0x58u, 0x0038u);                              /* 0x0070E2 move.w #$38,$58(a2) */
        r->a[7] += 4u;                                             /* 0x0070E8 rts */
        return 0;
    }

    /* 0x0070EA */
    if (rd16(m, rd32(m, a2 + 0x30u) + 0x5Au) == 0u) {              /* 0x0070EA..0x0070F2 tst.w ([$30,a2],$5a) ; bne.b $7120 */
        d0w = rd16(m, 0x00006B7Cu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x0070F4..0x0070FA (no capture reaches it yet, not counted) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                           /* 0x0070FE beq.w $7120 */
            push_long(m, r, 0x00007106u);                          /* 0x007102 jsr $786a(pc) */
            if (Kk_00786A(m, r) < 0) {
                return -1;
            }
            if ((int16_t)r->d[0] >= 0) {                           /* 0x007106..0x007108 */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x00710A */
                wr16(m, a2 + 0x58u, 0x0043u);                      /* 0x007110 */
                push_long(m, r, 0x0000711Au);                      /* 0x007116 */
                if (sKk_007434(m, r) < 0) {
                    return -1;
                }
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x00711A */
                r->a[7] += 4u;                                     /* 0x00711E rts */
                return 0;
            }
        }
    }

    /* 0x007120 */
    d0w = rd16(m, 0x00006B6Cu + (uint32_t)(int16_t)d7w * 2u) & 0x00FFu; /* 0x007120..0x007126 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                                               /* 0x00712A beq.w $6a6e */
        r->a[7] += 4u;                                             /* 0x006A6E (no capture reaches it yet, not counted) */
        return 0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d7w;                       /* 0x00712E move.w d7,d1 */
    push_long(m, r, 0x00007134u);                                  /* 0x007130 jsr $78c8(pc) */
    if (sKk_0078C8(m, r) < 0) {
        return -1;
    }
    if ((int16_t)r->d[0] < 0) {                                    /* 0x007134..0x007136 tst.w d0 ; bmi.w $6a6e */
        r->a[7] += 4u;                                             /* 0x006A6E (no capture reaches it yet, not counted) */
        return 0;
    }
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));           /* 0x00713A bset.b #$5,$1(a2) */
    wr16(m, a2 + 0x58u, 0x0039u);                                  /* 0x007140 move.w #$39,$58(a2) */
    push_long(m, r, 0x0000714Au);                                  /* 0x007146 jsr $7434(pc) */
    if (sKk_007434(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x00714A add.w d7,$58(a2) */
    r->a[7] += 4u;                                                 /* 0x00714E rts */
    return 0;
}
