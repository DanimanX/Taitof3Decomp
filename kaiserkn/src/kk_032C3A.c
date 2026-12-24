/* ROM 0x032C3A: random choice between two approach + special move plans (distance 0x42 or 0x40); ends in 0x030FBC */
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

int Kk_032C3A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032C46u: goto L_032C46;
    case 0x032C5Au: goto L_032C5A;
    case 0x032C80u: goto L_032C80;
    case 0x032C98u: goto L_032C98;
    case 0x032CBEu: goto L_032CBE;
    default: goto L_032C3A;
    }

L_032C3A:
    push_long(m, r, 0x032C3Eu);                                        /* 0x032C3A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_032C84;                         /* 0x032C3E btst.b #$0, d0; 0x032C42 beq.w $32c84 */
L_032C46:
    if ((uint16_t)r->d[2] > 0x64u) return leave(r, 0x030FBCu);         /* 0x032C46 cmpi.w #$64, d2; 0x032C4A bhi.w $30fbc */
L_032C4E:
    r->d[0] = 0xC00042u;                                               /* 0x032C4E move.l #$c00042, d0 */
    push_long(m, r, 0x032C5Au);                                        /* 0x032C54 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032C5A:
    if ((r->sr & 8u) == 0u) {                                          /* 0x032C5A bmi.w $32c62 */
        goto L_032C4E;                                                 /* 0x032C5E bra.w $32c4e */
    }
    r->d[0] = 0xFBFB0000u;                                             /* 0x032C62 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x032C68 btst.b #$0, $d(a2); 0x032C6E beq.b $32c76 */
        r->d[0] = 0xF7F70000u;                                         /* 0x032C70 move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x032C76 move.w #$8, d0 */
    push_long(m, r, 0x032C80u);                                        /* 0x032C7A jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032C80:
    return leave(r, 0x030FBCu);                                        /* 0x032C80 bra.w $30fbc */
L_032C84:
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x032C84 cmpi.w #$60, d2; 0x032C88 bhi.w $30fbc */
L_032C8C:
    r->d[0] = 0xC00040u;                                               /* 0x032C8C move.l #$c00040, d0 */
    push_long(m, r, 0x032C98u);                                        /* 0x032C92 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032C98:
    if ((r->sr & 8u) == 0u) {                                          /* 0x032C98 bmi.w $32ca0 */
        goto L_032C8C;                                                 /* 0x032C9C bra.w $32c8c */
    }
    r->d[0] = 0xFBFB0000u;                                             /* 0x032CA0 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x032CA6 btst.b #$0, $d(a2); 0x032CAC beq.b $32cb4 */
        r->d[0] = 0xF7F70000u;                                         /* 0x032CAE move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x032CB4 move.w #$17, d0 */
    push_long(m, r, 0x032CBEu);                                        /* 0x032CB8 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032CBE:
    return leave(r, 0x030FBCu);                                        /* 0x032CBE bra.w $30fbc */
}
