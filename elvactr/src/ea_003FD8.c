/* ROM 0x003FD8: hand the frame over to the object's AI body through the
 * callback slot at A4+0x10 -- a 6-byte tail-jump stub, PC = *(uint32 *)(A4+0x10):
 *
 *   003FD8  jmp ([$10, a4])
 *
 * A4 is the script-driven object block (see Ea_003FBE: the script cursor is at
 * A4+0x1C, the phase slot long at A4+0x0C, the callback slots at 0x10/0x14/0x18).
 * The script opcode-2 handler (0x0040D0) writes slot 0x10 from the script long.
 * The neighbouring stubs hop one slot further the same way:
 *
 *   003FDE  jmp ([$14, a4])
 *   003FE4  jmp ([$18, a4])
 *
 * The jump is a tail jump: nothing is pushed, so the dispatched-to body's own
 * rts pops *our* caller's return address and A7 ends at entry SP + 4.  The
 * visible work of the frame (D0/D1/A0/A1, the script-driven object fields and
 * the sprite list) comes from that body, which is the already translated
 * Ea_0A86A8 chain.  A slot value nobody has decompiled returns -1. */
#include "ea_auto.h"

int Ea_003FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t t;

    /* 0x003FD8 jmp ([$10,a4]) -- the AI body the script selected. */
    t = rd32(m, a4 + 0x10u);

    /* A slot holding the 0x003FDE / 0x003FE4 stubs just hops one slot on, as
     * those stubs themselves do (jmp ([$14,a4]) / jmp ([$18,a4])). */
    if (t == 0x003FDEu) {
        t = rd32(m, a4 + 0x14u);
        if (t == 0x003FE4u)
            t = rd32(m, a4 + 0x18u);
    } else if (t == 0x003FE4u) {
        t = rd32(m, a4 + 0x18u);
    }

    switch (t) {
    case 0x0A86A8u: return Ea_0A86A8(m, r);        /* object AI body */
    case 0x0A8A7Au: return Ea_0A8A7A(m, r);
    case 0x0A8BA4u: return Ea_0A8BA4(m, r);
    case 0x003FEAu: return Ea_003FEA(m, r);        /* draw, then 0x3FF0 */
    case 0x003FF0u: return Ea_003FF0(m, r);        /* clr.l (a4) ; rts */
    default:        return -1;                     /* slot value not decompiled */
    }
}
