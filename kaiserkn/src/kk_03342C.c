/* ROM 0x03342C: AI handlers 0x03342C-0x03347D (targets of the weight table 0x0330FA), ending in 0x030FBC, 0x030FF6, 0x030FFC */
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

int Kk_03342C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033442u: goto L_033442;
    case 0x033450u: goto L_033450;
    case 0x033472u: goto L_033472;
    default: goto L_03342C;
    }

L_03342C:
    if ((uint16_t)r->d[2] > 0xB0u) return leave(r, 0x030FBCu);         /* 0x03342C cmpi.w #$b0, d2; 0x033430 bhi.w $30fbc */
    if ((uint16_t)r->d[2] < 0x80u) return leave(r, 0x030FBCu);         /* 0x033434 cmpi.w #$80, d2; 0x033438 bcs.w $30fbc */
    push_long(m, r, 0x033442u);                                        /* 0x03343C jsr $334d6.l */
    return leave(r, 0x0334D6u);
L_033442:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x033442 beq.w $30ff6 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x033446 move.w #$2e, d0 */
    push_long(m, r, 0x033450u);                                        /* 0x03344A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033450:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x033450 beq.w $30fbc */
    push_long(m, r, 0x03345Au);                                        /* 0x033454 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03345Eu);                                        /* 0x03345A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x03345E btst.b #$0, d0; 0x033462 beq.w $30fbc */
    r->d[0] = 0x600090u;                                               /* 0x033466 move.l #$600090, d0 */
    push_long(m, r, 0x033472u);                                        /* 0x03346C jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033472:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x030FFCu);   /* 0x033472 tst.w $138(a2); 0x033476 bne.w $30ffc */
    return leave(r, 0x030FBCu);                                        /* 0x03347A bra.w $30fbc */
}
