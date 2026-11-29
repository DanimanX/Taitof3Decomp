/* ROM 0x0A8D42: the "install this state" tail of an 0x0A8xxx actor handler.
 * Reached by fallthrough from 0x0A8D3E, which loads the script 0x0AB9F2 into
 * +0x1C and then does `lea $34(a4),a0' (the state's data block inside the
 * object).  It stores that A0 into the actor's +0x20 field, clears the +0x44
 * gate counter, then tail-jumps into the shared 0x003FEA epilogue, which
 * queues the actor's draw record (0x003FF4) and re-arms 0x003FBE as the
 * object's next task body.  The same three instructions are inlined at
 * 0x0A8CE2 and 0x0A8D0E.
 *
 *   0A8D42  move.l a0,$20(a4)
 *   0A8D46  clr.w  $44(a4)
 *   0A8D4A  jmp    $3fea.w      -> 003FEA bsr $3ff4 ; 003FEE bra $3fb6
 *   003FB6  lea $3fbe(pc),a6 ; move.l a6,(a4) ; rts */
#include "ea_auto.h"

int Ea_0A8D42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    /* 0x003FF4 builds its D1 local from .w reads of the object, so the shared
     * helper returns D1 with a zero high half; the ROM's D1 ops underneath it
     * are only move.w/add.w/sub.w, i.e. the entry high half survives. */
    uint32_t d1hi = r->d[1] & 0xFFFF0000u;

    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x0A8D42 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                   /* 0x0A8D46 clr.w $44(a4) */

    /* 0x0A8D4A jmp $3fea.w ; 0x003FEA bsr $3ff4 queues the draw record
     * (skipped inside 0x3FF4 while +0xB4 is set) */
    Ea_003FF4(m, r);
    r->d[1] = d1hi | (r->d[1] & 0xFFFFu);        /* D0 is written whole by 0x4856 */

    /* 0x003FEE bra $3fb6: lea $3fbe(pc),a6 ; move.l a6,(a4) ; rts */
    r->a[6] = 0x00003FBEu;
    wr32(m, a4 + 0x0000u, 0x00003FBEu);
    r->a[7] = sp + 4u;
    return 0;
}
