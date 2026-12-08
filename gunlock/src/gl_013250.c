/* ROM 0x013250: build a small parameter block at A4 (the current object/frame record):
 * clear fields +0x08/+0x0C, store D0 at +0x10, low word of D1 at +0x14, clear +0x18,
 * store $FFC0 at +0x1A, A0 at +0x1C, the pointer at $40569C at +0x24 and a 0 flag byte
 * at +0x30 (C is 0 from the preceding clr.w, so sf.b stores 0). No registers change. */
#include "gl_auto.h"

int Gl_013250(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];

    wr32(m, a4 + 0x08u, 0u);                       /* 0x013250 clr.l $8(a4)   */
    wr32(m, a4 + 0x0Cu, 0u);                       /* 0x013254 clr.l $c(a4)   */
    wr32(m, a4 + 0x10u, d0);                       /* 0x013258 move.l d0,$10  */
    wr16(m, a4 + 0x14u, (uint16_t)(d0 ? 0u : 0u) | (uint16_t)r->d[1]); /* 0x01325C move.w d1,$14 */
    wr16(m, a4 + 0x18u, 0u);                       /* 0x013260 clr.w $18(a4)  */
    wr16(m, a4 + 0x1Au, 0xFFC0u);                  /* 0x013264 move.w #$ffc0,$1a */
    wr32(m, a4 + 0x1Cu, a0);                       /* 0x01326A move.l a0,$1c  */
    wr32(m, a4 + 0x24u, rd32(m, a5 - 0x2964u));    /* 0x01326E move.l -$2964(a5),$24 */
    wr8(m, a4 + 0x30u, 0u);                        /* 0x013274 sf.b $30(a4): C=0 from clr.w */

    r->a[7] = r->a[7] + 4u;                        /* 0x013278 rts pops the caller's PC */
    return 0;
}
