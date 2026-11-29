/* ROM 0x154ADC: point the animation script at the entry selected by the word
 * at A4+0x5A (index = value - 0x11D) in the long table at 0x154AFC, then
 * re-arm the script cursor: A4+0x20 = A4+0x34, A4+0x44 = 0.
 *
 *   154ADC  move.w $5a(a4),d0 ; subi.w #$11d,d0
 *   154AE4  lea.l $154afc(pc),a0
 *   154AE8  move.l (a0,d0.w*4),$1c(a4)
 *   154AEE  lea.l $34(a4),a0 ; move.l a0,$20(a4) ; clr.w $44(a4)
 *   154AFA  rts */
#include "ea_auto.h"

int Ea_154ADC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x5Au));         /* 0x154ADC */
    idx = (uint16_t)((uint16_t)r->d[0] - 0x011Du);            /* 0x154AE0 subi.w */
    r->d[0] = set_word(r->d[0], idx);

    r->a[0] = 0x154AFCu;                                      /* 0x154AE4 lea (0x16,PC),a0 */
    wr32(m, a4 + 0x1Cu,                                       /* 0x154AE8 */
         rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)idx * 4u));

    r->a[0] = a4 + 0x34u;                                     /* 0x154AEE lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                             /* 0x154AF2 */
    wr16(m, a4 + 0x44u, 0u);                                  /* 0x154AF6 */

    r->a[7] += 4u;                                            /* 0x154AFA rts */
    return 0;
}
