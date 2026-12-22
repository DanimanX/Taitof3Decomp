/* ROM 0x03A5CC: pop return addr to A4, set D0=0x30, and call Kk_02A96A (yields 1 frame via jsr $A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A5CC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A5E6u: goto L_03A5E6;
    default: goto L_03A5CC;
    }

L_03A5CC:
    r->d[0] = 3u;                                                      /* 0x03A5CC moveq #$3, d0 */
    goto L_03A5DA;                                                     /* 0x03A5CE bra.b $3a5da */
L_03A5DA:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x03A5DA movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Du));          /* 0x03A5DC addi.w #$2d, d0 */
    push_long(m, r, 0x03A5E6u);                                        /* 0x03A5E0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A5E6:
    r->d[0] = 0u;                                                      /* 0x03A5E6 moveq #$0, d0 */
    return leave(r, r->a[4]);                                          /* 0x03A5E8 jmp (a4) */
}
