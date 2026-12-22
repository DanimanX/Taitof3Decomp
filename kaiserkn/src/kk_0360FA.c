/* ROM 0x0360FA: AI handlers 0x0360FA-0x03615D (bcs 03610C), ending in 0x0337C8, 0x0338FE, 0x03616C */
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

int Kk_0360FA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03614Cu: goto L_03614C;
    case 0x03615Au: goto L_03615A;
    default: goto L_0360FA;
    }

L_0360FA:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0360FA clr.w $138(a2) */
    push_long(m, r, 0x036104u);                                        /* 0x0360FE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x036104 beq.w $338fe */
    if ((uint16_t)r->d[2] >= 0x68u) {                                  /* 0x036108 cmpi.w #$68, d2; 0x03610C bcs.w $36124 */
        if ((uint16_t)r->d[2] < 0x90u) goto L_036134;                  /* 0x036110 cmpi.w #$90, d2; 0x036114 bcs.w $36134 */
        if ((uint16_t)r->d[2] < 0x96u) goto L_036142;                  /* 0x036118 cmpi.w #$96, d2; 0x03611C bcs.w $36142 */
        return leave(r, 0x036188u);                                    /* 0x036120 bra.w $36188 */
    }
    push_long(m, r, 0x036128u);                                        /* 0x036124 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_036150;                         /* 0x036128 btst.b #$0, d0; 0x03612C beq.w $36150 */
    goto L_036142;                                                     /* 0x036130 bra.w $36142 */
L_036134:
    push_long(m, r, 0x03613Au);                                        /* 0x036134 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x03616Cu);              /* 0x03613A bmi.w $3616c */
    goto L_036142;                                                     /* 0x03613E bra.w $36142 */
L_036142:
    r->d[0] = set_word(r->d[0], 0xCu);                                 /* 0x036142 move.w #$c, d0 */
    push_long(m, r, 0x03614Cu);                                        /* 0x036146 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03614C:
    return leave(r, 0x0337C8u);                                        /* 0x03614C bra.w $337c8 */
L_036150:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x036150 move.w #$9, d0 */
    push_long(m, r, 0x03615Au);                                        /* 0x036154 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03615A:
    return leave(r, 0x0337C8u);                                        /* 0x03615A bra.w $337c8 */
}
