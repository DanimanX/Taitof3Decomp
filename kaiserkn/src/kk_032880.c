/* ROM 0x032880: check projectile approach via Kk_03277E and exit to 0x030FBC if neither projectile flag is negative. */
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

int Kk_032880(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032894u: goto L_032894;   /* entry: handler in the weight table 0x0322E8 */
    case 0x032890u: goto L_032890;
    case 0x0328AEu: goto L_0328AE;
    case 0x0328C4u: goto L_0328C4;
    case 0x0328CEu: goto L_0328CE;
    default: goto L_032880;
    }

L_032880:
    push_long(m, r, 0x032886u);                                        /* 0x032880 jsr $3277e.l */
    if (Kk_03277E(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03285Cu);           /* 0x032886 beq.w $3285c */
    push_long(m, r, 0x032890u);                                        /* 0x03288A jsr $3268c.l */
    return leave(r, 0x03268Cu);
L_032890:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x032890 beq.w $30fbc */
L_032894:
    push_long(m, r, 0x03289Au);                                        /* 0x032894 jsr $3277e.l */
    if (Kk_03277E(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03285Cu);           /* 0x03289A beq.w $3285c */
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x03289E move.w #$4, d0 */
    r->a[0] = 0x031EFEu;                                               /* 0x0328A2 lea.l $31efe.l, a0 */
    push_long(m, r, 0x0328AEu);                                        /* 0x0328A8 jsr $328d6.l */
    return leave(r, 0x0328D6u);
L_0328AE:
    push_long(m, r, 0x0328B2u);                                        /* 0x0328AE jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((int8_t)r->d[0] >= 0) {                                        /* 0x0328B2 tst.b d0; 0x0328B4 bmi.b $328c4 */
        if ((uint8_t)r->d[0] != 0u) {                                  /* 0x0328B6 beq.b $328ba */
            goto L_0328CE;                                             /* 0x0328B8 bra.b $328ce */
        }
        r->d[0] = set_word(r->d[0], 0x1Du);                            /* 0x0328BA move.w #$1d, d0 */
        push_long(m, r, 0x0328C4u);                                    /* 0x0328BE jsr $2a96a.l */
        return leave(r, 0x02A96Au);
    }
L_0328C4:
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x0328C4 move.w #$f, d0 */
    push_long(m, r, 0x0328CEu);                                        /* 0x0328C8 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0328CE:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0328CE clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x0328D2 bra.w $30fbc */
}
