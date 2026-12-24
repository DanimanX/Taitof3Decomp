/* ROM 0x033662: roll non-zero 32-bit PRNG via 0x001FF4, pick entry from pointer table 0x0332FC[D0&7], check range with Kk_02AC2E(0x00A00000|A0[2]), then call Kk_02A96A(A0[0]) (yields at 0x000A86). */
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

int Kk_033662(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033686u: goto L_033686;
    case 0x033692u: goto L_033692;
    default: goto L_033662;
    }

L_033662:
    push_long(m, r, 0x033666u);                                        /* 0x033662 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_033662;                        /* 0x033666 beq.b $33662 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x033668 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03366C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03366E add.w d0, d0 */
    r->a[0] = rd32(m, 0x0332FCu + (uint32_t)(int16_t)r->d[0]);         /* 0x033670 movea.l $fc8a(a16, d0.w), a0 */
    r->d[0] = 0xA00000u;                                               /* 0x033676 move.l #$a00000, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u));                /* 0x03367C move.w $2(a0), d0 */
    push_long(m, r, 0x033686u);                                        /* 0x033680 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033686:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x033686 beq.w $30ff6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x03368A move.w (a0), d0 */
    push_long(m, r, 0x033692u);                                        /* 0x03368C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033692:
    return leave(r, 0x030FBCu);                                        /* 0x033692 bra.w $30fbc */
}
