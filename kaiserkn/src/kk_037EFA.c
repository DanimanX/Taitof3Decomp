/* ROM 0x037EFA: pop return address into A4, roll Kk_001FFA until (D0.w & 7) < 5, add 0x2E, and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037EFA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037F16u: goto L_037F16;
    default: goto L_037EFA;
    }

L_037EFA:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x037EFA movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_037EFE:
    push_long(m, r, 0x037F02u);                                        /* 0x037EFE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x037F02 andi.w #$7, d0 */
    if ((int16_t)r->d[0] >= 5) goto L_037EFE;                          /* 0x037F06 cmpi.w #$5, d0; 0x037F0A bge.b $37efe */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));          /* 0x037F0C addi.w #$2e, d0 */
    push_long(m, r, 0x037F16u);                                        /* 0x037F10 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037F16:
    return leave(r, r->a[4]);                                          /* 0x037F16 jmp (a4) */
}
