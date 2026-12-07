/* ROM 0x0A8A08: one tick of the "elevator panel watched by the player" script.
 * It probes the actor's own position through 0x0045B2 (a solidity test at
 * (A4+0x46, A4+0x4A+1) via 0x0BD546/0x0BD516), and while that probe does not
 * report a negative result it lets the actor ride: the long velocity at
 * A4+0x68 is added to the actor's Y A4+0x4A and the velocity itself grows by
 * 0x800.  The negative-probe arm installs the fall/settle script 0x0A9486 at
 * A4+0x1C with the A4+0x34 block in A4+0x20 and clears A4+0x44: 0x0045B2
 * reports a negative word when the tile probe found a solid cell (the flag is
 * the N bit 0x0BD516's ext.w leaves, not the restored D0).  Both arms end in
 * the shared tail jump 0x003FDE = jmp ([$14,A4]). */
#include "ea_auto.h"

/* 0x0045B2: probe (A4+0x46, A4+0x4A+1) and fold the result to the 0/1/2 word
 * 0x0BD546 returned, or 0xFFFF when the point stands on a solid cell. */
static void h_45B2(const f3mem_t *m, f3regs_t *r)
{
    /* The verified 0x0045B2 (map bit, both cmp2 bounds, sign-extending movem.w, A0 on the record). */
    uint32_t sp = r->a[7];

    (void)Ea_0045B2(m, r);
    r->a[7] = sp;                                    /* the caller pops the return address */
}

int Ea_0A8A08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0A8A08 jsr $45b2.w */
    push_long(m, r, 0x0A8A0Cu);
    h_45B2(m, r);
    r->a[7] += 4u;                                     /* 0x0A8A0C: the rts popped it */
    /* 0x0A8A0C tst.w d0 ; 0x0A8A0E blt.b $a8a24 */
    if ((int16_t)(uint16_t)r->d[0] < 0) {
        /* 0x0A8A24 move.l #$a9486,$1c(a4) ; 0x0A8A2C lea.l $34(a4),a0 ;
         * 0x0A8A30 move.l a0,$20(a4) ; 0x0A8A34 clr.w $44(a4) */
        wr32(m, a4 + 0x1Cu, 0x000A9486u);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, r->a[0]);
        wr16(m, a4 + 0x44u, 0u);
    } else {
        /* 0x0A8A10 move.l $68(a4),d0 ; 0x0A8A14 add.l d0,$4a(a4) ;
         * 0x0A8A18 addi.l #$800,$68(a4) */
        r->d[0] = rd32(m, a4 + 0x68u);
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + r->d[0]);
        wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) + 0x00000800u);
    }
    /* 0x0A8A20 / 0x0A8A38 jmp $3fde.w (the cap stops at the dispatch) */
    return 0;
}
