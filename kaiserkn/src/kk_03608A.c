/* ROM 0x03608A: wait until the opponent is down (A3+0x5A = 0xF), walk up to distance 0x70 and throw the scripted move 0x0360F4; ends in 0x0337C8 */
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

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02ABAA: walk until |D2.w| == D0.w; r->pc = 0x000A86 when it yields. */
static int s_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02ABAA tst.w d2; 0x02ABAE neg.w d2 */
    return s_02ABB0(m, r);
}

int Kk_03608A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03609Eu: goto L_03609E;
    case 0x0360C2u: goto L_0360C2;
    case 0x0360DCu: goto L_0360DC;
    case 0x0360E6u: goto L_0360E6;
    case 0x0360F0u: goto L_0360F0;
    default: goto L_03608A;
    }

L_03608A:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x03608A clr.w $138(a2) */
    if ((int16_t)rd16(m, r->a[3] + 0x5Au) >= 0xF) goto L_0360AA;       /* 0x03608E cmpi.w #$f, $5a(a3); 0x036094 bge.w $360aa */
    push_long(m, r, 0x03609Eu);                                        /* 0x036098 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03609E:
    if ((r->d[6] & 0x1000u) == 0u) return leave(r, 0x0337C8u);         /* 0x03609E btst.b #$c, d6; 0x0360A2 beq.w $337c8 */
    goto L_03608A;                                                     /* 0x0360A6 bra.w $3608a */
L_0360AA:
    push_long(m, r, 0x0360B0u);                                        /* 0x0360AA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x0360B0 bmi.b $360b6 */
        return leave(r, 0x033AE4u);                                    /* 0x0360B2 bra.w $33ae4 */
    }
    r->d[0] = 0xC00070u;                                               /* 0x0360B6 move.l #$c00070, d0 */
    push_long(m, r, 0x0360C2u);                                        /* 0x0360BC jsr $2abaa.l */
    if (s_02ABAA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0360C2:
    if ((r->d[6] & 0x1000u) == 0u) return leave(r, 0x0337C8u);         /* 0x0360C2 btst.b #$c, d6; 0x0360C6 beq.w $337c8 */
    r->a[1] = 0x03457Au;                                               /* 0x0360CA lea.l $3457a.l, a1 */
    r->a[0] = 0x0360F4u;                                               /* 0x0360D0 lea.l $360f4.l, a0 */
    push_long(m, r, 0x0360DCu);                                        /* 0x0360D6 jsr $33c26.l */
    return leave(r, 0x033C26u);
L_0360DC:
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x0360DC move.w #$8, d0 */
    push_long(m, r, 0x0360E6u);                                        /* 0x0360E0 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0360E6:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x0360E6 move.w #$3c, d0 */
    push_long(m, r, 0x0360F0u);                                        /* 0x0360EA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0360F0:
    return leave(r, 0x0337C8u);                                        /* 0x0360F0 bra.w $337c8 */
}
