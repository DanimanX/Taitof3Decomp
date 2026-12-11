/* ROM 0x041DF6: advance the anchor slot 0 relative to slot 14 when slot 0 is
 * active and within +0x42 distance (via 0x00B7B6), integrate +0x18/+0x1C into
 * both endpoint slots, and interpolate intermediate sub-slots via 0x042098. */
#include "gl_auto.h"

static uint32_t divs_w_41df6(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1))
        return dividend;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x042098: linearly interpolate positions of sub-slots 1..+0x6A. */
static int sGl_042098(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = a4 + 0x90u;                           /* 0x042098 lea.l $90(a4), a2 */
    uint32_t a3 = a2 + 0xE0u;                           /* 0x04209C..0x04209E */
    uint32_t d0 = rd32(m, a2 + 0x08u) - rd32(m, a3 + 0x08u); /* 0x0420A2..0x0420A6 */
    uint32_t d1 = rd32(m, a2 + 0x0Cu) - rd32(m, a3 + 0x0Cu); /* 0x0420AA..0x0420AE */
    uint16_t d2w = rd16(m, a4 + 0x6Au);                 /* 0x0420B2 move.w $6a(a4), d2 */
    uint16_t count = d2w;
    uint32_t d2, d3, d4, d5;
    uint16_t d6w;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[2] = a2;
    r->a[3] = a3;

    if (d2w == 0u) {                                    /* 0x0420B6 beq.b $4210a */
        r->a[7] += 4u;                                  /* 0x04210A rts */
        return 0;
    }

    d2w = (uint16_t)(d2w + 1u);                         /* 0x0420B8 addq.w #$1, d2 */
    d0 = divs_w_41df6(d0, (int16_t)d2w);                /* 0x0420BA divs.w d2, d0 */
    d1 = divs_w_41df6(d1, (int16_t)d2w);                /* 0x0420BC divs.w d2, d1 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;      /* 0x0420BE ext.l d0 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;      /* 0x0420C0 ext.l d1 */

    a2 = a4 + 0x90u + 0x10u;                            /* 0x0420C2..0x0420C8 */
    a3 = a4 + 0x90u + 0xE0u;                            /* 0x0420CC */
    d2 = rd32(m, a3 + 0x08u);                           /* 0x0420D0 move.l $8(a3), d2 */
    d3 = rd32(m, a3 + 0x0Cu);                           /* 0x0420D4 move.l $c(a3), d3 */
    d4 = 0u;                                            /* 0x0420D8 moveq #$0, d4 */
    d5 = 0u;                                            /* 0x0420DA moveq #$0, d5 */
    d6w = 0u;                                           /* 0x0420DC moveq #$0, d6 */

    do {
        d4 += d0;                                       /* 0x0420DE add.l d0, d4 */
        d5 += d1;                                       /* 0x0420E0 add.l d1, d5 */
        push_long(m, r, d5);                            /* 0x0420E2 movem.l d4-d5, -(a7) */
        push_long(m, r, d4);
        d4 = (d4 & 0xFFFFFF00u) + d2;                   /* 0x0420E6..0x0420EE */
        d5 = (d5 & 0xFFFFFF00u) + d3;                   /* 0x0420EA..0x0420F0 */
        wr32(m, a2 + 0x08u, d4);                        /* 0x0420F2 move.l d4, $8(a2) */
        wr32(m, a2 + 0x0Cu, d5);                        /* 0x0420F6 move.l d5, $c(a2) */
        d4 = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x0420FA movem.l (a7)+, d4-d5 */
        d5 = rd32(m, r->a[7]); r->a[7] += 4u;
        a2 += 0x10u;                                    /* 0x0420FE adda.w #$10, a2 */
        d6w = (uint16_t)(d6w + 1u);                     /* 0x042102 addq.w #$1, d6 */
    } while (d6w != count);                             /* 0x042104 cmp.w $6a(a4), d6 ; 0x042108 bne.b $420de */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6w;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x04210A rts */
    return 0;
}

int Gl_041DF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x90u;                           /* 0x041DF6 lea.l $90(a4), a3 */
    uint32_t d0, d1;

    r->a[3] = a3;
    if (rd16(m, a3) != 0u) {                            /* 0x041DFA tst.w (a3) ; 0x041DFC beq.w $41e86 */
        r->d[0] = rd32(m, a3 + 0x08u);                  /* 0x041E00 movem.l $8(a3), d0-d1 */
        r->d[1] = rd32(m, a3 + 0x0Cu);
        a3 += 0xE0u;                                    /* 0x041E06 adda.w #$e0, a3 */
        r->a[3] = a3;
        r->d[2] = rd32(m, a3 + 0x08u);                  /* 0x041E0A movem.l $8(a3), d2-d3 */
        r->d[3] = rd32(m, a3 + 0x0Cu);
        push_long(m, r, 0x00041E16u);                   /* 0x041E10 jsr $b7b6.l */
        if (Gl_00B7B6(m, r) < 0)
            return -1;

        wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);         /* 0x041E16 move.w d1, $76(a4) */
        r->d[0] = (uint32_t)rd8(m, a4 + 0x42u);         /* 0x041E1A..0x041E1C moveq #0, d0 ; move.b $42(a4), d0 */
        if ((int16_t)(uint16_t)r->d[1] < (int16_t)(uint16_t)r->d[0]) { /* 0x041E20 cmp.w d0, d1 ; 0x041E22 bge.w $41e86 */
            a3 = a4 + 0x90u;                            /* 0x041E26 lea.l $90(a4), a3 */
            d0 = rd32(m, a4 + 0x78u);                   /* 0x041E2A movem.l $78(a4), d0-d1 */
            d1 = rd32(m, a4 + 0x7Cu);
            d0 = (uint32_t)((int32_t)d0 >> 14);         /* 0x041E30..0x041E32 asr.l #$8, d0 ; asr.l #$6, d0 */
            d1 = (uint32_t)((int32_t)d1 >> 14);         /* 0x041E34..0x041E36 asr.l #$8, d1 ; asr.l #$6, d1 */
            wr32(m, a4 + 0x88u, rd32(m, a4 + 0x88u) + d0); /* 0x041E38 add.l d0, $88(a4) */
            wr32(m, a4 + 0x8Cu, rd32(m, a4 + 0x8Cu) + d1); /* 0x041E3C add.l d1, $8c(a4) */

            if ((int8_t)rd8(m, a4 + 0x75u) < 0x3B) {    /* 0x041E40 cmpi.b #$3b, $75(a4) ; 0x041E46 bge.b $41e5c */
                d0 = rd32(m, a4 + 0x78u) + rd32(m, a4 + 0x80u); /* 0x041E48..0x041E4E */
                d1 = rd32(m, a4 + 0x7Cu) + rd32(m, a4 + 0x84u); /* 0x041E52 */
                wr32(m, a4 + 0x78u, d0);                /* 0x041E56 movem.l d0-d1, $78(a4) */
                wr32(m, a4 + 0x7Cu, d1);
            }
            wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) + 1u)); /* 0x041E5C addq.b #$1, $75(a4) */

            a3 = a4 + 0x90u;                            /* 0x041E60 lea.l $90(a4), a3 */
            r->a[2] = a3;                               /* 0x041E64 movea.l a3, a2 */
            a3 += 0xE0u;                                /* 0x041E66 adda.w #$e0, a3 */
            d0 = rd32(m, a4 + 0x88u);                   /* 0x041E6A movem.l $88(a4), d0-d1 */
            d1 = rd32(m, a4 + 0x8Cu);
            d0 = (d0 & 0xFFFFFF00u) + rd32(m, a3 + 0x08u); /* 0x041E70..0x041E78 */
            d1 = (d1 & 0xFFFFFF00u) + rd32(m, a3 + 0x0Cu); /* 0x041E74..0x041E7C */
            wr32(m, r->a[2] + 0x08u, d0);               /* 0x041E80 movem.l d0-d1, $8(a2) */
            wr32(m, r->a[2] + 0x0Cu, d1);
        }
    }

    a3 = a4 + 0x90u;                                    /* 0x041E86 lea.l $90(a4), a3 */
    d0 = rd32(m, a4 + 0x18u);                           /* 0x041E8A movem.l $18(a4), d0-d1 */
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a3 + 0x08u, rd32(m, a3 + 0x08u) + d0);      /* 0x041E90 add.l d0, $8(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d1);      /* 0x041E94 add.l d1, $c(a3) */
    a3 += 0xE0u;                                        /* 0x041E98 adda.w #$e0, a3 */
    wr32(m, a3 + 0x08u, rd32(m, a3 + 0x08u) + d0);      /* 0x041E9C add.l d0, $8(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d1);      /* 0x041EA0 add.l d1, $c(a3) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[3] = a3;

    push_long(m, r, 0x00041EA8u);                       /* 0x041EA4 jsr $42098(pc) */
    sGl_042098(m, r);
    r->a[7] += 4u;                                      /* 0x041EA8 rts */
    return 0;
}
