/* ROM 0x03A03E: CPU AI main loop for character index 13; resets task stack, handles hitstun/wait yields via 0x02A8A2, and dispatches reactive AI actions via 0x03A7F6 -> 0x03A9A4. */
#include "kk_auto.h"

static int yield_03A03E(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02A8A2: yield one task frame via jsr $A86. */
static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    return yield_03A03E(m, r, 0x0001u, 0x0002A8AAu);               /* 0x02A8A2..0x02A8A6 */
}

/* ROM 0x03A684: pick wait count 1..4 via PRNG and enter 0x02AB1E (yields 1 frame). */
static int sKk_03A684(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0003A688u);                                  /* 0x03A684 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 3u) + 1u));  /* 0x03A688..0x03A68C andi.w #$3,d0 ; addq.w #$1,d0 */
    r->pc = 0x02AB1Eu;                                             /* 0x03A68E jmp $2ab1e.l */
    return Kk_02AB1E(m, r);
}

/* ROM 0x03A9A4: dispatch action code D1 via jump table 0x03A9BE after 0x03A7F6 matches. */
static int sKk_03A9A4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, off;
    uint32_t target;

    wr32(m, r->a[2] + 0x100u, 0x0003A9A0u);                        /* 0x03A9A4 move.l #$3a9a0,$100(a2) */
    d1w = (uint16_t)(0u - (uint16_t)r->d[1]);                      /* 0x03A9AC neg.w d1 */
    off = rd16(m, 0x0003A9BEu + (uint32_t)(int32_t)(int16_t)d1w * 2u); /* 0x03A9AE move.w $3a9be(pc,d1.w*2),d1 */
    r->d[1] = set_word(r->d[1], off);
    target = 0x0003A9BEu + (uint32_t)(int32_t)(int16_t)off;
    push_long(m, r, 0x0003A9BAu);                                  /* 0x03A9B6 jsr $3a9be(pc,d1.w) */
    if (target == 0x0003B49Au) {
        push_long(m, r, 0x0003B49Eu);                              /* 0x03B49A jsr $3a684(pc) */
        return sKk_03A684(m, r);
    }
    /* 0x03A9B6 other targets (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x03A7F6: check reactive AI condition; on match rts directly into 0x03A9A4 pushed by pea. */
static int sKk_03A7F6_cont(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t v5c = (int16_t)rd16(m, a3 + 0x5Cu);

    if (rd16(m, a2 + 0x11Eu) == 0u && v5c != 1 && v5c != 6 && v5c != 7 &&
        v5c != 8 && v5c != 3 && v5c != 4 && v5c != 9 && v5c != 10 &&
        v5c != 12 && v5c != 13 &&
        !(v5c == 1 && (uint16_t)rd16(m, a3 + 0x62u) < 0x28u) &&
        !((uint16_t)d2w <= 0xA0u &&
          (int16_t)rd16(m, a3 + 0x58u) >= 0x1C &&
          (int16_t)rd16(m, a3 + 0x58u) <= 0x1F) &&
        (int16_t)d2w >= 0 && (uint16_t)d2w <= 0x44u) {
        /* 0x03A8F6..0x03A906: tst.w d2 ; bmi ; cmpi.w #$44,d2 ; bhi ; move.w #$fff4,d1 ; moveq #$0,d0 ; rts -> 0x03A9A4 */
        r->d[1] = set_word(r->d[1], 0xFFF4u);
        r->d[0] = 0u;
        return sKk_03A9A4(m, r);
    }
    /* 0x03A7F6 other branches (no capture reaches it yet, not counted) */
    return -1;
}

static int entry_03A03E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x03A03Eu: goto L_03A03E;
    default: return -1;
    }

L_03A03E:
    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x03A03E movea.l $120(a2),a7 */
    wr32(m, a2 + 0x100u, 0x0003A7F6u);                             /* 0x03A042 move.l #$3a7f6,$100(a2) */
    goto L_03A052;                                                 /* 0x03A04A bra.b $3a052 */

L_03A04C:
    push_long(m, r, 0x0003A052u);                                  /* 0x03A04C jsr $2a8a2.l */
    return sKk_02A8A2_yield(m, r);

L_03A052:
    if ((r->d[7] & (1u << 29)) != 0u) {                            /* 0x03A052..0x03A056 btst.l #$1d,d7 ; bne.b $3a04c */
        goto L_03A04C;
    }
    if ((r->d[7] & (1u << 31)) != 0u) {                            /* 0x03A058..0x03A05C btst.l #$1f,d7 ; bne.b $3a04c */
        goto L_03A04C;
    }
    if ((r->d[2] & 0x8000u) != 0u) {                               /* 0x03A05E..0x03A060 tst.w d2 ; bpl.b $3a06e */
        wr16(m, a2 + 0x58u, 1u);                                   /* 0x03A062 move.w #$1,$58(a2) */
        push_long(m, r, 0x0003A06Eu);                              /* 0x03A068 jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }
    if ((r->d[6] & (1u << 12)) != 0u) {                            /* 0x03A06E..0x03A072 btst.l #$c,d6 ; bne.w $3a728 */
        /* 0x03A728 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0003A07Au);                                  /* 0x03A076 jsr $3a7f6(pc) */
    return sKk_03A7F6_cont(m, r);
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

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03A15A: write the byte D0 as two ASCII hex digits at -(A0). */
static int s_03A15A(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x03A15A move.b d0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] >> 4); /* 0x03A15C lsr.b #$4, d6 */
    if ((uint8_t)r->d[6] >= 0xAu) {                                    /* 0x03A15E cmpi.b #$a, d6; 0x03A162 bcs.w $3a16a */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 9u);   /* 0x03A166 addi.b #$9, d0 */
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] + 0x30u);    /* 0x03A16A addi.b #$30, d6 */
    r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);                /* 0x03A16E move.w d6, -(a0) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x03A170 move.b d0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] & 0xFu);     /* 0x03A172 andi.b #$f, d6 */
    if ((uint8_t)r->d[6] >= 0xAu) {                                    /* 0x03A176 cmpi.b #$a, d6; 0x03A17A bcs.w $3a182 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 9u);   /* 0x03A17E addi.b #$9, d0 */
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(r->d[6] + 0x30u);    /* 0x03A182 addi.b #$30, d6 */
    r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);                /* 0x03A186 move.w d6, -(a0) */
    return rts(m, r);                                                  /* 0x03A188 rts */
}

/* ROM 0x03A192: part of the weight display of 0x03A0CC. */
static int s_03A192(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = r->a[0] - 0x20u;                                         /* 0x03A192 lea.l -$20(a0), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));    /* 0x03A196 asr.w #$1, d0 */
    r->d[1] = (r->d[0] >> 3) & 0xFu;                                   /* 0x03A198 bfextu d0{25:4}, d1 */
    if (r->d[1] != 0u) {                                               /* 0x03A19C beq.b $3a1a8 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | 8u;                        /* 0x03A19E move.b #$8, d6 */
L_03A1A2:
        r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);            /* 0x03A1A2 move.w d6, -(a0) */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x03A1A4 dbra d1, $3a1a2 */
        if ((uint16_t)r->d[1] != 0xFFFFu) goto L_03A1A2;               /* 0x03A1A4 dbra d1, $3a1a2 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x03A1A8 andi.w #$7, d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, 0x03A18Au + (uint32_t)(int16_t)r->d[0]); /* 0x03A1AC move.b $3a18a(pc, d0.w), d6 */
    r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);                /* 0x03A1B0 move.w d6, -(a0) */
    goto L_03A1B6;                                                     /* 0x03A1B2 bra.b $3a1b6 */
L_03A1B6:
    return rts(m, r);                                                  /* 0x03A1B6 rts */
}

int Kk_03A03E(const f3mem_t *m, f3regs_t *r)
{
    int borrow;
    int less;

    switch (r->pc) {
    case 0x03A07Au: goto L_03A07A;
    case 0x03A0CCu: goto L_03A0CC;   /* other entry of this span */
    case 0x03A0DCu: goto L_03A0DC;   /* other entry of this span */
    case 0x03A0ECu: goto L_03A0EC;   /* other entry of this span */
    case 0x03A9A4u: goto L_03A9A4;   /* other entry of this span */
    case 0x03A052u: goto L_03A052;
    case 0x03A06Eu: goto L_03A06E;
    case 0x03A0C8u: goto L_03A0C8;
    case 0x03A9BAu: goto L_03A9BA;
    default: return entry_03A03E(m, r);
    }

L_03A03E:
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x03A03E movea.l $120(a2), a7 */
    wr32(m, r->a[2] + 0x100u, 0x3A7F6u);                               /* 0x03A042 move.l #$3a7f6, $100(a2) */
    goto L_03A052;                                                     /* 0x03A04A bra.b $3a052 */
L_03A04C:
    push_long(m, r, 0x03A052u);                                        /* 0x03A04C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03A052:
    if ((r->d[7] & 0x20000000u) != 0u) goto L_03A04C;                  /* 0x03A052 btst.b #$1d, d7; 0x03A056 bne.b $3a04c */
    if ((r->d[7] & 0x80000000u) != 0u) goto L_03A04C;                  /* 0x03A058 btst.b #$1f, d7; 0x03A05C bne.b $3a04c */
    if ((int16_t)r->d[2] < 0) {                                        /* 0x03A05E tst.w d2; 0x03A060 bpl.b $3a06e */
        wr16(m, r->a[2] + 0x58u, 1u);                                  /* 0x03A062 move.w #$1, $58(a2) */
        push_long(m, r, 0x03A06Eu);                                    /* 0x03A068 jsr $2a8a2.l */
        return yield_02A8A2(m, r);
    }
L_03A06E:
    if ((r->d[6] & 0x1000u) != 0u) return leave(r, 0x03A728u);         /* 0x03A06E btst.b #$c, d6; 0x03A072 bne.w $3a728 */
    push_long(m, r, 0x03A07Au);                                        /* 0x03A076 jsr $3a7f6(pc) */
    return leave(r, 0x03A7F6u);
L_03A07A:
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03A07A move.b #$ff, $67(a2) */
    push_long(m, r, 0x03A086u);                                        /* 0x03A080 jsr $39fe6.l */
    if (Kk_039FE6(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) {                                     /* 0x03A086 bne.b $3a090 */
        push_long(m, r, 0x03A08Eu);                                    /* 0x03A088 jsr $39fc8.l */
        if (Kk_039FC8(m, r) < 0) return -1;
        if ((uint16_t)r->d[0] == 0u) goto L_03A096;                    /* 0x03A08E beq.b $3a096 */
    }
    push_long(m, r, 0x03A096u);                                        /* 0x03A090 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_03A096:
    push_long(m, r, 0x03A09Au);                                        /* 0x03A096 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x03A09A andi.w #$ff, d0 */
    r->a[0] = 0x03A1B8u;                                               /* 0x03A09E lea.l $3a1b8(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));           /* 0x03A0A2 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));    /* 0x03A0A6 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));             /* 0x03A0A8 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));           /* 0x03A0AC move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03A0B0 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));        /* 0x03A0B2 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));        /* 0x03A0B4 add.w d4, d1 */
L_03A0B6:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u); /* 0x03A0B6 sub.w (a0, d1.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u)));
    if (!borrow) {                                                     /* 0x03A0BA bcs.b $3a0c2 */
        r->a[0] += 0x24u;                                              /* 0x03A0BC lea.l $24(a0), a0 */
        goto L_03A0B6;                                                 /* 0x03A0C0 bra.b $3a0b6 */
    }
    r->a[0] = rd32(m, r->a[0] + 0x20u);                                /* 0x03A0C2 movea.l $20(a0), a0 */
    push_long(m, r, 0x03A0C8u);                                        /* 0x03A0C6 jsr (a0) */
    return leave(r, r->a[0]);
L_03A0C8:
    goto L_03A03E;                                                     /* 0x03A0C8 bra.w $3a03e */
L_03A0CC:
    push_long(m, r, r->a[4]);                                          /* 0x03A0CC movem.l d0-d1/d5-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->a[2] = 0x03A9E0u + (uint32_t)(int16_t)r->d[1] * 2u;             /* 0x03A0D0 lea.l $90e(a16, d1.w * 2), a2 */
    ;                                                                  /* 0x03A0D6 nop */
    r->d[7] = 4u;                                                      /* 0x03A0D8 moveq #$4, d7 */
    goto L_03A0FA;                                                     /* 0x03A0DA bra.b $3a0fa */
L_03A0DC:
    push_long(m, r, r->a[4]);                                          /* 0x03A0DC movem.l d0-d1/d5-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->a[2] = 0x03ACB0u + (uint32_t)(int16_t)r->d[1] * 2u;             /* 0x03A0E0 lea.l $bce(a16, d1.w * 2), a2 */
    ;                                                                  /* 0x03A0E6 nop */
    r->d[7] = 5u;                                                      /* 0x03A0E8 moveq #$5, d7 */
    goto L_03A0FA;                                                     /* 0x03A0EA bra.b $3a0fa */
L_03A0EC:
    push_long(m, r, r->a[4]);                                          /* 0x03A0EC movem.l d0-d1/d5-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->a[2] = 0x03A1B8u + (uint32_t)(int16_t)r->d[1] * 2u;             /* 0x03A0F0 lea.l $c6(a16, d1.w * 2), a2 */
    ;                                                                  /* 0x03A0F6 nop */
    r->d[7] = 6u;                                                      /* 0x03A0F8 moveq #$6, d7 */
L_03A0FA:
    r->a[4] = r->a[0] + (uint32_t)(int16_t)r->d[1] * 2u;               /* 0x03A0FA lea.l (a0, d1.w * 2), a4 */
    r->a[0] = 0x61CC1Au;                                               /* 0x03A0FE lea.l $61cc1a.l, a0 */
    r->a[3] = r->a[0];                                                 /* 0x03A104 movea.l a0, a3 */
    r->d[5] = 6u;                                                      /* 0x03A106 moveq #$6, d5 */
L_03A108:
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A108 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A10A clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A10C clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A10E clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A110 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A112 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A114 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                               /* 0x03A116 clr.l -(a0) */
    r->a[0] -= 0x60u;                                                  /* 0x03A118 lea.l -$60(a0), a0 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 1u));   /* 0x03A11C dbra d5, $3a108 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_03A108;                   /* 0x03A11C dbra d5, $3a108 */
    r->d[5] = set_word(r->d[5], 0xFFu);                                /* 0x03A120 move.w #$ff, d5 */
L_03A124:
    r->d[6] = set_word(r->d[6], 0x8300u);                              /* 0x03A124 move.w #$8300, d6 */
    if (r->a[2] == r->a[4]) {                                          /* 0x03A128 cmpa.l a4, a2; 0x03A12A bne.b $3a130 */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0xA00u));     /* 0x03A12C addi.w #$a00, d6 */
    }
    r->a[0] = r->a[3];                                                 /* 0x03A130 movea.l a3, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                     /* 0x03A132 move.w (a2), d0 */
    less = (int16_t)r->d[5] < (int16_t)r->d[0];                        /* 0x03A134 sub.w d0, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - r->d[0]));
    if (less) {                                                        /* 0x03A136 bge.b $3a13c */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[5]));    /* 0x03A138 add.w d5, d0 */
        r->d[5] = set_word(r->d[5], 0u);                               /* 0x03A13A clr.w d5 */
    }
    push_long(m, r, 0x03A142u);                                        /* 0x03A13C jsr $3a15a.l */
    if (s_03A15A(m, r) < 0) return -1;
    push_long(m, r, 0x03A148u);                                        /* 0x03A142 jsr $3a192.l */
    if (s_03A192(m, r) < 0) return -1;
    r->a[2] += 0x24u;                                                  /* 0x03A148 lea.l $24(a2), a2 */
    r->a[3] -= 0x80u;                                                  /* 0x03A14C lea.l -$80(a3), a3 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));   /* 0x03A150 dbra d7, $3a124 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_03A124;                   /* 0x03A150 dbra d7, $3a124 */
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x03A154 movem.l (a7)+, d0-d1/d5-d7/a0-a4 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return rts(m, r);                                                  /* 0x03A158 rts */
L_03A9A4:
    wr32(m, r->a[2] + 0x100u, 0x3A9A0u);                               /* 0x03A9A4 move.l #$3a9a0, $100(a2) */
    r->d[1] = set_word(r->d[1], (uint16_t)-(uint16_t)r->d[1]);         /* 0x03A9AC neg.w d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x03A9BEu + (uint32_t)(int16_t)r->d[1] * 2u)); /* 0x03A9AE move.w $3a9be(pc, d1.w), d1 */
    ;                                                                  /* 0x03A9B2 nop */
    ;                                                                  /* 0x03A9B4 nop */
    push_long(m, r, 0x03A9BAu);                                        /* 0x03A9B6 jsr $3a9be(pc, d1.w) */
    return leave(r, 0x03A9BEu + (uint32_t)(int16_t)r->d[1]);
L_03A9BA:
    goto L_03A03E;                                                     /* 0x03A9BA bra.w $3a03e */
}
