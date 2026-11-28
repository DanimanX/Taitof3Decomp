/* ROM 0x150F1C: clamp two word indices to [0, 0xE7] and copy that inclusive
 * run of words between two word tables, unless A5+0x1C36 is non-zero:
 *
 *   150F1C  link.w a6,#0 ; movem.l d5-d7/a1,-(sp)
 *   150F24  tst.w 0x1C36(a5) ; bne 0x150F8A      (nothing copied)
 *   150F2C  a0 = (long)8(a6) + (int16)w[A5-0x7EC0]
 *   150F34  a1 = 0x41DB64 + (int16)w[A5-0x7EC0]
 *   150F3E  d7 = 0xC(a6) ; d6 = 0xE(a6)          (low word only)
 *   150F46  cmp2.w bounds (0, 0xE7) ; bcc skips the clamp block
 *   150F76  if (d7 > d6) exg.l d6,d7 ; then copy words index d7..d6
 *   150F8A  movem.l (a7)+,d5-d7/a1 ; unlk a6 ; rts
 *
 * The CMP2 register/size specifier word comes before the EA, so the bounds
 * pair really sits at 0x150E6E (0x0000, 0x00E7) - exactly the two words the
 * inline clamp at 0x150F4E/0x150F66 reloads. */
#include "ea_auto.h"

/* ROM 0x150F46 / 0x150F5E: cmp2.w [0x150E6E],Dn ; bcc skips this. Out of
 * bounds clamps to the far bound (0x150F4E: cmp.w lo,Dn ; bgt -> hi, else lo). */
static uint32_t clamp_idx(const f3mem_t *m, uint32_t v)
{
    int16_t n = (int16_t)(uint16_t)v;
    int16_t lo = (int16_t)rd16(m, 0x00150E6Eu);
    int16_t hi = (int16_t)rd16(m, 0x00150E70u);

    if (n < lo || n > hi)                      /* 0x150F4C bcc not taken */
        n = (n > lo) ? hi : lo;                /* 0x150F4E..0x150F5A */
    return (v & 0xFFFF0000u) | (uint32_t)(uint16_t)n;
}

int Ea_150F1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[7] - 4u;                /* 0x150F1C link.w a6,#0 */
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0, a1;

    wr32(m, a6, r->a[6]);                      /* link saves a6 */

    /* 0x150F20 movem.l d5-d7/a1,-(sp): a1 highest, then d7,d6,d5 downward */
    a1 = r->a[1];
    r->a[7] = a6 - 16u;
    wr32(m, a6 - 16u, d5);
    wr32(m, a6 - 12u, d6);
    wr32(m, a6 - 8u, d7);
    wr32(m, a6 - 4u, a1);

    if (rd16(m, a5 + 0x1C36u) == 0u) {         /* 0x150F24 tst.w / 0x150F28 bne */
        int32_t off = (int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);

        a0 = rd32(m, a6 + 8u) + (uint32_t)off;  /* 0x150F2C movea.l 8(a6),a0 */
                                                /* 0x150F30 adda.w -0x7EC0(a5),a0 */
        a1 = 0x0041DB64u + (uint32_t)off;       /* 0x150F34 lea / 0x150F3A adda.w */
        d7 = (d7 & 0xFFFF0000u) | (uint32_t)rd16(m, a6 + 0x0Cu);  /* 0x150F3E */
        d6 = (d6 & 0xFFFF0000u) | (uint32_t)rd16(m, a6 + 0x0Eu);  /* 0x150F42 */

        d6 = clamp_idx(m, d6);                  /* 0x150F46 cmp2.w / bcc */
        d7 = clamp_idx(m, d7);                  /* 0x150F5E cmp2.w / bcc */

        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) {   /* 0x150F76 cmp.w */
            uint32_t t = d6;                    /* 0x150F7C exg.l d6,d7 */
            d6 = d7;
            d7 = t;
        }

        do {
            int32_t i = (int32_t)(int16_t)(uint16_t)d7;
            /* 0x150F7E move.w (a0,d7.w*2),(a1,d7.w*2) */
            wr16(m, a1 + (uint32_t)(i * 2), rd16(m, a0 + (uint32_t)(i * 2)));
            d7 = (d7 & 0xFFFF0000u) | ((d7 + 1u) & 0xFFFFu);   /* 0x150F84 addq.w */
        } while ((int16_t)(uint16_t)d7 <= (int16_t)(uint16_t)d6); /* 0x150F86..88 */

        r->a[0] = a0;                           /* a0 is not in the movem list */
        r->a[1] = a1;
    }

    /* 0x150F8A movem.l (a7)+,d5-d7/a1 */
    r->d[5] = rd32(m, a6 - 16u);
    r->d[6] = rd32(m, a6 - 12u);
    r->d[7] = rd32(m, a6 - 8u);
    r->a[1] = rd32(m, a6 - 4u);
    r->a[6] = rd32(m, a6);                     /* 0x150F8E unlk a6 */
    r->a[7] = a6 + 8u;                         /* 0x150F90 rts pops the caller PC */
    return 0;
}
