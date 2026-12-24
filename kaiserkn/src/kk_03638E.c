/* ROM 0x03638E: AI handlers 0x03638E-0x0363DD (targets of the weight table 0x0361DE), ending in 0x0337C8, 0x033806, 0x03380C */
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

int Kk_03638E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0363AEu: goto L_0363AE;   /* other entry of this span */
    case 0x0363A6u: goto L_0363A6;
    case 0x0363C6u: goto L_0363C6;
    case 0x0363CEu: goto L_0363CE;
    default: goto L_03638E;
    }

L_03638E:
    push_long(m, r, 0x036392u);                                        /* 0x03638E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036392 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03638E;                        /* 0x036396 beq.b $3638e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x036398 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03639A swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x03639C move.w #$e0, d0 */
    push_long(m, r, 0x0363A6u);                                        /* 0x0363A0 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0363A6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x033806u);                /* 0x0363A6 beq.w $33806 */
    return leave(r, 0x0337C8u);                                        /* 0x0363AA bra.w $337c8 */
L_0363AE:
    push_long(m, r, 0x0363B2u);                                        /* 0x0363AE jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0363B2 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0363AE;                        /* 0x0363B6 beq.b $363ae */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x0363B8 lsl.w #$3, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x0363BA move.w d0, d1 */
L_0363BC:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0363BC clr.w $58(a2) */
    push_long(m, r, 0x0363C6u);                                        /* 0x0363C0 jsr $2a8a2.l */
    return (r->pc = 0x02A8A2u, Kk_02A8A2(m, r));
L_0363C6:
    if ((r->sr & 4u) != 0u) return leave(r, 0x036708u);                /* 0x0363C6 beq.w $36708 */
    push_long(m, r, 0x0363CEu);                                        /* 0x0363CA jsr $33896(pc) */
    return leave(r, 0x033896u);
L_0363CE:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x03380Cu);   /* 0x0363CE tst.w $138(a2); 0x0363D2 bne.w $3380c */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));   /* 0x0363D6 dbra d1, $363bc */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0363BC;                   /* 0x0363D6 dbra d1, $363bc */
    return leave(r, 0x0337C8u);                                        /* 0x0363DA bra.w $337c8 */
}
