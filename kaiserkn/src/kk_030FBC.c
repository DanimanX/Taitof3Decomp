/* ROM 0x030FBC: CPU fighter AI main loop (task body): reset SP to the saved
 * task stack $122(A2), wait while the fighter is busy (D7 bits 26/31/29 ->
 * clr $58(A2), yield one frame via 0x02A8A2), then pick a branch from D6
 * (bit 12 -> 0x03305E, bit 26 with $1A(A3) != 0 -> 0x0312BC), else choose the
 * action with 0x03107A and dispatch through the 19-entry table at 0x03100A
 * indexed by $138(A2). Handlers either yield (0x000A86) or branch back here.
 *
 * The segment runs from 0x030FBC through the chosen handler (weighted
 * random picker 0x031B64 and its action rows) to the first yield at 0x000A86;
 * handlers branch back to 0x030FBC / 0x030FF6, which the loop below follows.
 * Captures: seg_030FBC (seg.py cap 030FBC all), 18 segments. */
#include "kk_auto.h"

/* ROM 0x02A8A2: yield one frame (push #1, jsr $A86). */
static int yield_2a8a2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0001u);                                    /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps, D0 = step1:step2 (jsr 0x1FFA ; swap ; fall into 0x1FFA). */
static int rng_1ff4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) != 0) return -1;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                 /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                      /* 0x001FFA .. rts */
}

/* ROM 0x02AA3C: jsr 0x02AA22 (store D0.w to $58(A2), D1 = 7, yield). */
static int act_2aa3c(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002AA40u);                                /* 0x02AA3C jsr $2aa22(pc) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                 /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 7u;                                                /* 0x02AA26 moveq #8,d1 ; 0x02AA28 subq.w #1,d1 */
    push_long(m, r, 0x0002AA32u);                                /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_2a8a2(m, r);
}

static int choose_30ff6(const f3mem_t *m, f3regs_t *r);

static int loop_top(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];

    r->a[7] = rd32(m, a2 + 0x122u);                              /* 0x030FBC movea.l $122(a2),a7 */
                                                                 /* 0x030FC0 bra.w $30fce */
    if ((r->d[7] & (1u << 26)) || (r->d[7] & (1u << 31)) ||      /* 0x030FCE..0x030FDE btst #$1a/#$1f/#$1d,d7 */
        (r->d[7] & (1u << 29))) {
        wr16(m, a2 + 0x58u, 0u);                                 /* 0x030FC4 clr.w $58(a2) */
        push_long(m, r, 0x00030FCEu);                            /* 0x030FC8 jsr $2a8a2.l */
        return yield_2a8a2(m, r);
    }
    if (r->d[6] & (1u << 12)) {                                  /* 0x030FE0 btst #$c,d6 ; bne.w $3305e */
        r->pc = 0x03305Eu;
        return 0;
    }
    if ((r->d[6] & (1u << 26)) &&                                /* 0x030FE8 btst #$1a,d6 ; beq.b */
        rd16(m, a3 + 0x1Au) != 0u) {                             /* 0x030FEE tst.w $1a(a3) ; bne.w $312bc */
        r->pc = 0x0312BCu;
        return 0;
    }
    return choose_30ff6(m, r);
}

/* 0x030FF6: choose the action (0x03107A) and jump through the table at 0x03100A. */
static int choose_30ff6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00030FFCu);                                /* 0x030FF6 jsr $3107a.l */
    if (Kk_03107A(m, r) < 0) return -1;
    d0w = rd16(m, a2 + 0x138u);                                  /* 0x030FFC move.w $138(a2),d0 */
    d0w = (uint16_t)(d0w + d0w);                                 /* 0x031000 add.w d0,d0 */
    d0w = (uint16_t)(d0w + d0w);                                 /* 0x031002 add.w d0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->a[0] = rd32(m, 0x03100Au + (uint32_t)(int32_t)(int16_t)d0w); /* 0x031004 movea.l $3100a(pc,d0.w),a0 */
    r->pc = r->a[0];                                             /* 0x031008 jmp (a0) */
    return 0;
}

/* ROM 0x031B64: weighted random action: A0 = table of 0x24-byte rows
 * (16 weights + handler), column ((A5+0x13BE >> 3) & 3) + 4 * A5+0x13BC. */
static int pick_31b64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    uint16_t d0w, d1w, d4w, w;

    wr32(m, a2 + 0x134u, r->a[0]);                               /* 0x031B64 move.l a0,$134(a2) */
    push_long(m, r, 0x00031B6Cu);                                /* 0x031B68 jsr $1ff4.w */
    if (rng_1ff4(m, r) < 0) return -1;
    d0w = (uint16_t)(r->d[0] & 0xFFu);                           /* 0x031B6C andi.w #$ff,d0 */
    r->a[0] = rd32(m, a2 + 0x134u);                              /* 0x031B70 movea.l $134(a2),a0 */
    d1w = rd16(m, a5 + 0x13BEu);                                 /* 0x031B74 move.w $13be(a5),d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                         /* 0x031B78 asr.w #3,d1 */
    d1w &= 3u;                                                   /* 0x031B7A andi.w #3,d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                 /* 0x031B7E move.w $13bc(a5),d4 */
    d4w = (uint16_t)(d4w + d4w);                                 /* 0x031B82 add.w d4,d4 */
    d4w = (uint16_t)(d4w + d4w);                                 /* 0x031B84 add.w d4,d4 */
    d1w = (uint16_t)(d1w + d4w);                                 /* 0x031B86 add.w d4,d1 */
    d1w = (uint16_t)(d1w + d1w);                                 /* 0x031B88 add.w d1,d1 */
    for (;;) {
        w = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d1w);  /* 0x031B8A sub.w (a0,d1.w),d0 */
        if (d0w < w) { d0w = (uint16_t)(d0w - w); break; }       /* 0x031B8E bcs.b $31b96 */
        d0w = (uint16_t)(d0w - w);
        r->a[0] += 0x24u;                                        /* 0x031B90 lea $24(a0),a0 ; 0x031B94 bra.b $31b8a */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->a[0] = rd32(m, r->a[0] + 0x20u);                          /* 0x031B96 movea.l $20(a0),a0 */
    r->pc = r->a[0];                                             /* 0x031B9A jmp (a0) */
    return 0;
}

/* table entry 0: ROM 0x0330DE */
static int act_330de(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 0x67u, 0xFFu);                              /* 0x0330DE move.b #$ff,$67(a2) */
    push_long(m, r, 0x000330EAu);                                /* 0x0330E4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                               /* 0x0330EA beq.b $330f2 */
        push_long(m, r, 0x000330F2u);                            /* 0x0330EC jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }
    r->a[0] = 0x000330FAu;                                       /* 0x0330F2 lea $330fa(pc),a0 */
    return pick_31b64(m, r);                                     /* 0x0330F6 bra.w $31b64 */
}

/* table entry 7: ROM 0x032E1A */
static int act_32e1a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00032E1Eu);                                /* 0x032E1A jsr $1ff4.w */
    if (rng_1ff4(m, r) < 0) return -1;
    if ((r->d[0] & 1u) == 0u) {                                  /* 0x032E1E btst #0,d0 ; beq.w $32e2a */
        if (!(r->d[7] & (1u << 16)) && !(r->d[7] & (1u << 17)) && /* 0x032E2A..0x032E36 btst #$10/#$11,d7 */
            (uint16_t)r->d[2] <= 0x80u) {                        /* 0x032E3A cmpi.w #$80,d2 ; bhi.w $32e4c */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 6u;              /* 0x032E42 move.w #$6,d0 */
            push_long(m, r, 0x00032E4Cu);                        /* 0x032E46 jsr $2aa3c.l */
            return act_2aa3c(m, r);
        }
        if (!(r->d[6] & (1u << 29))) {                           /* 0x032E4C btst #$1d,d6 ; beq.w $30fbc */
            r->pc = 0x030FBCu;
            return 0;
        }
        r->a[1] = rd32(m, a2 + 0x2Cu);                           /* 0x032E54 movea.l $2c(a2),a1 */
        if (!(rd8(m, r->a[1] + 1u) & 0x80u)) {                   /* 0x032E58 tst.b 1(a1) ; bmi.w $32e72 */
            push_long(m, r, 0x00032E64u);                        /* 0x032E60 jsr $1ff4.w */
            if (rng_1ff4(m, r) < 0) return -1;
            d0w = (uint16_t)(r->d[0] & 5u);                      /* 0x032E64 andi.w #$5,d0 */
            d0w = (uint16_t)(d0w + d0w);                         /* 0x032E68 add.w d0,d0 */
            d0w = rd16(m, 0x032EAAu + d0w);                      /* 0x032E6A move.w $32eaa(pc,d0.w),d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            /* 0x032E6E bra.w $3375c */
            r->a[1] = rd32(m, a2 + 0x2Cu);                       /* 0x03375C movea.l $2c(a2),a1 */
            if (rd8(m, r->a[1] + 1u) & 0x80u) {                  /* 0x033760 tst.b 1(a1) ; bmi.w $30fbc */
                r->pc = 0x030FBCu;
                return 0;
            }
            push_long(m, r, 0x0003376Eu);                        /* 0x033768 jsr $2a96a.l */
            r->pc = 0x02A96Au;
            return Kk_02A96A(m, r);
        }
    }
    /* 0x032E72 */
    if (!(r->d[6] & (1u << 29))) {                               /* 0x032E72 btst #$1d,d6 ; beq.w $30fbc */
        r->pc = 0x030FBCu;
        return 0;
    }
    if ((uint16_t)r->d[2] >= 0xA0u) {                            /* 0x032E7A cmpi.w #$a0,d2 ; bcs.w $32e92 */
        wr16(m, a2 + 0x58u, 1u);                                 /* 0x032E82 move.w #$1,$58(a2) */
        push_long(m, r, 0x00032E8Eu);                            /* 0x032E88 jsr $2a8a2.l */
        return yield_2a8a2(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1Fu;                   /* 0x032E92 move.w #$1f,d0 */
    push_long(m, r, 0x00032E9Cu);                                /* 0x032E96 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}

/* jsr 0x02A96A with D0.w = code: store it in $58(A2), D1 = 7, yield. */
static int call_2a96a(const f3mem_t *m, f3regs_t *r, uint16_t code, uint32_t ret)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | code;
    push_long(m, r, ret);
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}

/* ROM 0x0334D6: wait while the opponent object $2C(A2) is flagged (yield),
 * else D0.w = 0xFFFF and return (Z clear). */
static int sub_334d6(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    r->a[1] = rd32(m, r->a[2] + 0x2Cu);                          /* 0x0334D6 movea.l $2c(a2),a1 */
    if (rd8(m, r->a[1] + 1u) & 0x80u) {                          /* 0x0334DA tst.b 1(a1) ; bpl.w $334f8 */
        wr16(m, r->a[2] + 0x58u, 0u);                            /* 0x0334E2 clr.w $58(a2) */
        push_long(m, r, 0x000334ECu);                            /* 0x0334E6 jsr $2a8a2.l */
        return yield_2a8a2(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;                 /* 0x0334F8 move.w #$ffff,d0 */
    r->a[7] += 4u;                                               /* 0x0334FC rts */
    return 0;
}

/* action row handler: ROM 0x033376 */
static int act_33376(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0003337Cu);                                /* 0x033376 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                               /* 0x03337C beq.b $333a8 */
        if (sub_334d6(m, r, 0x00033384u) < 0) return -1;         /* 0x03337E jsr $334d6.l */
        if (r->pc == 0x000A86u) return 0;
        return call_2a96a(m, r, 0x002Eu, 0x00033392u);           /* 0x033384 beq (not taken) ; 0x033388..0x03338C */
    }
    if ((uint16_t)r->d[2] > 0x90u) {                             /* 0x0333A8 cmpi.w #$90,d2 ; bhi.w $30fbc */
        r->pc = 0x030FBCu;
        return 0;
    }
    push_long(m, r, 0x000333B6u);                                /* 0x0333B0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    return call_2a96a(m, r, 0x0034u, 0x000333C0u);               /* 0x0333B6 move.w #$34,d0 ; jsr $2a96a.l */
}

/* action row handler: ROM 0x03342C */
static int act_3342c(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];

    if (d2w > 0xB0u || d2w < 0x80u) {                            /* 0x03342C..0x033438 bhi/bcs.w $30fbc */
        r->pc = 0x030FBCu;
        return 0;
    }
    if (sub_334d6(m, r, 0x00033442u) < 0) return -1;             /* 0x03343C jsr $334d6.l */
    if (r->pc == 0x000A86u) return 0;
    return call_2a96a(m, r, 0x002Eu, 0x00033450u);               /* 0x033442 beq (not taken) ; 0x033446..0x03344A */
}

/* action row handler: ROM 0x0335F2 */
static int act_335f2(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[2] > 0x90u) {                             /* 0x0335F2 cmpi.w #$90,d2 ; bhi.w $30fbc */
        r->pc = 0x030FBCu;
        return 0;
    }
    return call_2a96a(m, r, 0x001Fu, 0x00033604u);               /* 0x0335FA move.w #$1f,d0 ; jsr $2a96a.l */
}

/* ROM 0x031476: pick from the action table 0x03148E (when $3C(A3) < 0) or 0x031542. */
static int act_31476(const f3mem_t *m, f3regs_t *r)
{
    if (rd32(m, r->a[3] + 0x3Cu) & 0x80000000u)                  /* 0x031476 tst.l $3c(a3) ; bmi.b $3147e */
        r->a[0] = 0x0003148Eu;                                   /* 0x03147E lea $3148e(pc),a0 */
    else
        r->a[0] = 0x00031542u;                                   /* 0x031486 lea $31542(pc),a0 */
    return pick_31b64(m, r);                                     /* bra.w $31b64 */
}

/* action row handler: ROM 0x031BCE */
static int act_31bce(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, 0u);                                /* 0x031BCE clr.w $58(a2) */
    if (!(r->d[6] & 0x80000000u)) {                              /* 0x031BD2 tst.l d6 ; bpl.w $30fbc */
        r->pc = 0x030FBCu;
        return 0;
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                              /* 0x031BD8 move.b #$ff,$67(a2) */
    push_long(m, r, 0x00031BE4u);                                /* 0x031BDE jsr $2a8a2.l */
    return yield_2a8a2(m, r);
}

int Kk_030FBC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    int guard = 0;
    if (r->pc != 0x030FBCu) return -1;
    while (r->pc != 0x000A86u) {
        if (++guard > 100000) return -1;   /* safety net: the ROM loop always yields eventually */
        switch (r->pc) {
        case 0x030FBCu: rc = loop_top(m, r); break;
        case 0x030FF6u: rc = choose_30ff6(m, r); break;
        case 0x03305Eu: rc = Kk_03305E(m, r); break;
        case 0x0312BCu: rc = Kk_0312BC(m, r); break;
        case 0x03133Au: rc = Kk_03133A(m, r); break;
        case 0x032EB6u: rc = Kk_032EB6(m, r); break;
        case 0x0330DEu: rc = act_330de(m, r); break;
        case 0x032E1Au: rc = act_32e1a(m, r); break;
        case 0x03321Au: rc = Kk_03321A(m, r); break;
        case 0x033574u: rc = Kk_033574(m, r); break;
        case 0x033504u: {
            /* Kk_033504 leaves r->pc alone when it branches back into this loop:
             * D7 bit 16/17 path -> bra 0x030FBC, else beq.w 0x030FF6. */
            uint32_t d7 = r->d[7];
            rc = Kk_033504(m, r);
            if (rc == 0 && r->pc == 0x033504u)
                r->pc = (d7 & 0x00030000u) ? 0x030FBCu : 0x030FF6u;
            break;
        }
        case 0x033486u:
            rc = Kk_033486(m, r);
            if (rc == 0 && r->pc == 0x033486u) r->pc = 0x030FBCu;   /* 0x033498 bhi.w $30fbc */
            break;
        case 0x033376u: rc = act_33376(m, r); break;
        case 0x03342Cu: rc = act_3342c(m, r); break;
        case 0x0335F2u: rc = act_335f2(m, r); break;
        case 0x031476u: rc = act_31476(m, r); break;
        case 0x031BCEu: rc = act_31bce(m, r); break;
        default: return -1;                /* handler not translated (no capture reaches it yet) */
        }
        if (rc < 0) return -1;
    }
    return 0;
}
