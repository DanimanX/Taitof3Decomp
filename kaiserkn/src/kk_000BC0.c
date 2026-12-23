/* ROM 0x000BDC: also translated in this file (lines with its addresses) */
/* ROM 0x000BC0, 0x000BDC: bump the lock byte of every active task slot (0x408162..0x40E161, stride 0x200)
 * and mark the current task (pointer at 0x40E162) with 0xFFFF at its -2 word.
 * 0x000BDC is Ghidra's separate entry in the middle of the movea.l $40e162.l,a6 at 0x000BDA.
 * Called from the debug-menu "COLOR EDIT" entry 0x009978 (jsr $bc0.l at 0x009980).
 * inj.py 000BC0 P_play2500 000276 N=10
 */
#include "kk_auto.h"

int Kk_000BC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                          /* 0x000BC0 move.l a6,-(a7) */
    for (a6 = 0x408162u; a6 < 0x40E162u; a6 += 0x200u) { /* 0x000BC2 lea; 0x000BCE..0x000BD8 lea $200(a6),a6 ; cmpa.l ; bcs */
        if (rd16(m, a6) != 0u)                         /* 0x000BC8 tst.w (a6) ; 0x000BCA beq.b $bce */
            wr8(m, a6, (uint8_t)(rd8(m, a6) + 1u));    /* 0x000BCC addq.b #$1,(a6) */
    }
    a6 = rd32(m, 0x40E162u);                           /* 0x000BDA movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0xFFFFu);                         /* 0x000BE0 move.w #$ffff,-$2(a6) */
    r->a[6] = rd32(m, r->a[7]);                        /* 0x000BE6 movea.l (a7)+,a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x000BE8 rts */
    return 0;
}
