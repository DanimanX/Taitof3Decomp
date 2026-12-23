/* ROM 0x0326F2: AI handlers 0x0326F2-0x03277D (targets of the weight table 0x032504), ending in 0x030FBC, 0x03285C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0326F2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03272Cu: goto L_03272C;   /* entry: handler in the weight table 0x0322E8 */
    case 0x03271Eu: goto L_03271E;
    case 0x032728u: goto L_032728;
    case 0x032752u: goto L_032752;
    case 0x03275Cu: goto L_03275C;
    case 0x032776u: goto L_032776;
    default: goto L_0326F2;
    }

L_0326F2:
    push_long(m, r, 0x0326F8u);                                        /* 0x0326F2 jsr $32042.l */
    if (Kk_032042(m, r) < 0) return -1;
    if (((int8_t)rd8(m, r->a[0] + 1u) < 0 ? (uint16_t)r->d[0] : rd8(m, r->a[0] + 1u)) != 0u) { /* 0x0326F8 beq.w $3270a */
        push_long(m, r, 0x032702u);                                    /* 0x0326FC jsr $2acb4.l */
        if (Kk_02ACB4(m, r) < 0) return -1;
        if ((uint16_t)r->d[0] < 0xF0u) goto L_032722;                  /* 0x032702 cmpi.w #$f0, d0; 0x032706 bcs.w $32722 */
    }
    r->a[0] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x03270A movea.l $2c(a2), a0 */
    if ((int8_t)rd8(m, r->a[0] + 1u) < 0) goto L_032722;               /* 0x03270E tst.b $1(a0); 0x032712 bmi.b $32722 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x032714 move.w #$2e, d0 */
    push_long(m, r, 0x03271Eu);                                        /* 0x032718 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03271E:
    goto L_03272C;                                                     /* 0x03271E bra.w $3272c */
L_032722:
    push_long(m, r, 0x032728u);                                        /* 0x032722 jsr $3268c.l */
    return leave(r, 0x03268Cu);
L_032728:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x032728 beq.w $30fbc */
L_03272C:
    push_long(m, r, 0x032732u);                                        /* 0x03272C jsr $3277e.l */
    if (Kk_03277E(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03285Cu);           /* 0x032732 beq.w $3285c */
    push_long(m, r, 0x03273Au);                                        /* 0x032736 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) != 0u) {                                      /* 0x03273A btst.b #$0, d0; 0x03273E beq.b $32742 */
        goto L_032748;                                                 /* 0x032740 bra.b $32748 */
    }
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x032742 move.w #$5, d0 */
    goto L_03274C;                                                     /* 0x032746 bra.b $3274c */
L_032748:
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x032748 move.w #$4, d0 */
L_03274C:
    push_long(m, r, 0x032752u);                                        /* 0x03274C jsr $2aa22.l */
    return s_02AA22(m, r);
L_032752:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x032752 beq.w $30fbc */
L_032756:
    push_long(m, r, 0x03275Cu);                                        /* 0x032756 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03275C:
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x50) {                       /* 0x03275C cmpi.w #$50, $8(a2); 0x032762 bge.b $3276c */
        if ((int32_t)r->d[7] >= 0) return leave(r, 0x030FBCu);         /* 0x032764 tst.l d7; 0x032766 bpl.w $30fbc */
        goto L_032756;                                                 /* 0x03276A bra.b $32756 */
    }
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x03276C move.w #$2c, d0 */
    push_long(m, r, 0x032776u);                                        /* 0x032770 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_032776:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032776 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x03277A bra.w $30fbc */
}
