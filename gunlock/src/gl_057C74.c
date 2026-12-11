/* ROM 0x057C74: transition boss A4 into spiral-ring phase (init sub-slots, spawn wings if needed, run 05720C tick). */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate an enemy/effect slot in 0x414208/0x418A08 and init type D3.w. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;

    push_long(m, r, r->d[7]);                                      /* 0x03A3B8 move.l d7, -(a7) */
    uint8_t tog = (uint8_t)(~rd8(m, a5 + 0x6209u));                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, tog);
    if ((int8_t)tog >= 0) {                                         /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;                                           /* 0x03A3C0 lea.l $414208.l, a1 */
        d7 = 0x002Fu;                                               /* 0x03A3C6 move.w #$2f, d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) break;                           /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
            a1 += 0x0180u;                                          /* 0x03A3CE lea.l $180(a1), a1 */
            if (d7 == 0u) {                                         /* 0x03A3D2 dbra d7, $3a3ca */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
            d7--;
        }
    } else {
        /* 0x03A3DE (no capture reaches it yet, not counted) */
        a1 = 0x00418A08u;
        d7 = 0x002Fu;
        for (;;) {
            a1 -= 0x0180u;
            if (rd16(m, a1) == 0u) break;
            if (d7 == 0u) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
            d7--;
        }
    }

    uint16_t d3 = (uint16_t)r->d[3];                                /* 0x03A3FC */
    wr16(m, a1, d3);                                                /* 0x03A3FC move.w d3, (a1) */
    wr32(m, a1 + 0x0004u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)d3 * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 0x0008u, r->d[0]);                                 /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 0x000Cu, r->d[1]);
    wr32(m, a1 + 0x0010u, r->d[2]);
    wr32(m, a1 + 0x0040u, r->d[4]);                                 /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x003Cu, 0u);                                      /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x0034u, 0u);                                      /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x003Au, 0u);                                      /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x0024u, 0x07FFu);                                 /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x0026u, 0x07FFu);                                 /* 0x03A422 move.w #$7ff, $26(a1) */

    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]);                                     /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                  /* 0x03A42C rts */
    return 0;
}

/* ROM 0x03BBAA: spawn child object type 0x0B linked to parent A4. */
static int sub_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[4] = rd32(m, a4 + 0x0046u);                                /* 0x03BBAA move.l $46(a4), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                 /* 0x03BBAE move.w d0, d4 */
    r->d[3] = 0x0000000Bu;                                          /* 0x03BBB0 moveq #$b, d3 */
    push_long(m, r, 0x0003BBB8u);                                   /* 0x03BBB2 jsr $3a3b8.l */
    if (sub_03A3B8(m, r) < 0) return -1;
    if (r->a[1] != 0u) {                                            /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x0064u, r->a[0]);                        /* 0x03BBBA move.l a0, $64(a1) */
        r->a[0] = a4 + 0x0008u;                                     /* 0x03BBBE lea.l $8(a4), a0 */
        wr32(m, r->a[1] + 0x0060u, r->a[0]);                        /* 0x03BBC2 move.l a0, $60(a1) */
    }
    r->a[7] += 4u;                                                  /* 0x03BBC6 rts */
    return 0;
}

/* ROM 0x057AAA: draw boss sprite part D6 at offset from tables 0x57AF6/0x57B16/0x57B36. */
static int sub_057AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d4 = (uint16_t)(0x0100u - rd16(m, a4 + 0x0044u));      /* 0x057AAA..057AAE */
    uint16_t d6 = (uint16_t)(r->d[6] & 0x000Fu);                    /* 0x057AB2 andi.w #$f, d6 */
    r->d[6] = set_word(r->d[6], d6);

    int16_t tx = (int16_t)rd16(m, 0x00057AF6u + (uint32_t)d6 * 2u); /* 0x057AB6 */
    int16_t ty = (int16_t)rd16(m, 0x00057B16u + (uint32_t)d6 * 2u); /* 0x057ABC */
    int16_t px = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)tx) >> 8) + (int16_t)rd16(m, a4 + 0x0024u); /* 0x057AC2..057AC6 */
    int16_t py = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)ty) >> 8) + (int16_t)rd16(m, a4 + 0x0026u); /* 0x057ACA..057ACE */
    int32_t pz = (int32_t)(int16_t)rd16(m, 0x00057B36u + (uint32_t)d6 * 2u); /* 0x057AD2..057AD8 */
    r->d[0] = set_word(r->d[0], (uint16_t)px);
    r->d[1] = set_word(r->d[1], (uint16_t)py);
    r->d[2] = rd32(m, a4 + 0x0010u) + (uint32_t)pz;                 /* 0x057ADA add.l $10(a4), d2 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));             /* 0x057ADE move.w $44(a4), d4 */

    if ((uint8_t)r->d[7] == 0u) {                                   /* 0x057AE2 tst.b d7 ; bne.b $57aee */
        push_long(m, r, 0x00057AECu);                               /* 0x057AE6 jsr $29a0e.l */
        if (Gl_029A0E(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AEC rts */
        return 0;
    } else {
        push_long(m, r, 0x00057AF4u);                               /* 0x057AEE jsr $29a60.l */
        if (Gl_029A60(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AF4 rts */
        return 0;
    }
}

/* Shared boss render & collision tick at 0x05720C (jumped to by 0x057C74). */
static int sub_05720C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    uint8_t b274 = (uint8_t)(rd8(m, a4 + 0x0274u) + 1u);            /* 0x05720C addq.b #$1, $274(a4) */
    wr8(m, a4 + 0x0274u, b274);
    uint16_t d0 = ((b274 & 1u) != 0u) ? 0x00A2u : 0x009Eu;          /* 0x057210..05721C */
    wr16(m, a4 + 0x0276u, d0);                                      /* 0x057220 move.w d0, $276(a4) */
    r->d[0] = set_word(r->d[0], d0);

    if (rd8(m, a4 + 0x010Cu) != 0u) {                               /* 0x057224 tst.b $10c(a4) ; beq.b $57282 */
        /* 0x05722A (no capture reaches it yet, not counted) */
        r->a[0] = 0x00055684u;
        uint16_t diff = (uint16_t)(0x1A3Fu - rd16(m, a4 + 0x0036u));
        uint32_t d2 = diff;
        if (diff != 0u) {
            if ((int16_t)diff < 0x00E0) {
                d2 = 0u;
            } else {
                uint16_t q = (uint16_t)(d2 / 0x00E0u);
                int16_t sq = (int16_t)q >> 1;
                d2 = (uint32_t)(sq & 0x001F);
                if ((int16_t)d2 >= 0x13) d2 = 0x13u;
                d2 = (uint32_t)(uint16_t)((uint16_t)d2 << 4);
            }
            uint32_t a0 = 0x00055684u + d2;
            wr32(m, a4 + 0x0294u, a0);
            r->a[0] = a0;
            r->d[1] = 5u;
            r->d[0] = set_word(r->d[0], 0x6784u);
            push_long(m, r, 0x0005726Cu);
            if (Gl_002C50(m, r) < 0) return -1;
            a0 = 0x000557C4u + d2;
            wr32(m, a4 + 0x0298u, a0);
            r->a[0] = a0;
            r->d[1] = 5u;
            r->d[0] = set_word(r->d[0], 0x6884u);
            push_long(m, r, 0x00057282u);
            if (Gl_002C50(m, r) < 0) return -1;
        }
    }

    /* 0x057282 */
    int16_t z10 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100); /* 0x057288..057294 */
    int32_t d1s = 0x00012000 / z10;                                 /* 0x057298 divs.w d0, d1 */
    int16_t d4 = (int16_t)(0x0100 - (int16_t)d1s);                  /* 0x05729A..05729E */
    if (d4 < 0) d4 = 0;                                             /* 0x0572A0..0572A2 */
    wr16(m, a4 + 0x0044u, (uint16_t)d4);                            /* 0x0572A4 move.w d4, $44(a4) */
    r->d[4] = set_word(r->d[4], (uint16_t)d4);

    int32_t px = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u)); /* 0x0572A8..0572BA */
    int32_t py = (int32_t)rd32(m, a4 + 0x000Cu);
    int16_t z2 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int16_t sx = (int16_t)(px / z2);                                /* 0x0572BE divs.w d2, d0 */
    int16_t sy = (int16_t)(py / z2);                                /* 0x0572C0 divs.w d2, d1 */
    wr16(m, a4 + 0x0024u, (uint16_t)sx);                            /* 0x0572C2 move.w d0, $24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)sy);                            /* 0x0572C6 move.w d1, $26(a4) */

    r->d[0] = ((uint32_t)(uint16_t)(px % z2) << 16) | (uint16_t)sx;
    r->d[1] = ((uint32_t)(uint16_t)(py % z2) << 16) | (uint16_t)sy;
    r->d[2] = rd32(m, a4 + 0x0010u);                                /* 0x0572CA move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x0572CE move.w $46(a4), d3 */
    r->d[5] = 0u;                                                   /* 0x0572D2 moveq #$0, d5 */
    r->a[0] = 0x000C1CCEu;                                          /* 0x0572D4 lea.l $c1cce.l, a0 */
    push_long(m, r, 0x000572E0u);                                   /* 0x0572DA jsr $29a60.l */
    if (Gl_029A60(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x0572E0 tst.b $62(a4) ; beq.w $5736c */
        /* 0x0572E8 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05736C */
    if (rd8(m, a4 + 0x00C7u) == 0u) {                               /* 0x05736C tst.b $c7(a4) ; bne.w $5745e */
        /* 0x057374 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x05745E */
    if (rd8(m, a4 + 0x00C6u) == 0u) {                               /* 0x05745E tst.b $c6(a4) ; bne.w $5754e */
        /* 0x057466 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x05754E */
    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x05754E tst.b $62(a4) ; beq.w $5767c */
        /* 0x057556 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05767C */
    if (rd8(m, a4 + 0x00C5u) != 2u) {                               /* 0x05767C cmpi.b #$2, $c5(a4) ; beq.w $576d2 */
        /* 0x057686 (no capture reaches it yet, not counted) */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                return -1;
            }
            int16_t w82 = (int16_t)rd16(m, a4 + 0x0082u);
            if (w82 >= 0) {
                w82--;
                wr16(m, a4 + 0x0082u, (uint16_t)w82);
                if (w82 >= 0) d3 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C5u);
        r->d[6] = 8u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22F2u;
        push_long(m, r, 0x000576D2u);
        if (Gl_057B56(m, r) < 0) return -1;
    }

    /* 0x0576D2 */
    if (rd8(m, a4 + 0x00C4u) != 2u) {                               /* 0x0576D2 cmpi.b #$2, $c4(a4) ; beq.w $57728 */
        /* 0x0576DC (no capture reaches it yet, not counted) */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                return -1;
            }
            int16_t w80 = (int16_t)rd16(m, a4 + 0x0080u);
            if (w80 >= 0) {
                w80--;
                wr16(m, a4 + 0x0080u, (uint16_t)w80);
                if (w80 >= 0) d3 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C4u);
        r->d[6] = 9u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22FEu;
        push_long(m, r, 0x00057728u);
        if (Gl_057B56(m, r) < 0) return -1;
    }

    /* 0x057728 */
    uint16_t d3 = rd16(m, a4 + 0x02BAu);                            /* 0x057728 move.w $2ba(a4), d3 */
    r->d[3] = set_word(r->d[3], d3);
    if (rd8(m, a4 + 0x0118u) == 0u) {                               /* 0x05772C tst.b $118(a4) ; bne.b $57772 */
        r->a[0] = a4 + 0x00C0u;                                     /* 0x057732 lea.l $c0(a4), a0 */
        push_long(m, r, 0x0005773Cu);                               /* 0x057736 jsr $307f8.l */
        if (Gl_0307F8(m, r) < 0) return -1;
        uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;                 /* 0x05773C..05773E */
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {                                            /* 0x057742 beq.b $57760 */
            /* 0x057744 (no capture reaches it yet, not counted) */
            if ((int16_t)rd16(m, a4 + 0x0066u) > 0 && rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - hit));
            }
            if ((int16_t)rd16(m, a4 + 0x0064u) < 0) {
                wr16(m, a4 + 0x0064u, 1u);
            }
        }
        /* 0x057760 */
        d3 = rd16(m, a4 + 0x02BAu);                                 /* 0x057760 move.w $2ba(a4), d3 */
        int16_t w64 = (int16_t)rd16(m, a4 + 0x0064u);               /* 0x057764 tst.w $64(a4) */
        if (w64 >= 0) {
            /* 0x05776A (no capture reaches it yet, not counted) */
            w64--;
            wr16(m, a4 + 0x0064u, (uint16_t)w64);
            if (w64 >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
    }

    /* 0x057772 */
    int16_t d5 = (int16_t)(((int16_t)rd16(m, a4 + 0x00B2u) >> 7) + 2) & 3; /* 0x057772..05777A */
    r->d[5] = set_word(r->d[5], (uint16_t)d5);
    r->d[7] = 1u;                                                   /* 0x05777E moveq #$1, d7 */
    r->d[6] = 0x0Au;                                                /* 0x057780 moveq #$a, d6 */
    r->a[0] = 0x000C230Au;                                          /* 0x057782 lea.l $c230a.l, a0 */
    push_long(m, r, 0x0005778Cu);                                   /* 0x057788 jsr $57aaa(pc) */
    if (sub_057AAA(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x00AEu) == 0u) {
        /* 0x05779E (no capture reaches it yet, not counted) */
        r->d[5] = rd32(m, a4 + 0x0008u);
        r->d[6] = rd32(m, a4 + 0x000Cu) + 0x1B00u;
        uint32_t d7 = rd32(m, a4 + 0x0010u);
        r->d[7] = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 0x0100u);
        r->d[2] = ((uint32_t)rd16(m, a4 + 0x0066u) << 16) | 4u;
        r->d[3] = 4u;
        r->a[0] = a4 + 0x00C0u;
        push_long(m, r, 0x000577CCu);
        if (Gl_030446(m, r) < 0) return -1;
    }

    if (rd8(m, a4 + 0x006Au) == 0u) {                               /* 0x0577CC tst.b $6a(a4) ; bne.w $57a78 */
        /* 0x0577D4 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x057A78 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x057A78 move.w $46(a4), d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);       /* 0x057A7C move.b $44(a4), d4 */
    r->d[5] = 0u;                                                   /* 0x057A80 moveq #$0, d5 */
    r->d[7] = 1u;                                                   /* 0x057A82 moveq #$1, d7 */
    r->d[6] = 0x0Bu;                                                /* 0x057A84 moveq #$b, d6 */
    r->a[0] = 0x000C1CD4u;                                          /* 0x057A86 lea.l $c1cd4.l, a0 */
    push_long(m, r, 0x00057A90u);                                   /* 0x057A8C jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x057A90 move.w $46(a4), d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);       /* 0x057A94 move.b $44(a4), d4 */
    r->d[5] = 0u;                                                   /* 0x057A98 moveq #$0, d5 */
    r->d[7] = 1u;                                                   /* 0x057A9A moveq #$1, d7 */
    r->d[6] = 0x0Bu;                                                /* 0x057A9C moveq #$b, d6 */
    r->a[0] = 0x000C1CDAu;                                          /* 0x057A9E lea.l $c1cda.l, a0 */
    push_long(m, r, 0x00057AA8u);                                   /* 0x057AA4 jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->a[7] += 4u;                                                  /* 0x057AA8 rts */
    return 0;
}

int Gl_057C74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->a[0] = 0x00057BEAu;                                          /* 0x057C74 lea.l $57bea(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x4704u);                           /* 0x057C78 move.w #$4704, d0 */
    r->d[1] = 0x0Eu;                                                /* 0x057C7C moveq #$e, d1 */
    push_long(m, r, 0x00057C84u);                                   /* 0x057C7E jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->a[0] = 0x00057BEAu;                                          /* 0x057C84 lea.l $57bea(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x4744u);                           /* 0x057C88 move.w #$4744, d0 */
    r->d[1] = 0x0Eu;                                                /* 0x057C8C moveq #$e, d1 */
    push_long(m, r, 0x00057C94u);                                   /* 0x057C8E jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    uint32_t a3 = a4 + 0x0160u;                                     /* 0x057C94 lea.l $160(a4), a3 */
    uint16_t d7 = 7u;                                               /* 0x057C98 moveq #$7, d7 */
    uint16_t d6 = 2u;                                               /* 0x057C9A moveq #$2, d6 */
    uint32_t d5 = rd32(m, a4 + 0x0010u) + 0x1400u;                  /* 0x057C9C..057CA0 */
    uint32_t d4 = 0u;                                               /* 0x057CA6 moveq #$0, d4 */
    for (;;) {
        wr16(m, a3 + 2u, d6);                                       /* 0x057CA8 move.w d6, $2(a3) */
        wr16(m, a3 + 4u, rd16(m, a4 + 0x0150u));                    /* 0x057CAC move.w $150(a4), $4(a3) */
        wr16(m, a3 + 6u, 0u);                                       /* 0x057CB2 clr.w $6(a3) */
        wr32(m, a3 + 8u, d4);                                       /* 0x057CB6 move.l d4, $8(a3) */
        wr32(m, a3 + 0xCu, d5);                                     /* 0x057CBA move.l d5, $c(a3) */
        a3 += 0x10u;                                                /* 0x057CBE adda.l #$10, a3 */
        d6 += 8u;                                                   /* 0x057CC4 addq.w #$8, d6 */
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x057CC6 dbra d7, $57ca8 */
        d7--;
    }

    a3 = a4 + 0x01E0u;                                              /* 0x057CCA lea.l $1e0(a4), a3 */
    d7 = 7u;                                                        /* 0x057CCE moveq #$7, d7 */
    d6 = 0x12u;                                                     /* 0x057CD0 moveq #$12, d6 */
    d5 = rd32(m, a4 + 0x0010u) + 0x1F00u;                           /* 0x057CD2..057CD6 */
    d4 = 0u;                                                        /* 0x057CDC moveq #$0, d4 */
    for (;;) {
        wr16(m, a3 + 2u, d6);                                       /* 0x057CDE move.w d6, $2(a3) */
        wr16(m, a3 + 4u, rd16(m, a4 + 0x0150u));                    /* 0x057CE2 move.w $150(a4), $4(a3) */
        wr16(m, a3 + 6u, 0u);                                       /* 0x057CE8 clr.w $6(a3) */
        wr32(m, a3 + 8u, d4);                                       /* 0x057CEC move.l d4, $8(a3) */
        wr32(m, a3 + 0xCu, d5);                                     /* 0x057CF0 move.l d5, $c(a3) */
        a3 += 0x10u;                                                /* 0x057CF4 adda.l #$10, a3 */
        d6 += 8u;                                                   /* 0x057CFA addq.w #$8, d6 */
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x057CFC dbra d7, $57cde */
        d7--;
    }
    r->a[3] = a3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[5] = d5;
    r->d[4] = d4;

    wr8(m, a4 + 0x006Au, 0xFFu);                                    /* 0x057D00 st.b $6a(a4) */
    wr8(m, a4 + 0x0062u, 0x00u);                                    /* 0x057D04 sf.b $62(a4) */

    r->a[0] = a4 + 0x00C0u;                                         /* 0x057D08 lea.l $c0(a4), a0 */
    push_long(m, r, 0x00057D12u);                                   /* 0x057D0C jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    r->a[0] = a4 + 0x00B8u;                                         /* 0x057D12 lea.l $b8(a4), a0 */
    push_long(m, r, 0x00057D1Cu);                                   /* 0x057D16 jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    r->a[0] = a4 + 0x00B4u;                                         /* 0x057D1C lea.l $b4(a4), a0 */
    push_long(m, r, 0x00057D26u);                                   /* 0x057D20 jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x00C6u) != 2u) {                               /* 0x057D26 cmpi.b #$2, $c6(a4) ; beq.b $57d54 */
        /* 0x057D2E (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x00C6u, (uint8_t)(rd8(m, a4 + 0x00C6u) + 1u));
        push_word(m, r, rd16(m, a4 + 0x0046u));
        wr16(m, a4 + 0x0046u, 0x0080u);
        r->a[0] = 0x000583F6u;
        r->d[0] = 0u;
        push_long(m, r, 0x00057D48u);
        if (sub_03BBAA(m, r) < 0) return -1;
        if (r->a[1] == 0u) wr16(m, a5 - 0x5CE4u, 0xFFFFu);
        wr16(m, a4 + 0x0046u, rd16(m, r->a[7]));
        r->a[7] += 2u;
    }

    if (rd8(m, a4 + 0x00C7u) != 2u) {                               /* 0x057D54 cmpi.b #$2, $c7(a4) ; beq.b $57d82 */
        /* 0x057D5C (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x00C7u, (uint8_t)(rd8(m, a4 + 0x00C7u) + 1u));
        push_word(m, r, rd16(m, a4 + 0x0046u));
        wr16(m, a4 + 0x0046u, 0x0080u);
        r->a[0] = 0x000583F6u;
        r->d[0] = 1u;
        push_long(m, r, 0x00057D76u);
        if (sub_03BBAA(m, r) < 0) return -1;
        if (r->a[1] == 0u) wr16(m, a5 - 0x5CE4u, 0xFFFFu);
        wr16(m, a4 + 0x0046u, rd16(m, r->a[7]));
        r->a[7] += 2u;
    }

    /* 0x057D82 */
    wr32(m, a4 + 0x0004u, 0x00057D90u);                             /* 0x057D82 move.l #$57d90, $4(a4) */
    wr16(m, a4 + 0x0068u, 0x003Fu);                                 /* 0x057D8A move.w #$3f, $68(a4) */

    /* 0x057D90 */
    wr16(m, a4 + 0x0046u, 0x009Au);                                 /* 0x057D90 move.w #$9a, $46(a4) */
    wr16(m, a4 + 0x02BAu, 0x00A6u);                                 /* 0x057D96 move.w #$a6, $2ba(a4) */
    push_long(m, r, 0x00057DA0u);                                   /* 0x057D9C jsr $59296(pc) */
    if (Gl_059296(m, r) < 0) return -1;

    int16_t w68 = (int16_t)(rd16(m, a4 + 0x0068u) - 1u);            /* 0x057DA0 subq.w #$1, $68(a4) */
    wr16(m, a4 + 0x0068u, (uint16_t)w68);
    if (w68 >= 0) {                                                 /* 0x057DA4 bpl.w $5720c */
        return sub_05720C(m, r);
    }
    return -1;
}
