/* ROM 0x03A2C4: AI movement/attack selector: roll PRNG (0x001FFA) to pick one of 4 ranges, check distance via 0x02ABAA, then enter 0x03A514/0x03A526 (0x02AAB8) or 0x02AA3C until task yield at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

static int yield_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                   /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 0x00000008u;                                         /* 0x02AA26 moveq #$8, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02ABAA: return -1 in D0 if |D2.w| == D0.w (0x02A516). */
static int helper_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];
    (void)m;

    if ((int16_t)d2w < 0) {                                        /* 0x02ABAA..0x02ABAC tst.w d2 ; bpl.b $2abb0 */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x02ABAE neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w == d0w) {                                              /* 0x02ABB0..0x02ABB4 cmp.w d0, d2 ; beq.w $2a516 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x02A516 moveq #$ff, d0 */
        r->a[7] += 4u;                                             /* 0x02A518 rts */
        return 0;
    }
    /* 0x02ABB2 / 0x02ABB8 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x03A514 / 0x03A526 -> 0x02AAB8 -> 0x02AA22 -> 0x02A8A2 -> 0x000A86 */
static int tail_03A536(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x03A536 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0022u);                          /* 0x03A538 move.w #$22, d0 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                /* 0x03A53C move.b #$ff, $67(a2) */
    /* 0x03A542 jmp $2aab8.l */
    push_word(m, r, (uint16_t)r->d[0]);                            /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                      /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x02AABE swap d0 */
    push_long(m, r, 0x0002AAC4u);                                  /* 0x02AAC0 jsr $2aa22(pc) */
    return yield_02AA22(m, r);
}

/* ROM 0x03A514: set attack parameters and tail-jump to 0x02AAB8. */
static int helper_03A514(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0006u);                          /* 0x03A514 move.w #$6, d0 */
    r->d[1] = 0x00700030u;                                         /* 0x03A518 move.l #$700030, d1 */
    r->d[4] = 0x00680038u;                                         /* 0x03A51E move.l #$680038, d4 */
    return tail_03A536(m, r);                                      /* 0x03A524 bra.b $3a536 */
}

static int entry_03A2C4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->d[0] = 0x007F0000u;                                         /* 0x03A2C4..0x03A2C6 moveq #$7f, d0 ; swap d0 */
    push_long(m, r, 0x0003A2CCu);                                  /* 0x03A2C8 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)r->d[0];

    if (d0w < 0x3A83u) {                                           /* 0x03A2CC..0x03A2D0 subi.w #$3a83, d0 ; bcs.b $3a2e0 */
        d0w = (uint16_t)(d0w - 0x3A83u);
        d0w = (uint16_t)((d0w & 0x000Fu) + 0x0080u);               /* 0x03A2E0..0x03A2E4 andi.w #$f, d0 ; addi.w #$80, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0003A2EEu);                              /* 0x03A2E8 jsr $2abaa.l */
        if (helper_02ABAA(m, r) < 0) return -1;
        push_long(m, r, 0x0003A2F2u);                              /* 0x03A2EE jsr $3a514(pc) */
        return helper_03A514(m, r);
    }
    d0w = (uint16_t)(d0w - 0x3A83u);
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w < 0x1D41u) {                                           /* 0x03A2D2..0x03A2D6 subi.w #$1d41, d0 ; bcs.b $3a2f6 */
        d0w = (uint16_t)(d0w - 0x1D41u);
        d0w = (uint16_t)((d0w & 0x000Fu) + 0x0080u);               /* 0x03A2F6..0x03A2FA andi.w #$f, d0 ; addi.w #$80, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0003A304u);                              /* 0x03A2FE jsr $2abaa.l */
        if (helper_02ABAA(m, r) < 0) return -1;
        push_long(m, r, 0x0003A308u);                              /* 0x03A304 jsr $3a514(pc) */
        return helper_03A514(m, r);
    }
    d0w = (uint16_t)(d0w - 0x1D41u);
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w < 0x3A83u) {                                           /* 0x03A2D8..0x03A2DC subi.w #$3a83, d0 ; bcs.b $3a30c */
        d0w = (uint16_t)(d0w - 0x3A83u);
        d0w = (uint16_t)((d0w & 0x000Fu) + 0x0080u);               /* 0x03A30C..0x03A310 andi.w #$f, d0 ; addi.w #$80, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0003A31Au);                              /* 0x03A314 jsr $2abaa.l */
        if (helper_02ABAA(m, r) < 0) return -1;
        return helper_03A514(m, r);                                /* 0x03A31A bra.w $3a514 */
    }
    d0w = (uint16_t)(d0w - 0x3A83u);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x03A2DE bra.b $3a31e */
    push_long(m, r, 0x0003A322u);                                  /* 0x03A31E jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)((r->d[0] & 0x000Fu) + 0x006Eu);               /* 0x03A322..0x03A326 andi.w #$f, d0 ; addi.w #$6e, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x03A32A swap d0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x03A32C move.w #$80, d0 */
    push_long(m, r, 0x0003A336u);                                  /* 0x03A330 jsr $2abaa.l */
    if (helper_02ABAA(m, r) < 0) return -1;
    push_long(m, r, 0x0003A33Au);                                  /* 0x03A336 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)r->d[0];
    if (d0w >= 0x9999u) {                                          /* 0x03A33A..0x03A33E subi.w #$9999, d0 ; bcc.w $3a526 */
        d0w = (uint16_t)(d0w - 0x9999u);
        r->d[0] = set_word(r->d[0], 0x0004u);                      /* 0x03A526 move.w #$4, d0 */
        r->d[1] = 0x00800030u;                                     /* 0x03A52A move.l #$800030, d1 */
        r->d[4] = 0x007A0038u;                                     /* 0x03A530 move.l #$7a0038, d4 */
        return tail_03A536(m, r);
    }
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x03A342 move.w #$4, d0 */
    /* 0x03A346 jmp $2aa3c.l */
    push_long(m, r, 0x0002AA40u);                                  /* 0x02AA3C jsr $2aa22(pc) */
    return yield_02AA22(m, r);
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A2C4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A2F2u: goto L_03A2F2;   /* other entry of this span */
    case 0x03A308u: goto L_03A308;   /* other entry of this span */
    case 0x03A35Cu: goto L_03A35C;   /* other entry of this span */
    default: return entry_03A2C4(m, r);
    }

L_03A2F2:
    return leave(r, 0x03A5C4u);                                        /* 0x03A2F2 bra.w $3a5c4 */
L_03A308:
    return leave(r, 0x03A5CCu);                                        /* 0x03A308 bra.w $3a5cc */
L_03A35C:
    push_long(m, r, 0x03A360u);                                        /* 0x03A35C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xCu));           /* 0x03A360 andi.w #$c, d0 */
    /* DATA 0x03A34C-0x03A35B: 4 jump targets (0003A36A 0003A380 0003A39E 0003A3D8) read by 0x03A364 */
    return leave(r, rd32(m, 0x03A34Cu + (uint32_t)(int16_t)r->d[0]));  /* 0x03A364 jmp ([$4a34c, pc, d0.w]) */
}
