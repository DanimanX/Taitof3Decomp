/* ROM 0x0312BC: fighter AI distance/flag dispatch: branch to 0x030FBC or yield via 0x000A86 through 0x02AA3C (D2<0x68), 0x02AB66 (0x68<=D2<=0xB0), or 0x02A8A2 (D2>0xB0 with D6 bit 26 set). */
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

int Kk_0312BC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02ABAAu: { if (s_02ABAA(m, r) < 0) return -1; if (r->pc == 0x000A86u) return 0; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    case 0x03130Eu: goto L_03130E;   /* other entry of this span */
    case 0x0312D6u: goto L_0312D6;
    case 0x0312E8u: goto L_0312E8;
    case 0x03130Au: goto L_03130A;
    case 0x031320u: goto L_031320;
    default: goto L_0312BC;
    }

L_0312BC:
    if ((uint16_t)r->d[2] > 0xB0u) goto L_0312F8;                      /* 0x0312BC cmpi.w #$b0, d2; 0x0312C0 bhi.w $312f8 */
    if ((uint16_t)r->d[2] >= 0x68u) {                                  /* 0x0312C4 cmpi.w #$68, d2; 0x0312C8 bcs.b $312cc */
        goto L_0312DA;                                                 /* 0x0312CA bra.b $312da */
    }
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x0312CC move.w #$6, d0 */
    push_long(m, r, 0x0312D6u);                                        /* 0x0312D0 jsr $2aa3c.l */
    r->pc = 0x02AA3Cu;
    if (Kk_02AA3C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0312D6:
    goto L_0312F8;                                                     /* 0x0312D6 bra.w $312f8 */
L_0312DA:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0312DA clr.w $58(a2) */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x0312DE move.w #$8, d0 */
    push_long(m, r, 0x0312E8u);                                        /* 0x0312E2 jsr $2ab66.l */
    r->pc = 0x02AB66u;
    if (Kk_02AB66(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0312E8:
    if ((uint16_t)r->d[2] <= 0xB0u) {                                  /* 0x0312E8 cmpi.w #$b0, d2; 0x0312EC bhi.w $312f8 */
        if ((r->d[6] & 0x4000000u) != 0u) goto L_0312DA;               /* 0x0312F0 btst.b #$1a, d6; 0x0312F4 bne.w $312da */
    }
L_0312F8:
    if ((r->d[6] & 0x4000000u) == 0u) return leave(r, 0x030FBCu);      /* 0x0312F8 btst.b #$1a, d6; 0x0312FC beq.w $30fbc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x031300 clr.w $58(a2) */
    push_long(m, r, 0x03130Au);                                        /* 0x031304 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03130A:
    goto L_0312F8;                                                     /* 0x03130A bra.w $312f8 */
L_03130E:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x03130E move.l a0, $134(a2) */
L_031312:
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x031312 movea.l $134(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u));                /* 0x031316 move.w $2(a0), d0 */
    push_long(m, r, 0x031320u);                                        /* 0x03131A jsr $2abaa.l */
    if (s_02ABAA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031320:
    if ((r->sr & 4u) != 0u) return leave(r, 0x031338u);                /* 0x031320 beq.b $31338 */
    if ((r->sr & 8u) != 0u) return leave(r, 0x031328u);                /* 0x031322 bmi.b $31328 */
    goto L_031312;                                                     /* 0x031324 bra.w $31312 */
}
