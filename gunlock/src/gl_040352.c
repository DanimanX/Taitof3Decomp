/* ROM 0x040352: transition to state 0x040388 (unless +0xD0 is non-zero, jumping
 * to 0x0407FC), initialize +0xB4/+0x88/+0x76 and target X velocity +0xB0 toward
 * +0x78->+0x08, then fall through into 0x040388. */
#include "gl_auto.h"

int Gl_040352(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;
    int32_t d0;

    if (rd8(m, a4 + 0xD0u) != 0u) {                     /* 0x040352 tst.b $d0(a4) ; 0x040356 bne.w $407fc */
        return -1;                                      /* 0x0407FC (no capture reaches it yet, not counted) */
    }

    wr32(m, a4 + 0xB4u, 0x00000100u);                   /* 0x04035A move.l #$100, $b4(a4) */
    wr32(m, a4 + 0x04u, 0x00040388u);                   /* 0x040362 move.l #$40388, $4(a4) */
    wr16(m, a4 + 0x88u, 0x000Eu);                       /* 0x04036A move.w #$e, $88(a4) */
    wr16(m, a4 + 0x76u, 0u);                            /* 0x040370 clr.w $76(a4) */

    a1 = rd32(m, a4 + 0x78u);                           /* 0x040374 movea.l $78(a4), a1 */
    r->a[1] = a1;
    d0 = (int32_t)rd32(m, a4 + 0x08u) - (int32_t)rd32(m, a1 + 0x08u); /* 0x040378..0x04037C */
    d0 = -d0;                                           /* 0x040380 neg.l d0 */
    d0 >>= 7;                                           /* 0x040382 asr.l #$7, d0 */
    r->d[0] = (uint32_t)d0;
    wr32(m, a4 + 0xB0u, (uint32_t)d0);                  /* 0x040384 move.l d0, $b0(a4) */

    return Gl_040388(m, r);                             /* fall through into 0x040388 */
}
