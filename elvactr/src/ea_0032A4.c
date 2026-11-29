/* ROM 0x0032A4: copy four byte arguments from the stack into the four
 * sound registers at 0xC007F8..0xC007FB (volume set).
 *
 *   0032A4  movem.l a0,-(SP)            ; save A0
 *   0032A8  A0 = 0xC007F8
 *   0032AE  (A0+0) = byte 0x9(SP)       ; SP already moved by the push
 *   0032B2  (A0+1) = byte 0xB(SP)
 *   0032B8  (A0+2) = byte 0xD(SP)
 *   0032BE  (A0+3) = byte 0xF(SP)
 *   0032C4  movem.l (SP)+,A0            ; restore A0
 *   0032C8  rts
 *
 * Every data register is untouched; only the four sound bytes change.
 * Stack bytes are read against the ENTRY SP: entry SP+5/+7/+9/+0xB. */
#include "ea_auto.h"

int Ea_0032A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint8_t b0, b1, b2, b3;

    r->a[7] = sp - 4u;                              /* 0x0032A4 movem.l a0,-(SP) */
    wr32(m, r->a[7] + 0u, a0);

    a0 = 0xC007F8u;                                 /* 0x0032A8 lea.l $c007f8.l,A0 */

    b0 = rd8(m, sp + 5u);                           /* 0x0032AE move.b 0x9(SP),(A0) */
    b1 = rd8(m, sp + 7u);                           /* 0x0032B2 move.b 0xB(SP),0x1(A0) */
    b2 = rd8(m, sp + 9u);                           /* 0x0032B8 move.b 0xD(SP),0x2(A0) */
    b3 = rd8(m, sp + 0x0Bu);                        /* 0x0032BE move.b 0xF(SP),0x3(A0) */

    wr8(m, a0 + 0u, b0);                            /* 0x0032AE */
    wr8(m, a0 + 1u, b1);                            /* 0x0032B2 */
    wr8(m, a0 + 2u, b2);                            /* 0x0032B8 */
    wr8(m, a0 + 3u, b3);                            /* 0x0032BE */

    r->a[0] = rd32(m, r->a[7] + 0u);                 /* 0x0032C4 movem.l (SP)+,A0 */
    r->a[7] = sp + 4u;                               /* 0x0032C8 rts pops the caller's PC */
    return 0;
}
