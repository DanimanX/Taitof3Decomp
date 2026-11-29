/* ROM 0x003FDE: hand the frame to the script-selected body pointer the object
 * holds at A4+0x14 -- a 6-byte tail-jump stub, PC = *(uint32 *)(A4+0x14):
 *
 *   003FDE  jmp ([$14, a4])        ; 4E F4 01 61 00 14
 *
 * Extension word 0x0161 is a 68020 full-format word (bit 8 set), so the
 * target is the LONG at A4 + 0x14 (word base displacement 0x14, no index).
 * A4 is the script-driven object block used by Ea_003FBE: script cursor at
 * A4+0x1C, phase slot long at A4+0x0C, callback slots at 0x10/0x14/0x18.
 * The script opcode-3 handler 0x0040DE installs the A4+0x14 slot from a
 * script long -- "move.l (a3)+,d0 ; bsr.w $4216 ; move.l d0,$14(a4) ;
 * bra.w $41fe" -- so the slot is task state, not a ROM constant.  Ea_003FBE
 * reaches this stub through its 0x3FD2/0x3FD8 dispatch chain.
 *
 * In the captured play (P_play3500, 30 calls) every object carries 0x0A8A7A
 * in the slot: the panel "call button" body, already translated bit-exact.
 * Neighbouring stubs hop one slot further when a slot holds a stub itself
 * (003FDE -> 0x18 = jmp ([$18,a4])); 0x0A8D42 is the other 0x0A8xxx body
 * with the same SP+4 tail shape.  Any other value returns -1.
 *
 * A `jmp` is a tail call: nothing is pushed and no register is touched on
 * the way in, so the body runs with this routine's caller frame on the stack
 * and its own rts consumes that return address, leaving A7 = entry SP + 4. */
#include "ea_auto.h"

int Ea_003FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t t = rd32(m, a4 + 0x14u);              /* 0x003FDE jmp ([$14,a4]) */

    switch (t) {
    case 0x0A8A7Au: return Ea_0A8A7A(m, r);        /* panel "call button" body */
    case 0x0A8D42u: return Ea_0A8D42(m, r);        /* state install, then 0x3FEA */
    case 0x003FE4u: {                              /* a stub in the slot: hop on */
        uint32_t t2 = rd32(m, a4 + 0x18u);         /* 0x003FE4 jmp ([$18,a4]) */
        if (t2 == 0x0A8BA4u)
            return Ea_0A8BA4(m, r);                /* wounded/hit step body */
        break;
    }
    default:
        break;
    }

    r->a[7] += 4u;                                 /* unknown body's rts */
    return -1;                                     /* tail target not decompiled */
}
