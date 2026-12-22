/* ROM 0x0344F0: roll Kk_02AE04 to select table 0x034576 (negative) or 0x03457A (non-negative), load A0=0x03463A, and enter 0x0347BA which stores pointers/clears A2+0x58 and yields 1 frame via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

/* ROM 0x0347BA: save A0 to A2+0x134 and A1 to A2+0x12E, clear A2+0x58, and call 0x02A8A2 to yield 1 frame via jsr $A86. */
static int sKk_0347BA_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 + 0x134u, r->a[0]);                                 /* 0x0347BA move.l a0,$134(a2) */
    wr32(m, a2 + 0x12Eu, r->a[1]);                                 /* 0x0347BE move.l a1,$12e(a2) */
    wr16(m, a2 + 0x058u, 0u);                                      /* 0x0347C2 clr.w $58(a2) */
    push_long(m, r, 0x000347CCu);                                  /* 0x0347C6 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

static int entry_0344F0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000344F0u:
        goto L_0344F0;
    default:
        /* 0x034516..0x034572 (no capture reaches it yet, not counted) */
        return -1;
    }

L_0344F0:
    push_long(m, r, 0x000344F6u);                                  /* 0x0344F0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x0344F6 bmi.w $34504 */
        r->a[1] = 0x00034576u;                                     /* 0x034504 lea.l $34576.l,a1 */
    } else {
        r->a[1] = 0x0003457Au;                                     /* 0x0344FA lea.l $3457a.l,a1 ; 0x034500 bra.w $3450a */
    }
    r->a[0] = 0x0003463Au;                                         /* 0x03450A lea.l $3463a.l,a0 */
    push_long(m, r, 0x00034516u);                                  /* 0x034510 jsr $347ba.l */
    return sKk_0347BA_yield(m, r);
}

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

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
}

int Kk_0344F0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034516u: goto L_034516;   /* other entry of this span */
    case 0x03453Cu: goto L_03453C;
    case 0x03454Cu: goto L_03454C;
    case 0x034572u: goto L_034572;
    default: return entry_0344F0(m, r);
    }

L_034516:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034516 beq.w $337c8 */
    if ((uint16_t)r->d[2] < 0x60u) goto L_034540;                      /* 0x03451A cmpi.w #$60, d2; 0x03451E bcs.b $34540 */
    if ((uint16_t)r->d[2] > 0x80u) return leave(r, 0x0337C8u);         /* 0x034520 cmpi.w #$80, d2; 0x034524 bhi.w $337c8 */
    push_long(m, r, 0x03452Eu);                                        /* 0x034528 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x03452E beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x034532 move.w #$37, d0 */
    push_long(m, r, 0x03453Cu);                                        /* 0x034536 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03453C:
    return leave(r, 0x0337C8u);                                        /* 0x03453C bra.w $337c8 */
L_034540:
    r->d[0] = 0xC0003Cu;                                               /* 0x034540 move.l #$c0003c, d0 */
    push_long(m, r, 0x03454Cu);                                        /* 0x034546 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03454C:
    if ((r->sr & 8u) == 0u) {                                          /* 0x03454C bmi.w $34554 */
        if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);            /* 0x034550 beq.w $337c8 */
    }
    r->d[0] = 0xFBFB0000u;                                             /* 0x034554 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x03455A btst.b #$0, $d(a2); 0x034560 beq.b $34568 */
        r->d[0] = 0xF7F70000u;                                         /* 0x034562 move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x034568 move.w #$8, d0 */
    push_long(m, r, 0x034572u);                                        /* 0x03456C jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034572:
    return leave(r, 0x0337C8u);                                        /* 0x034572 bra.w $337c8 */
}
