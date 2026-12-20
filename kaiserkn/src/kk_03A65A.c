/* ROM 0x03A65A: task segment; pop return address into A4, set D0=0x34, and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via jsr $A86). */
#include "kk_auto.h"

int Kk_03A65A(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = rd32(m, r->a[7]);                                    /* 0x03A65A movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->d[0] = 0x00000034u;                                         /* 0x03A65C moveq #$34, d0 */
    push_long(m, r, 0x0003A664u);                                  /* 0x03A65E jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

    /* 0x03A664 moveq #$0, d0 ; 0x03A666 jmp (a4) (no capture reaches it yet, not counted) */
}
