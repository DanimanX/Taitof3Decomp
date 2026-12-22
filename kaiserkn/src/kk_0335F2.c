/* ROM 0x0335F2: CPU fighter AI distance branch; for D2.w <= 0x90 pick move 0x1F via Kk_02A96A (yielding at 0x000A86), else exit to 0x030FBC (reset SP from A2+0x122, test D7/D6, run Kk_03107A, dispatch via 0x03100A -> 0x0330DE/0x031B64 -> Kk_033574/0x033376). */
#include "kk_auto.h"

/* ROM 0x001FF4: two PRNG steps via Kk_001FFA, D0 = first:second. */
static int helper_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* fall through to 0x001FFA */
}

static int entry_0335F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d4w;
    uint32_t a0;

    switch (r->pc) {
    case 0x000335F2u:
        goto L_0335F2;
    default:
        return -1;
    }

L_0335F2:
    d2w = (uint16_t)r->d[2];
    if (d2w <= 0x0090u) {                                          /* 0x0335F2..0x0335F6 cmpi.w #$90, d2 ; bhi.w $30fbc */
        d0w = 0x001Fu;                                             /* 0x0335FA move.w #$1f, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x00033604u);                              /* 0x0335FE jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }

    /* 0x030FBC movea.l $122(a2), a7 ; 0x030FC0 bra.w $30fce */
    r->a[7] = rd32(m, a2 + 0x122u);
L_030FCE:
    if ((r->d[7] & 0xA4000000u) != 0u) {                           /* 0x030FCE..0x030FDE btst #$1a/#$1f/#$1d, d7 ; bne $30fc4 */
        /* 0x030FC4 (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x030FC4 clr.w $58(a2) */
        push_long(m, r, 0x00030FCEu);                              /* 0x030FC8 jsr $2a8a2.l */
        push_word(m, r, 1u);                                       /* 0x02A8A2 move.w #$1, -(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }
    if ((r->d[6] & (1u << 12)) != 0u) {                            /* 0x030FE0..0x030FE4 btst #$c, d6 ; bne.w $3305e */
        /* 0x03305E (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((r->d[6] & (1u << 26)) != 0u) {                            /* 0x030FE8..0x030FF2 btst #$1a, d6 ; beq $30ff6 ; tst.w $1a(a3) ; bne $312bc */
        if (rd16(m, r->a[3] + 0x1Au) != 0u) {
            /* 0x0312BC (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    push_long(m, r, 0x00030FFCu);                                  /* 0x030FF6 jsr $3107a.l */
    if (Kk_03107A(m, r) < 0) return -1;

    d0w = rd16(m, a2 + 0x138u);                                    /* 0x030FFC move.w $138(a2), d0 */
    d0w = (uint16_t)(d0w << 2);                                    /* 0x031000..0x031002 add.w d0, d0 ; add.w d0, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, 0x0003100Au + (uint32_t)(int32_t)(int16_t)d0w);   /* 0x031004 movea.l $3100a(pc, d0.w), a0 */
    r->a[0] = a0;

    if (a0 == 0x00032E1Au) {                                       /* 0x031008 jmp (a0) -> 0x032E1A */
        push_long(m, r, 0x00032E1Eu);                              /* 0x032E1A jsr $1ff4.w */
        if (helper_001FF4(m, r) < 0) return -1;
        if ((r->d[0] & 1u) != 0u) {                                /* 0x032E1E..0x032E22 btst #0, d0 ; beq.w $32e2a */
            /* 0x032E72 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((r->d[7] & 0x00030000u) == 0u && d2w <= 0x0080u) {     /* 0x032E2A..0x032E3E */
            /* 0x032E42 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((r->d[6] & (1u << 29)) == 0u) {                        /* 0x032E4C..0x032E50 btst #$1d, d6 ; beq.w $30fbc */
            r->a[7] = rd32(m, a2 + 0x122u);
            goto L_030FCE;
        }
        r->a[1] = rd32(m, a2 + 0x2Cu);                             /* 0x032E54 movea.l $2c(a2), a1 */
        if ((int8_t)rd8(m, r->a[1] + 1u) < 0) {                    /* 0x032E58..0x032E5C tst.b $1(a1) ; bmi.w $32e72 */
            /* 0x032E72 (no capture reaches it yet, not counted) */
            return -1;
        }
        push_long(m, r, 0x00032E64u);                              /* 0x032E60 jsr $1ff4.w */
        if (helper_001FF4(m, r) < 0) return -1;
        d0w = (uint16_t)((r->d[0] & 0x0005u) << 1);                /* 0x032E64..0x032E68 andi.w #5, d0 ; add.w d0, d0 */
        d0w = rd16(m, 0x00032EAAu + d0w);                          /* 0x032E6A move.w $32eaa(pc, d0.w), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        /* 0x032E6E bra.w $3375c */
        r->a[1] = rd32(m, a2 + 0x2Cu);                             /* 0x03375C movea.l $2c(a2), a1 */
        if ((int8_t)rd8(m, r->a[1] + 1u) < 0) {                    /* 0x033760..0x033764 tst.b $1(a1) ; bmi.w $30fbc */
            r->a[7] = rd32(m, a2 + 0x122u);
            goto L_030FCE;
        }
        push_long(m, r, 0x0003376Eu);                              /* 0x033768 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }

    if (a0 != 0x000330DEu) {                                       /* 0x031008 jmp (a0) */
        /* other targets (no capture reaches it yet, not counted) */
        return -1;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x0330DE move.b #$ff, $67(a2) */
    push_long(m, r, 0x000330EAu);                                  /* 0x0330E4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x0330EA beq.b $330f2 */
        push_long(m, r, 0x000330F2u);                              /* 0x0330EC jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }

    /* 0x0330F2 lea.l $330fa(pc), a0 ; 0x0330F6 bra.w $31b64 */
    a0 = 0x000330FAu;
    r->a[0] = a0;
    wr32(m, a2 + 0x134u, a0);                                      /* 0x031B64 move.l a0, $134(a2) */
    push_long(m, r, 0x00031B6Cu);                                  /* 0x031B68 jsr $1ff4.w */
    if (helper_001FF4(m, r) < 0) return -1;
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x031B6C andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a2 + 0x134u);                                     /* 0x031B70 movea.l $134(a2), a0 */

    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x031B74 move.w $13be(a5), d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x031B78 asr.w #$3, d1 */
    d1w &= 0x0003u;                                                /* 0x031B7A andi.w #$3, d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x031B7E move.w $13bc(a5), d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x031B82 add.w d4, d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x031B84 add.w d4, d4 */
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x031B86 add.w d4, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x031B88 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w);/* 0x031B8A sub.w (a0, d1.w), d0 */
        uint16_t next = (uint16_t)(d0w - w);
        uint32_t borrow = (d0w < w) ? 1u : 0u;
        d0w = next;
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x031B8E bcs.b $31b96 */
            break;
        }
        a0 += 0x24u;                                               /* 0x031B90 lea.l $24(a0), a0 */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x031B96 movea.l $20(a0), a0 */
    r->a[0] = a0;

    if (a0 == 0x00033574u) {                                       /* 0x031B9A jmp (a0) */
        r->pc = 0x00033574u;
        return Kk_033574(m, r);
    }
    if (a0 == 0x00033376u) {
        push_long(m, r, 0x0003337Cu);                              /* 0x033376 jsr $2ae04.l */
        if (Kk_02AE04(m, r) < 0) return -1;
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x03337C beq.b $333a8 */
            if (d2w > 0x0090u) {                                   /* 0x0333A8..0x0333AC cmpi.w #$90, d2 ; bhi.w $30fbc */
                return -1;
            }
            push_long(m, r, 0x000333B6u);                          /* 0x0333B0 jsr $2a770.l */
            if (Kk_02A770(m, r) < 0) return -1;
        } else {
            push_long(m, r, 0x00033384u);                          /* 0x03337E jsr $334d6.l */
            if (Kk_0334D6(m, r) < 0) return -1;
            if ((uint16_t)r->d[0] == 0u) {                         /* 0x033384 beq.w $30ff6 */
                return -1;
            }
            r->d[0] = set_word(r->d[0], 0x002Eu);                  /* 0x033388 move.w #$2e, d0 */
            push_long(m, r, 0x00033392u);                          /* 0x03338C jsr $2a96a.l */
            r->pc = 0x0002A96Au;
            return Kk_02A96A(m, r);
        }
        r->d[0] = set_word(r->d[0], 0x0034u);                      /* 0x0333B6 move.w #$34, d0 */
        push_long(m, r, 0x000333C0u);                              /* 0x0333BA jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }

    if (a0 == 0x00033486u) {
        if (Kk_033486(m, r) < 0) return -1;
        r->a[7] = rd32(m, a2 + 0x122u);                            /* 0x030FBC movea.l $122(a2), a7 */
        goto L_030FCE;
    }

    /* other table targets (no capture reaches it yet, not counted) */
    return -1;
}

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

int Kk_0335F2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033604u: goto L_033604;   /* other entry of this span */
    case 0x033626u: goto L_033626;
    case 0x03364Cu: goto L_03364C;
    case 0x03365Au: goto L_03365A;
    default: return entry_0335F2(m, r);
    }

L_033604:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x033604 beq.w $30fbc */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x033608 cmpi.w #$60, d2; 0x03360C bhi.w $30fbc */
    push_long(m, r, 0x033614u);                                        /* 0x033610 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x033614 btst.b #$0, d0; 0x033618 beq.w $30fbc */
    r->d[0] = set_word(r->d[0], 0x1Cu);                                /* 0x03361C move.w #$1c, d0 */
    push_long(m, r, 0x033626u);                                        /* 0x033620 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033626:
    push_long(m, r, 0x03362Au);                                        /* 0x033626 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x03362A btst.b #$0, d0; 0x03362E beq.w $30fbc */
    if ((uint16_t)r->d[2] > 0x74u) return leave(r, 0x030FBCu);         /* 0x033632 cmpi.w #$74, d2; 0x033636 bhi.w $30fbc */
    if ((uint16_t)r->d[2] < 0x50u) goto L_033650;                      /* 0x03363A cmpi.w #$50, d2; 0x03363E bcs.w $33650 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x033642 move.w #$1d, d0 */
    push_long(m, r, 0x03364Cu);                                        /* 0x033646 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03364C:
    return leave(r, 0x030FBCu);                                        /* 0x03364C bra.w $30fbc */
L_033650:
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x033650 move.w #$39, d0 */
    push_long(m, r, 0x03365Au);                                        /* 0x033654 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03365A:
    return leave(r, 0x030FBCu);                                        /* 0x03365A bra.w $30fbc */
}
