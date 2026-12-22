/* ROM 0x037F1C: pop return address into A4, roll Kk_001FFA until (D0.w & 3) != 3, add 0x33, and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037F1C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037F38u: goto L_037F38;
    default: goto L_037F1C;
    }

L_037F1C:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x037F1C movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_037F20:
    push_long(m, r, 0x037F24u);                                        /* 0x037F20 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037F24 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_037F20;                        /* 0x037F28 cmpi.w #$3, d0; 0x037F2C beq.b $37f20 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x33u));          /* 0x037F2E addi.w #$33, d0 */
    push_long(m, r, 0x037F38u);                                        /* 0x037F32 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037F38:
    return leave(r, r->a[4]);                                          /* 0x037F38 jmp (a4) */
}
