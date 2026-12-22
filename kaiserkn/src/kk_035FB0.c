/* ROM 0x035FB0: AI handlers 0x035FB0-0x035FE1 (ptr targets of the jump table 0x035F42), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_035FB0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035FBCu: goto L_035FBC;
    case 0x035FDEu: goto L_035FDE;
    default: goto L_035FB0;
    }

L_035FB0:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x035FB0 move.w #$1, $58(a2) */
    push_long(m, r, 0x035FBCu);                                        /* 0x035FB6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035FBC:
    if (rd16(m, r->a[2] + 0x138u) == 0u) return leave(r, 0x0337C8u);   /* 0x035FBC tst.w $138(a2); 0x035FC0 beq.w $337c8 */
    if ((uint16_t)r->d[2] > 0xC0u) goto L_035FB0;                      /* 0x035FC4 cmpi.w #$c0, d2; 0x035FC8 bhi.w $35fb0 */
    push_long(m, r, 0x035FD0u);                                        /* 0x035FCC jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x035FD0 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x31u));          /* 0x035FD4 addi.w #$31, d0 */
    push_long(m, r, 0x035FDEu);                                        /* 0x035FD8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035FDE:
    return leave(r, 0x0337C8u);                                        /* 0x035FDE bra.w $337c8 */
}
