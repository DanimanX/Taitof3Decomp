/* ROM 0x031276: fighter AI task step: reload the task stack, wait a frame while D6 bit 26 is set, else pick the next branch. */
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

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_031276(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031328u: goto L_031328;
    case 0x0312BCu: goto L_0312BC;   /* other entry of this span */
    case 0x03130Eu: goto L_03130E;   /* other entry of this span */
    case 0x0312B8u: return leave(r, 0x032C3Au);                        /* 0x0312B8 bra.w $32c3a ; dead code, no reference in the ROM: the game never gets here */
    case 0x03128Cu: goto L_03128C;
    case 0x0312D6u: goto L_0312D6;
    case 0x0312E8u: goto L_0312E8;
    case 0x03130Au: goto L_03130A;
    case 0x031320u: goto L_031320;
    case 0x031338u: goto L_031338;
    default: goto L_031276;
    }

L_031276:
    r->a[7] = rd32(m, r->a[2] + 0x122u);                               /* 0x031276 movea.l $122(a2), a7 */
    if ((r->d[6] & 0x4000000u) == 0u) goto L_03128E;                   /* 0x03127A btst.b #$1a, d6; 0x03127E beq.w $3128e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x031282 clr.w $58(a2) */
    push_long(m, r, 0x03128Cu);                                        /* 0x031286 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03128C:
    goto L_031276;                                                     /* 0x03128C bra.b $31276 */
L_03128E:
    wr16(m, r->a[2] + 0x13Bu, 0u);                                     /* 0x03128E clr.w $13b(a2) */
    push_long(m, r, 0x031298u);                                        /* 0x031292 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030FBCu);           /* 0x031298 beq.w $30fbc */
    if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x030FBCu);         /* 0x03129C cmpi.w #$70, d2; 0x0312A0 bhi.w $30fbc */
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x032C3Au);     /* 0x0312A4 btst.b #$1f, d6; 0x0312A8 beq.w $32c3a */
    if ((uint16_t)r->d[2] > 0x58u) return leave(r, 0x032C3Au);         /* 0x0312AC cmpi.w #$58, d2; 0x0312B0 bhi.w $32c3a */
    return leave(r, 0x0336B6u);                                        /* 0x0312B4 bra.w $336b6 */
L_0312BC:
    if ((uint16_t)r->d[2] > 0xB0u) goto L_0312F8;                      /* 0x0312BC cmpi.w #$b0, d2; 0x0312C0 bhi.w $312f8 */
    if ((uint16_t)r->d[2] >= 0x68u) {                                  /* 0x0312C4 cmpi.w #$68, d2; 0x0312C8 bcs.b $312cc */
        goto L_0312DA;                                                 /* 0x0312CA bra.b $312da */
    }
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x0312CC move.w #$6, d0 */
    push_long(m, r, 0x0312D6u);                                        /* 0x0312D0 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_0312D6:
    goto L_0312F8;                                                     /* 0x0312D6 bra.w $312f8 */
L_0312DA:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0312DA clr.w $58(a2) */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x0312DE move.w #$8, d0 */
    push_long(m, r, 0x0312E8u);                                        /* 0x0312E2 jsr $2ab66.l */
    return leave(r, 0x02AB66u);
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
    return leave(r, 0x02ABAAu);
L_031320:
    if ((r->sr & 4u) == 0u) {                                          /* 0x031320 beq.b $31338 */
        if ((r->sr & 8u) == 0u) {                                      /* 0x031322 bmi.b $31328 */
            goto L_031312;                                             /* 0x031324 bra.w $31312 */
        }
L_031328:
        r->a[0] = rd32(m, r->a[2] + 0x134u);                           /* 0x031328 movea.l $134(a2), a0 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                 /* 0x03132C move.w (a0), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFFFu));    /* 0x03132E andi.w #$ffff, d0 */
        push_long(m, r, 0x031338u);                                    /* 0x031332 jsr $2a96a.l */
        r->pc = 0x02A96Au;
        if (Kk_02A96A(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
    }
L_031338:
    return rts(m, r);                                                  /* 0x031338 rts */
}
