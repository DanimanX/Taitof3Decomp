/* ROM 0x0410FC: 3D particle update loop task (8 entries at A6-0x110, stride 0x20); projects positions by Z+0x100, draws sprites via Kk_003E3C, kills offscreen/expired particles, and yields 1 frame via jsr $A86.
 * ROM 0x0411E6: Ghidra's separate entry for the displacement word of the `dbra d7,$4111e` at 0x0411E4 (mid-instruction; covered by this translation).
 * DATA 0x0411E6-0x0411E7: displacement word of that dbra; DATA 0x0411EA-0x0411EB: displacement word of the bra.w at 0x0411E8 */
#include "kk_auto.h"

static uint32_t s_divs_w(uint32_t dst, uint16_t src)
{
    int32_t num = (int32_t)dst;
    int32_t den = (int32_t)(int16_t)src;
    if (den == 0) { /* the CPU would trap */
        /* not counted: impossible, 0x04114C..0x041150 have left when D1.w, the only divisor, is 0 or less */
        return dst;
    }
    int32_t q = num / den;
    int32_t rem = num % den;
    if (q < -32768 || q > 32767) {
        return dst;
    }
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

int Kk_0410FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    switch (r->pc) {
    case 0x000410FCu: goto L_0410FC;
    case 0x00041104u: goto L_041104;
    default: return -1;
    }

L_041104:
    r->a[7] += 2u;                                                 /* 0x041104 addq.l #$2, a7 */
    if (rd8(m, a5 + 0x4562u) >= 0x20u ||                           /* 0x041106..0x04110C cmpi.b #$20, $4562(a5) ; bcc.w $41200 */
        (int16_t)rd16(m, a6 - 4u) < 0) {                           /* 0x041110..0x041114 tst.w -$4(a6) ; bmi.w $41200 */
        push_long(m, r, 0x00041204u); r->pc = 0x00000CFEu; return 0; /* 0x041200 jsr $cfe.w */
    }

    r->d[7] = 7u;                                                  /* 0x041118 moveq #$7, d7 */
    r->a[4] = a6 - 0x110u;                                         /* 0x04111A lea.l -$110(a6), a4 */

    for (;;) {
        uint32_t a4 = r->a[4];
        uint16_t d0w = rd16(m, a4);                                /* 0x04111E move.w (a4), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= 0) {                                   /* 0x041120 bmi.w $411e0 */
            uint32_t d1, d2, d3, d4, d5;
            uint16_t d1w, d2w, d3w, d4w, d5w;

            d0w = (uint16_t)(d0w + rd16(m, a4 + 2u));              /* 0x041124 add.w $2(a4), d0 */
            if (d0w >= 0x0700u) {                                  /* 0x041128..0x04112C cmpi.w #$700, d0 ; bcs.b $41132 */
                d0w = (uint16_t)(d0w - 0x0700u);                   /* 0x04112E subi.w #$700, d0 */
            }
            wr16(m, a4, d0w);                                      /* 0x041132 move.w d0, (a4) */
            d0w = (uint16_t)(d0w >> 8);                            /* 0x041134 lsr.w #$8, d0 */
            d0w = (uint16_t)(d0w + rd16(m, a4 + 4u));              /* 0x041136 add.w $4(a4), d0 */
            r->d[0] = set_word(r->d[0], d0w);

            d1 = (uint32_t)(rd32(m, a4 + 8u) + rd32(m, a4 + 0x0Cu)); /* 0x04113A..0x04113E */
            wr32(m, a4 + 0x0Cu, d1);                               /* 0x041142 move.l d1, $c(a4) */
            d1 = (d1 >> 16) | (d1 << 16);                          /* 0x041146 swap d1 */
            d1w = (uint16_t)((uint16_t)d1 + 0x0100u);              /* 0x041148 addi.w #$100, d1 */
            d1 = set_word(d1, d1w);
            r->d[1] = d1;
            if ((int16_t)d1w <= 0) {                               /* 0x04114C..0x041150 beq/bmi $411ec */
                goto kill_particle;
            }

            d2 = (uint32_t)(rd32(m, a4 + 0x10u) + rd32(m, a6 - 0x0Cu)); /* 0x041154..0x041158 */
            wr32(m, a4 + 0x10u, d2);                               /* 0x04115C move.l d2, $10(a4) */
            d2 = (uint32_t)(d2 + rd32(m, a4 + 0x14u));             /* 0x041160 add.l $14(a4), d2 */
            wr32(m, a4 + 0x14u, d2);                               /* 0x041164 move.l d2, $14(a4) */
            d2 = s_divs_w(d2, d1w);                                /* 0x041168 divs.w d1, d2 */
            d2w = (uint16_t)d2;
            r->d[2] = d2;
            d5w = (uint16_t)(d2w + 0x00B8u);                       /* 0x04116A..0x04116C */
            r->d[5] = set_word(r->d[5], d5w);
            if (d5w > 0x0170u) {                                   /* 0x041170..0x041174 cmpi.w #$170, d5 ; bhi.b $411ec */
                goto kill_particle;
            }
            if (rd16(m, a6 - 0x10u) == 0u) {                       /* 0x041176..0x04117A tst.w -$10(a6) ; bne.b $4117e */
                d2w = (uint16_t)(0u - d2w);                        /* 0x04117C neg.w d2 */
            }
            d2w = (uint16_t)(d2w + 0x00A0u);                       /* 0x04117E addi.w #$a0, d2 */
            r->d[2] = set_word(d2, d2w);

            d3 = (uint32_t)(rd32(m, a4 + 0x18u) + rd32(m, a6 - 8u)); /* 0x041182..0x041186 */
            wr32(m, a4 + 0x18u, d3);                               /* 0x04118A move.l d3, $18(a4) */
            d3 = (uint32_t)(d3 + rd32(m, a4 + 0x1Cu));             /* 0x04118E add.l $1c(a4), d3 */
            wr32(m, a4 + 0x1Cu, d3);                               /* 0x041192 move.l d3, $1c(a4) */
            d3 = s_divs_w(d3, d1w);                                /* 0x041196 divs.w d1, d3 */
            d3w = (uint16_t)d3;
            r->d[3] = d3;
            d5w = (uint16_t)(d3w + 0x0088u);                       /* 0x041198..0x04119A */
            r->d[5] = set_word(r->d[5], d5w);
            if (d5w > 0x0110u) {                                   /* 0x04119E..0x0411A2 cmpi.w #$110, d5 ; bhi.b $411ec */
                goto kill_particle;
            }
            d3w = (uint16_t)(d3w + 0x0080u);                       /* 0x0411A4 addi.w #$80, d3 */
            r->d[3] = set_word(d3, d3w);

            d5 = s_divs_w(0x00024000u, d1w);                       /* 0x0411A8..0x0411AE move.l #$24000, d5 ; divs.w d1, d5 */
            d4w = (uint16_t)(0x0100u - (uint16_t)d5);              /* 0x0411B0..0x0411B4 move.w #$100, d4 ; sub.w d5, d4 */
            if ((d4w & 0x8000u) != 0u) {                           /* 0x0411B6 bpl.b $411ba */
                d4 = 0u;                                           /* 0x0411B8 moveq #$0, d4 */
                d4w = 0u;
            }
            {
                uint8_t d4b = (uint8_t)d4w;
                d5 = (d5 & 0xFFFFFF00u) | d4b;                     /* 0x0411BA move.b d4, d5 */
                d4w = (uint16_t)((d4w << 8) | d4b);                /* 0x0411BC..0x0411BE lsl.w #$8, d4 ; move.b d5, d4 */
                d4 = ((uint32_t)d4w << 16);                        /* 0x0411C0 swap d4 */
            }
            d4w = (uint16_t)(0u - d1w);                            /* 0x0411C2..0x0411C4 move.w d1, d4 ; neg.w d4 */
            d4w = (uint16_t)((int16_t)d4w >> 3);                   /* 0x0411C6 asr.w #$3, d4 */
            d4w = (uint16_t)(d4w + 0x00C0u);                       /* 0x0411C8 addi.w #$c0, d4 */
            r->d[4] = d4 | d4w;

            d5w = rd16(m, a6 - 0x0Eu);                             /* 0x0411CC move.w -$e(a6), d5 */
            if ((int16_t)d3w < 0x0032) {                           /* 0x0411D0..0x0411D4 cmpi.w #$32, d3 ; bge.b $411da */
                d5w = (uint16_t)((d5w & 0xFF00u) | (uint8_t)((d5w & 0xFFu) + 0xCCu)); /* 0x0411D6 addi.b #$cc, d5 */
            }
            r->d[5] = set_word(d5, d5w);

            push_long(m, r, 0x000411E0u);                          /* 0x0411DA jsr $3e3c.l */
            if (Kk_003E3C(m, r) < 0) {
                return -1;
            }
            goto next_particle;

        kill_particle:
            wr16(m, a4, 0xFFFFu);                                  /* 0x0411EC move.w #$ffff, (a4) */
            wr16(m, a6 - 4u, (uint16_t)(rd16(m, a6 - 4u) - 1u));   /* 0x0411F0 subq.w #$1, -$4(a6) */
        }

    next_particle:
        r->a[4] = a4 + 0x20u;                                      /* 0x0411E0 or 0x0411F4 lea.l $20(a4), a4 */
        {
            uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u);     /* 0x0411E4 or 0x0411F8 dbra d7, $4111e */
            r->d[7] = set_word(r->d[7], d7w);
            if (d7w == 0xFFFFu) {
                break;                                             /* 0x0411E8 or 0x0411FC bra.w $410fc */
            }
        }
    }

L_0410FC:
    push_word(m, r, 0x0001u);                                      /* 0x0410FC move.w #$1, -(a7) */
    push_long(m, r, 0x00041104u);                                  /* 0x041100 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
