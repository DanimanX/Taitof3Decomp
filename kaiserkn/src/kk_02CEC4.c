/* ROM 0x02CEC4: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02CEC4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002CF32u: goto L_02CF32;   /* other entry of this span */
    case 0x0002CEF0u: goto L_02CEF0;
    case 0x0002CF00u: goto L_02CF00;
    case 0x0002CF20u: goto L_02CF20;
    case 0x0002CF2Eu: goto L_02CF2E;
    case 0x0002CF5Eu: goto L_02CF5E;
    default: goto L_02CEC4;
    }

L_02CEC4:
    push_long(m, r, 0x0002CECAu);                                        /* 0x02CEC4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02CECA beq.w $2d48a */
    push_long(m, r, 0x0002CED4u);                                        /* 0x02CECE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_02CED4:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x0002C068u);    /* 0x02CED4 cmpi.w #$2, $5c(a3); 0x02CEDA bne.w $2c068 */
    if ((uint16_t)r->d[2] <= 0x44u) goto L_02CEF2;                     /* 0x02CEDE cmpi.w #$44, d2; 0x02CEE2 bls.b $2cef2 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x02CEE4 move.w #$1, $58(a2) */
    push_long(m, r, 0x0002CEF0u);                                        /* 0x02CEEA jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CEF0:
    goto L_02CED4;                                                     /* 0x02CEF0 bra.b $2ced4 */
L_02CEF2:
    if ((int32_t)r->d[6] >= 0) goto L_02CF02;                          /* 0x02CEF2 tst.l d6; 0x02CEF4 bpl.b $2cf02 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CEF6 clr.w $58(a2) */
    push_long(m, r, 0x0002CF00u);                                        /* 0x02CEFA jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CF00:
    goto L_02CEF2;                                                     /* 0x02CF00 bra.b $2cef2 */
L_02CF02:
    r->d[0] = 0u;                                                      /* 0x02CF02 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02CF04 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02CF08 btst.b #$0, $c(a2); 0x02CF0E beq.b $2cf14 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02CF10 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02CF14 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x02CF16 move.w #$9, d0 */
    push_long(m, r, 0x0002CF20u);                                        /* 0x02CF1A jsr $2a902.l */
    return leave(r, 0x0002A902u);
L_02CF20:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0002C068u);                /* 0x02CF20 beq.w $2c068 */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x02CF24 move.w #$6, d0 */
    push_long(m, r, 0x0002CF2Eu);                                        /* 0x02CF28 jsr $2aa3c.l */
    return leave(r, 0x0002AA3Cu);
L_02CF2E:
    return leave(r, 0x0002C068u);                                        /* 0x02CF2E bra.w $2c068 */
L_02CF32:
    push_long(m, r, 0x0002CF38u);                                        /* 0x02CF32 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02CF38 beq.w $2d48a */
    push_long(m, r, 0x0002CF40u);                                        /* 0x02CF3C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02CF40 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002CF60u);           /* 0x02CF44 beq.b $2cf60 */
L_02CF46:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0002C068u);     /* 0x02CF46 btst.b #$1d, d6; 0x02CF4A beq.w $2c068 */
    push_long(m, r, 0x0002CF54u);                                        /* 0x02CF4E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CF54 clr.w $58(a2) */
    push_long(m, r, 0x0002CF5Eu);                                        /* 0x02CF58 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CF5E:
    goto L_02CF46;                                                     /* 0x02CF5E bra.b $2cf46 */
}
