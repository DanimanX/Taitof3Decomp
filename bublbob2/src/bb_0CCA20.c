/* ROM 0x0CCA20: continuation of the aiming code at 0x0CC9FA (entered by its
 * fall-through, not by a jsr): it measures the angle between the object A6 and
 * its target A6+0x7C (0x0BDC16 over the 22 argument bytes above SP), recomputes
 * the velocity from that angle and speed 0x40 (0x0BDD3E) and stores the two
 * velocity longs in A6+0x68/A6+0x6C; bit 0 of A6+3 becomes the sign of
 * (angle + 0x40), the frame counter A6+0x73 is bumped and the global
 * A5+0x6EE4 is cleared. Ends with bra 0x0CCAA6 (the rts of the next block). */
#include "bb_auto.h"

int Bb_0CCA20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0;

    push_long(m, r, 0x0CCA26u);                 /* 0x0CCA20 jsr $bdc16.l */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0 = rd16(m, sp + 4u);                      /* 0x0CCA26 move.w $4(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = rd32(m, sp);                      /* 0x0CCA2A move.l (a7),d1 */
    r->a[7] = sp + 0x16u;                       /* 0x0CCA2C adda.w #$16,a7 */
    d0 = (uint16_t)((d0 >> 8) & 0x00FFu);       /* 0x0CCA30-0x0CCA32 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d0);                        /* 0x0CCA36 move.w d0,-(a7) */
    push_word(m, r, 0x0040u);                   /* 0x0CCA38 move.w #$40,-(a7) */
    push_long(m, r, 0u);                        /* 0x0CCA3C */
    push_long(m, r, 0u);                        /* 0x0CCA42 */
    push_long(m, r, 0x0CCA4Eu);                 /* 0x0CCA48 jsr $bdd3e.l */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, r->a[6] + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0CCA4E move.l $4(a7) */
    wr32(m, r->a[6] + 0x6Cu, rd32(m, r->a[7]));      /* 0x0CCA54 move.l (a7) */
    r->a[7] += 0x0Cu;                           /* 0x0CCA58 adda.w #$c,a7 */
    wr8(m, r->a[6] + 0x3u, (uint8_t)(rd8(m, r->a[6] + 0x3u) & (uint8_t)~0x01u)); /* 0x0CCA5C bclr #0 */
    d0 = (uint16_t)(r->d[0] + 0x0040u);         /* 0x0CCA62 addi.b #$40,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((d0 & 0x0080u) != 0u)                   /* 0x0CCA66 tst.b/bpl */
        wr8(m, r->a[6] + 0x3u, (uint8_t)(rd8(m, r->a[6] + 0x3u) | 0x01u)); /* 0x0CCA6A bset #0 */
    wr8(m, r->a[6] + 0x73u, (uint8_t)(rd8(m, r->a[6] + 0x73u) + 1u)); /* 0x0CCA70 addq.b */
    wr16(m, F3_A5 + 0x6EE4u, 0u);               /* 0x0CCA74 clr.w */
    /* 0x0CCA78 bra 0x0CCAA6: captured exit at the rts of the next block */
    r->a[7] = sp + 0x16u;
    return 0;
}
