/* ROM 0x0335A0: fighter AI state segment: load animation params from 0x031EF8 and call Kk_02AA50 (which yields 1 frame at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0335A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0335B8u: goto L_0335B8;
    case 0x0335CCu: goto L_0335CC;
    case 0x0335DAu: goto L_0335DA;
    default: goto L_0335A0;
    }

L_0335A0:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x0335A0 move.w #$6, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0335A4 swap d0 */
    r->a[0] = 0x031EF8u;                                               /* 0x0335A6 lea.l $31ef8.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0335AC move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x0335AE move.l $2(a0), d1 */
    push_long(m, r, 0x0335B8u);                                        /* 0x0335B2 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0335B8:
    push_long(m, r, 0x0335BCu);                                        /* 0x0335B8 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030FBCu);           /* 0x0335BC beq.w $30fbc */
    r->d[0] = 0x300080u;                                               /* 0x0335C0 move.l #$300080, d0 */
    push_long(m, r, 0x0335CCu);                                        /* 0x0335C6 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0335CC:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x0335CC beq.w $30ff6 */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x0335D0 move.w #$17, d0 */
    push_long(m, r, 0x0335DAu);                                        /* 0x0335D4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0335DA:
    return leave(r, 0x030FBCu);                                        /* 0x0335DA bra.w $30fbc */
}
