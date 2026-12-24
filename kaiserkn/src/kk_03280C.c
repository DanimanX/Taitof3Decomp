/* ROM 0x03280C: check projectile approach via Kk_03277E and exit to 0x030FBC if neither projectile flag is negative. */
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

int Kk_03280C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032840u: goto L_032840;
    case 0x03282Eu: goto L_03282E;
    case 0x03284Au: goto L_03284A;
    case 0x032854u: goto L_032854;
    case 0x03287Eu: goto L_03287E;
    default: goto L_03280C;
    }

L_03280C:
    push_long(m, r, 0x032812u);                                        /* 0x03280C jsr $3277e.l */
    if (Kk_03277E(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03285C;                        /* 0x032812 beq.w $3285c */
    if ((uint16_t)r->d[2] < 0x98u) return leave(r, 0x032894u);         /* 0x032816 cmpi.w #$98, d2; 0x03281A bcs.w $32894 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03281E move.w #$5, d0 */
    r->a[0] = 0x031EFEu;                                               /* 0x032822 lea.l $31efe.l, a0 */
    push_long(m, r, 0x03282Eu);                                        /* 0x032828 jsr $328d6.l */
    return leave(r, 0x0328D6u);
L_03282E:
    push_long(m, r, 0x032832u);                                        /* 0x03282E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((int8_t)r->d[0] >= 0) {                                        /* 0x032832 tst.b d0; 0x032834 bmi.w $3284a */
        if ((uint8_t)r->d[0] != 0u) {                                  /* 0x032838 beq.w $32840 */
            goto L_032854;                                             /* 0x03283C bra.w $32854 */
        }
L_032840:
        r->d[0] = set_word(r->d[0], 0x10u);                            /* 0x032840 move.w #$10, d0 */
        push_long(m, r, 0x03284Au);                                    /* 0x032844 jsr $2a96a.l */
        return leave(r, 0x02A96Au);
    }
L_03284A:
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x03284A move.w #$f, d0 */
    push_long(m, r, 0x032854u);                                        /* 0x03284E jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_032854:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032854 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x032858 bra.w $30fbc */
L_03285C:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x03285C tst.w ([$2c, a3], $1); 0x032864 bmi.b $32872 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x030FBCu); /* 0x032866 tst.w ([$30, a3], $1); 0x03286E bpl.w $30fbc */
    }
    push_long(m, r, 0x032878u);                                        /* 0x032872 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03287Eu);                                        /* 0x032878 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03287E:
    goto L_03285C;                                                     /* 0x03287E bra.b $3285c */
}
