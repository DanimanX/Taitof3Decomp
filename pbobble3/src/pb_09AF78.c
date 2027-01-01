/* ROM 0x09AF78: spawn 100 burst/debris sprite objects around A4 position via PRNG 0x000F1E and 0x08A49C/0x09B07C. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG PRNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped long in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);                     /* 0x000F1E move.l -$250a(a5), d0 */

    d0 = (uint32_t)((int32_t)d0 * 7);               /* 0x000F22 muls.l #$7, d0 */
    d0 += 5u;                                       /* 0x000F2A addq.l #$5, d0 */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 << 16) | (d0 >> 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x09B07C: init burst/debris object fields in A4 and set next handler (A6) to 09B0C2. */
static int sub_09B07C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0_w;
    uint32_t d4;

    wr32(m, a4 + 0x1Cu, r->a[0]);                   /* 0x09B07C move.l a0, $1c(a4) */
    wr16(m, a4 + 0x08u, (uint16_t)r->d[5]);         /* 0x09B080 move.w d5, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[6]);         /* 0x09B084 move.w d6, $c(a4) */
    wr16(m, a4 + 0x20u, (uint16_t)r->d[3]);         /* 0x09B088 move.w d3, $20(a4) */

    d0_w = (uint16_t)r->d[4];                       /* 0x09B08C move.w d4, d0 */
    d0_w = (uint16_t)(d0_w << 8);                   /* 0x09B08E lsl.w #$8, d0 */
    d0_w = (uint16_t)((d0_w & 0xFF00u) | (r->d[4] & 0x00FFu)); /* 0x09B090 move.b d4, d0 */
    wr16(m, a4 + 0x18u, d0_w);                      /* 0x09B092 move.w d0, $18(a4) */

    d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, r->a[0])); /* 0x09B096 move.b (a0), d0 */
    d0_w &= 0x00FFu;                                /* 0x09B098 andi.w #$ff, d0 */
    d0_w = (uint16_t)(d0_w + 1u);                   /* 0x09B09C addq.w #$1, d0 */

    d4 = (uint32_t)(uint16_t)r->d[4] * (uint32_t)d0_w; /* 0x09B09E mulu.w d0, d4 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 >> 5)); /* 0x09B0A0 lsr.w #$5, d4 */
    r->d[4] = d4;
    r->d[0] = set_word(r->d[0], d0_w);

    wr16(m, a4 + 0x08u, (uint16_t)(rd16(m, a4 + 0x08u) + (uint16_t)d4)); /* 0x09B0A2 add.w d4, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) + (uint16_t)d4)); /* 0x09B0A6 add.w d4, $c(a4) */
    wr32(m, a4 + 0x10u, r->d[1]);                   /* 0x09B0AA move.l d1, $10(a4) */
    wr32(m, a4 + 0x14u, r->d[2]);                   /* 0x09B0AE move.l d2, $14(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x09B0B2 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x09B0B6 clr.w $e(a4) */
    wr32(m, r->a[6], 0x0009B0C2u);                  /* 0x09B0BA move.l #$9b0c2, (a6) */

    r->a[7] += 4u;                                  /* 0x09B0C0 rts */
    return 0;
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke sub_09B07C. */
static int sub_08A49C_09B07C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x0009B07Cu) {
                if (sub_09B07C(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

int Pb_09AF78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d5_w = rd16(m, a4 + 0x08u);            /* 0x09AF78 move.w $8(a4), d5 */
    uint16_t d6_w = rd16(m, a4 + 0x0Cu);            /* 0x09AF7C move.w $c(a4), d6 */
    uint16_t d7_w;

    d5_w = (uint16_t)(d5_w - 0x0010u);              /* 0x09AF80 subi.w #$10, d5 */
    d6_w = (uint16_t)(d6_w - 0x0010u);              /* 0x09AF84 subi.w #$10, d6 */
    r->d[5] = set_word(r->d[5], d5_w);
    r->d[6] = set_word(r->d[6], d6_w);
    r->d[7] = 0x00000063u;                          /* 0x09AF88 moveq #$63, d7 */

    for (;;) {
        uint16_t d0_w, d1_w, d2_w, d3_w, d4_w, quot, rem;
        int rc;

        r->a[7] -= 12u;                             /* 0x09AF8A movem.l d5-d7, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[5]);
        wr32(m, r->a[7] + 4u, r->d[6]);
        wr32(m, r->a[7] + 8u, r->d[7]);

        push_long(m, r, 0x0009AF94u);               /* 0x09AF8E jsr $f1e.l */
        sub_000F1E(m, r);
        d0_w = (uint16_t)(r->d[0] & 0x000Fu);       /* 0x09AF94 andi.w #$f, d0 */
        d0_w = (uint16_t)(d0_w << 3);               /* 0x09AF98 lsl.w #$3, d0 */
        d1_w = d0_w;                                /* 0x09AF9A move.w d0, d1 */
        r->d[1] = set_word(r->d[1], d1_w);
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + d1_w)); /* 0x09AF9C add.w d1, d5 */

        push_long(m, r, 0x0009AFA4u);               /* 0x09AF9E jsr $f1e.l */
        sub_000F1E(m, r);
        d0_w = (uint16_t)(r->d[0] & 0x000Fu);       /* 0x09AFA4 andi.w #$f, d0 */
        d0_w = (uint16_t)(d0_w << 3);               /* 0x09AFA8 lsl.w #$3, d0 */
        d2_w = d0_w;                                /* 0x09AFAA move.w d0, d2 */
        r->d[2] = set_word(r->d[2], d2_w);
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + d2_w)); /* 0x09AFAC add.w d2, d6 */

        push_long(m, r, 0x0009AFB4u);               /* 0x09AFAE jsr $f1e.l */
        sub_000F1E(m, r);
        r->d[0] &= 0x0000FFFFu;                     /* 0x09AFB4 andi.l #$ffff, d0 */
        quot = (uint16_t)(r->d[0] / 0x000Bu);       /* 0x09AFBA divu.w #$b, d0 */
        rem = (uint16_t)(r->d[0] % 0x000Bu);
        r->d[0] = ((uint32_t)rem << 16) | quot;
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x09AFBE swap d0 */
        d0_w = (uint16_t)r->d[0];

        r->a[0] = 0x0009B03Au;                      /* 0x09AFC0 lea.l $9b03a.l, a0 */
        r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0_w * 4u); /* 0x09AFC6 movea.l (a0, d0.w * 4), a0 */

        d3_w = d1_w;                                /* 0x09AFCA move.w d1, d3 */
        d3_w = (uint16_t)(d3_w >> 6);               /* 0x09AFCC lsr.w #$6, d3 */
        d4_w = d2_w;                                /* 0x09AFCE move.w d2, d4 */
        d4_w = (uint16_t)(d4_w >> 5);               /* 0x09AFD0 lsr.w #$5, d4 */
        d4_w &= 0xFFFEu;                            /* 0x09AFD2 bclr.b #$0, d4 */
        d4_w |= d3_w;                               /* 0x09AFD6 or.w d3, d4 */

        r->a[1] = 0x0009B066u;                      /* 0x09AFD8 lea.l $9b066.l, a1 */
        d3_w = rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0_w * 2u); /* 0x09AFDE move.w (a1, d0.w * 2), d3 */
        d3_w ^= d4_w;                               /* 0x09AFE2 eor.w d4, d3 */
        r->d[3] = set_word(r->d[3], d3_w);

        push_long(m, r, 0x0009AFEAu);               /* 0x09AFE4 jsr $f1e.l */
        sub_000F1E(m, r);
        d0_w = (uint16_t)(r->d[0] & 0x0070u);       /* 0x09AFEA andi.w #$70, d0 */
        r->d[0] = set_word(r->d[0], d0_w);
        r->d[4] = set_word(r->d[4], d0_w);          /* 0x09AFEE move.w d0, d4 */

        d1_w = (uint16_t)(-(int16_t)d1_w);          /* 0x09AFF0 neg.w d1 */
        d1_w = (uint16_t)(d1_w + 0x007Cu);          /* 0x09AFF2 addi.w #$7c, d1 */
        d1_w = (uint16_t)(int16_t)(int8_t)d1_w;     /* 0x09AFF6 ext.w d1 */
        d1_w = (uint16_t)(d1_w + d1_w);             /* 0x09AFF8 add.w d1, d1 */
        d1_w = (uint16_t)(d1_w + d1_w);             /* 0x09AFFA add.w d1, d1 */
        r->a[1] = 0x0000A65Cu;                      /* 0x09AFFC lea.l $a65c.l, a1 */
        r->d[1] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1_w); /* 0x09B002 move.l (a1, d1.w), d1 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] << 1); /* 0x09B006 asl.l #$1, d1 */

        d2_w = (uint16_t)(d2_w + 0x00C4u);          /* 0x09B008 addi.w #$c4, d2 */
        d2_w = (uint16_t)(int16_t)(int8_t)d2_w;     /* 0x09B00C ext.w d2 */
        d2_w = (uint16_t)(d2_w + d2_w);             /* 0x09B00E add.w d2, d2 */
        d2_w = (uint16_t)(d2_w + d2_w);             /* 0x09B010 add.w d2, d2 */
        r->a[1] = 0x0000A55Cu;                      /* 0x09B012 lea.l $a55c.l, a1 */
        r->d[2] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d2_w); /* 0x09B018 move.l (a1, d2.w), d2 */
        r->d[2] -= 0x00008000u;                     /* 0x09B01C subi.l #$8000, d2 */

        push_long(m, r, 0x0009B07Cu);               /* 0x09B022 move.l #$9b07c, -(a7) */
        push_long(m, r, 0x0009B02Eu);               /* 0x09B028 jsr $8a49c.l */
        rc = sub_08A49C_09B07C(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x09B02E addq.w #$4, a7 */

        r->d[5] = rd32(m, r->a[7] + 0u);            /* 0x09B030 movem.l (a7)+, d5-d7 */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->d[7] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        d7_w = (uint16_t)((uint16_t)r->d[7] - 1u);  /* 0x09B034 dbra d7, $9af8a */
        r->d[7] = set_word(r->d[7], d7_w);
        if (d7_w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x09B038 rts */
    return 0;
}
