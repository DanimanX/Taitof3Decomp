/* ROM 0x03663A: AI handlers 0x03663A-0x03666D (targets of the weight table 0x0361DE), ending in 0x0337C8, 0x03380C */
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

int Kk_03663A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03664Eu: goto L_03664E;
    case 0x03666Au: goto L_03666A;
    default: goto L_03663A;
    }

L_03663A:
    push_long(m, r, 0x03663Eu);                                        /* 0x03663A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03663E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03663A;                        /* 0x036642 beq.w $3663a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x036646 lsl.w #$2, d0 */
    push_long(m, r, 0x03664Eu);                                        /* 0x036648 jsr $2ab66.l */
    return leave(r, 0x02AB66u);
L_03664E:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x03380Cu);   /* 0x03664E tst.w $138(a2); 0x036652 bne.w $3380c */
    push_long(m, r, 0x03665Au);                                        /* 0x036656 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03665A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03665E add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03666Eu + (uint32_t)(int16_t)r->d[0])); /* 0x036660 move.w $3666e(pc, d0.w), d0 */
    push_long(m, r, 0x03666Au);                                        /* 0x036664 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03666A:
    return leave(r, 0x0337C8u);                                        /* 0x03666A bra.w $337c8 */
}
