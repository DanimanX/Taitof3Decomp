/* ROM 0x03A65A: task segment; pop return address into A4, set D0=0x34, and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via jsr $A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A65A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A664u: goto L_03A664;
    default: goto L_03A65A;
    }

L_03A65A:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x03A65A movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->d[0] = 0x34u;                                                   /* 0x03A65C moveq #$34, d0 */
    push_long(m, r, 0x03A664u);                                        /* 0x03A65E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A664:
    r->d[0] = 0u;                                                      /* 0x03A664 moveq #$0, d0 */
    return leave(r, r->a[4]);                                          /* 0x03A666 jmp (a4) */
}
