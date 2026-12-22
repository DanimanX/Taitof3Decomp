/* ROM 0x033A96: AI handlers 0x033A96-0x033AAB (reached by call 0x033A96), ending in 0x0337C8 */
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

int Kk_033A96(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033AA8u: goto L_033AA8;
    default: goto L_033A96;
    }

L_033A96:
    push_long(m, r, 0x033A9Au);                                        /* 0x033A96 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x033A9A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Fu));          /* 0x033A9E addi.w #$2f, d0 */
    push_long(m, r, 0x033AA8u);                                        /* 0x033AA2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033AA8:
    return leave(r, 0x0337C8u);                                        /* 0x033AA8 bra.w $337c8 */
}
