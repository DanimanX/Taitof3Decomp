/* ROM 0x16D32E: decide whether object A4 leaves its "moving" script.  With
 * A4+0xAC non-zero it leaves when the signed long velocity A4+0x64 is not
 * negative; with A4+0xAC zero it leaves when that velocity is not positive
 * (i.e. the object is at rest or rising/floating).  Leaving installs the next
 * script 0x16D8D8 at A4+0x1C, points A4+0x20 at the A4+0x34 block and clears
 * A4+0x44.  Every exit ends in 0x003FDE = jmp ([$14,A4]). */
#include "ea_auto.h"

int Ea_16D32E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int leave;

    /* 0x16D32E tst.w $ac(a4) ; 0x16D332 beq.b $16d33c ; 0x16D334 tst.l $64(a4) ;
     * 0x16D338 bge.b $16d344 ; 0x16D33A bra.b $16d358 */
    if (rd16(m, a4 + 0xACu) != 0u)
        leave = (int32_t)rd32(m, a4 + 0x64u) >= 0;
    else
        /* 0x16D33C tst.l $64(a4) ; 0x16D340 ble.b $16d344 ; 0x16D342 bra.b $16d358 */
        leave = (int32_t)rd32(m, a4 + 0x64u) <= 0;

    if (leave) {
        /* 0x16D344 move.l #$16d8d8,$1c(a4) ; 0x16D34C lea.l $34(a4),a0 ;
         * 0x16D350 move.l a0,$20(a4) ; 0x16D354 clr.w $44(a4) */
        wr32(m, a4 + 0x1Cu, 0x0016D8D8u);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, r->a[0]);
        wr16(m, a4 + 0x44u, 0u);
    }
    /* 0x16D358 jmp $3fde.w (the cap stops at the dispatch) */
    return 0;
}
