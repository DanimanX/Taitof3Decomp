/* ROM 0x0327EA: AI handlers 0x0327EA-0x03280B (targets of the weight table 0x032504), ending in 0x030FBC, 0x03285C, 0x032880 */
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

int Kk_0327EA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032808u: goto L_032808;
    case 0x03282Eu: goto L_03282E;
    default: goto L_0327EA;
    }

L_0327EA:
    push_long(m, r, 0x0327F0u);                                        /* 0x0327EA jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x10u));          /* 0x0327F0 subi.w #$10, d0 */
    if ((uint16_t)r->d[2] < (uint16_t)r->d[0]) return leave(r, 0x03285Cu); /* 0x0327F4 cmp.w d0, d2; 0x0327F6 bcs.w $3285c */
    if ((uint16_t)r->d[2] < 0x98u) return leave(r, 0x032880u);         /* 0x0327FA cmpi.w #$98, d2; 0x0327FE bcs.w $32880 */
    push_long(m, r, 0x032808u);                                        /* 0x032802 jsr $3268c.l */
    return leave(r, 0x03268Cu);
L_032808:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x032808 beq.w $30fbc */
    push_long(m, r, 0x032812u);                                        /* 0x03280C jsr $3277e.l */
    if (Kk_03277E(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03285Cu);           /* 0x032812 beq.w $3285c */
    if ((uint16_t)r->d[2] < 0x98u) return leave(r, 0x032894u);         /* 0x032816 cmpi.w #$98, d2; 0x03281A bcs.w $32894 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03281E move.w #$5, d0 */
    r->a[0] = 0x031EFEu;                                               /* 0x032822 lea.l $31efe.l, a0 */
    push_long(m, r, 0x03282Eu);                                        /* 0x032828 jsr $328d6.l */
    return leave(r, 0x0328D6u);
L_03282E:
    push_long(m, r, 0x032832u);                                        /* 0x03282E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((int8_t)r->d[0] < 0) return leave(r, 0x03284Au);               /* 0x032832 tst.b d0; 0x032834 bmi.w $3284a */
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x032840u);            /* 0x032838 beq.w $32840 */
    return leave(r, 0x032854u);                                        /* 0x03283C bra.w $32854 */
}
