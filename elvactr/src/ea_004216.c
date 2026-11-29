/* ROM 0x004216: script-opcode guard. The object script interpreter at 0x4070
 * fetches a long from the script stream into D0 and, for four of its opcodes
 * (0x40C2/0x40D0/0x40DE/0x40EC: "move.l (A3)+,D0 ; bsr.w 0x4216 ;
 * move.l D0,d16(A4)"), calls this routine with that long. Only when the value
 * is the sentinel 0x3FF0 (the address of the 0x3FF0 "clr.l (A4) ; rts"
 * terminator) does it arm the object's delay/step counter at A4+0x44 with 1;
 * otherwise it just returns. It is a leaf: no stack frame, no callee, and it
 * modifies no register — only the word at A4+0x44 can change. */
#include "ea_auto.h"

int Ea_004216(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    if (r->d[0] == 0x00003FF0u) {              /* 0x004216 cmpi.l #$3ff0,d0 */
        wr16(m, r->a[4] + 0x44u, 1u);          /* 0x00421E move.w #$1,$44(a4) */
    }
    r->a[7] = sp + 4u;                         /* 0x004224 rts */
    return 0;
}
