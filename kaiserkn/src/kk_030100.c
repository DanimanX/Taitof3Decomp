/* ROM 0x030100: pop return address into A4, pick action 7 if A2+0x2C projectile has bit 7 at +1 else random 0x2E..0x32 via Kk_001FFA, and tail-call Kk_02A96A (yields via 0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_030100(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030126u: goto L_030126;
    case 0x030130u: goto L_030130;
    default: goto L_030100;
    }

L_030100:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x030100 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_030128; /* 0x030104 tst.b ([$2c, a2], $1); 0x03010C bmi.b $30128 */
L_03010E:
    push_long(m, r, 0x030112u);                                        /* 0x03010E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x030112 andi.w #$7, d0 */
    if ((int16_t)r->d[0] >= 5) goto L_03010E;                          /* 0x030116 cmpi.w #$5, d0; 0x03011A bge.b $3010e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));          /* 0x03011C addi.w #$2e, d0 */
    push_long(m, r, 0x030126u);                                        /* 0x030120 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030126:
    return leave(r, r->a[4]);                                          /* 0x030126 jmp (a4) */
L_030128:
    r->d[0] = 7u;                                                      /* 0x030128 moveq #$7, d0 */
    push_long(m, r, 0x030130u);                                        /* 0x03012A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030130:
    return leave(r, r->a[4]);                                          /* 0x030130 jmp (a4) */
}
