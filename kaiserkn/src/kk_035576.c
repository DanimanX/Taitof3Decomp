/* ROM 0x035576: AI handlers 0x035576-0x0355F7 (reached by call 0x03557A), ending in 0x0337C8, 0x0338FE */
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

int Kk_035576(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035598u: goto L_035598;
    case 0x0355CAu: goto L_0355CA;
    case 0x0355E6u: goto L_0355E6;
    case 0x0355F4u: goto L_0355F4;
    default: goto L_035576;
    }

L_035576:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x035576 clr.w $138(a2) */
    push_long(m, r, 0x035580u);                                        /* 0x03557A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x035580 beq.w $338fe */
    if ((uint16_t)r->d[2] < 0x40u) goto L_0355A4;                      /* 0x035584 cmpi.w #$40, d2; 0x035588 bcs.w $355a4 */
L_03558C:
    r->d[0] = 0xC00040u;                                               /* 0x03558C move.l #$c00040, d0 */
    push_long(m, r, 0x035598u);                                        /* 0x035592 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035598:
    if ((r->sr & 8u) == 0u) {                                          /* 0x035598 bmi.w $355a4 */
        if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);            /* 0x03559C beq.w $337c8 */
        goto L_03558C;                                                 /* 0x0355A0 bra.w $3558c */
    }
L_0355A4:
    if ((r->d[6] & 0x40000000u) != 0u) goto L_0355D2;                  /* 0x0355A4 btst.b #$1e, d6; 0x0355A8 bne.w $355d2 */
    r->d[0] = 0xFBFB0000u;                                             /* 0x0355AC move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x0355B2 btst.b #$0, $d(a2); 0x0355B8 beq.b $355c0 */
        r->d[0] = 0xF7F70000u;                                         /* 0x0355BA move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x0355C0 move.w #$17, d0 */
    push_long(m, r, 0x0355CAu);                                        /* 0x0355C4 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0355CA:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0355CA clr.w $138(a2) */
    return leave(r, 0x0337C8u);                                        /* 0x0355CE bra.w $337c8 */
L_0355D2:
    push_long(m, r, 0x0355D6u);                                        /* 0x0355D2 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_0355EA;                         /* 0x0355D6 btst.b #$0, d0; 0x0355DA beq.b $355ea */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x0355DC move.w #$17, d0 */
    push_long(m, r, 0x0355E6u);                                        /* 0x0355E0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0355E6:
    return leave(r, 0x0337C8u);                                        /* 0x0355E6 bra.w $337c8 */
L_0355EA:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x0355EA move.w #$1d, d0 */
    push_long(m, r, 0x0355F4u);                                        /* 0x0355EE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0355F4:
    return leave(r, 0x0337C8u);                                        /* 0x0355F4 bra.w $337c8 */
}
