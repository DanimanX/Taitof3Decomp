/* ROM 0x000892: per-frame tail of the boot/attract task loop (resume point
 * after the Line-A 0xA010 yield at 0x00088E): drop the suspend word, run
 * 0x000976 / 0x00099A / 0x00657A and copy the long A5-0x3280 to A5-0x3284,
 * then branch back to the yield at 0x00088A.
 * PREFIX ONLY: the capture exits at 0x00088A (the yield's `move.w #$1,-(a7)`).
 * The ROM word 0x00000308 is zero in this image, so the 0x0008AA jsr 0x0008B6
 * path is never taken (0x0008B6 is not translated). */
#include "bb_auto.h"

int Bb_000892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                               /* 0x000892 addq.l #$2,a7 */
    push_long(m, r, 0x00000898u);                /* 0x000894 bsr.w $976 */
    if (Bb_000976(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000089Cu);                /* 0x000898 bsr.w $99a */
    if (Bb_00099A(m, r) < 0)
        return -1;
    push_long(m, r, 0x000008A2u);                /* 0x00089C jsr $657a.l */
    if (Bb_00657A(m, r) < 0)
        return -1;
    if (rd16(m, 0x00000308u) != 0u)              /* 0x0008A2 tst.w $308.l ; 0x0008A8 beq */
        return -1;                               /* 0x0008AA jsr $8b6(pc): no capture reaches it yet */
    wr32(m, a5 - 0x3284u, rd32(m, a5 - 0x3280u)); /* 0x0008AE move.l -$3280(a5),-$3284(a5) */
    /* 0x0008B4 bra.b $88a: capture exit. */
    return 0;
}
