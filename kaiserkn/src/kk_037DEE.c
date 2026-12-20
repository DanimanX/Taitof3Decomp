/* ROM 0x037DEE: AI decision step: roll Kk_001FFA; if (D0 & 3) == 0 jump back to 0x037DE6, else approach to distance 0x3E via 0x02AC2E/0x02ABB0 (yielding via 0x000A86) or pick attack/action via Kk_02A96A/Kk_02A902/0x02AA3C. */
#include "kk_auto.h"

/* 0x02A8A2 up to jsr $A86: yield one frame. */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_long(m, r, ret_pc);
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* 0x02ABB0: approach loop up to its first yield at 0x02A8A2. */
static int sub_02ABB0_entry(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];

    if (d2w > d0w) {                                               /* 0x02ABB0..0x02ABB2 cmp.w d0, d2 ; bhi.b $2abec */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x02ABEC swap d0 */
        push_long(m, r, r->d[0]);                                  /* 0x02ABEE move.l d0, -(a7) */
        wr16(m, r->a[2] + 0x58u, 1u);                              /* 0x02ABF0 move.w #$1, $58(a2) */
        return yield_02A8A2(m, r, 0x0002ABFAu);                    /* 0x02ABF6 jsr $2a8a2(pc) */
    }
    if (d2w == d0w) {                                              /* 0x02ABB4 beq.w $2a516 (no capture reaches it yet) */
        return Kk_02A516(m, r);
    }
    /* 0x02ABB8 (no capture reaches it yet) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x02ABB8 swap d0 */
    push_long(m, r, r->d[0]);                                      /* 0x02ABBA move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, 2u);                                  /* 0x02ABBC move.w #$2, $58(a2) */
    return yield_02A8A2(m, r, 0x0002ABC6u);                        /* 0x02ABC2 jsr $2a8a2(pc) */
}

/* 0x02AA3C (no capture reaches it yet): start move D0.w and yield at 0x02A8A2. */
static int sub_02AA3C_entry(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                   /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26..0x02AA28 moveq #$8, d1 ; subq.w #$1, d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_037DEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (r->pc != 0x037DEEu)
        return -1;

    push_long(m, r, 0x00037DF2u);                                  /* 0x037DEE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    d0w = (uint16_t)(r->d[0] & 3u);                                /* 0x037DF2 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x037DF6 beq.b $37de6 */
        r->pc = 0x00037DE6u;
        return 0;
    }

    d0w = (uint16_t)(d0w << 4);                                    /* 0x037DF8 lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x037DFA swap d0 */
    r->d[0] = set_word(r->d[0], 0x003Eu);                          /* 0x037DFC move.w #$3e, d0 */
    push_long(m, r, 0x00037E06u);                                  /* 0x037E00 jsr $2ac2e.l */
    {
        uint16_t d2w = (uint16_t)r->d[2];
        if ((int16_t)d2w < 0) {                                    /* 0x02AC2E..0x02AC30 */
            d2w = (uint16_t)(-(int16_t)d2w);
            r->d[2] = set_word(r->d[2], d2w);
        }
        if (d2w > 0x003Eu) {                                       /* 0x02AC34..0x02AC36 cmp.w d0, d2 ; bls.w $2a516 */
            return sub_02ABB0_entry(m, r);                         /* 0x02AC3A bra.w $2abb0 */
        }
        if (Kk_02A516(m, r) < 0)
            return -1;
    }

    /* 0x037E06..0x037E72 (no capture reaches it yet, not counted) */
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x037E06 beq.b $37e60 */
        push_long(m, r, 0x00037E64u);                              /* 0x037E60 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0)
            return -1;
        if ((int16_t)r->d[0] < 0) {                                /* 0x037E64 bmi.w $37b98 */
            r->pc = 0x00037B98u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], 0x003Du);                      /* 0x037E68 move.w #$3d, d0 */
        push_long(m, r, 0x00037E72u);                              /* 0x037E6C jsr $2a96a.l */
        r->pc = 0x02A96Au;
        return Kk_02A96A(m, r);
    }

    if ((int8_t)rd8(m, a5 + 0x1398u) <= 0 &&                       /* 0x037E08..0x037E0C tst.b $1398(a5) ; bgt.b $37e36 */
        rd16(m, a5 + 0x13A6u) != 1u &&                             /* 0x037E0E..0x037E14 cmpi.w #$1, $13a6(a5) ; beq.b $37e36 */
        (int16_t)rd16(m, a2 + 0x60u) <= 0x22) {                    /* 0x037E16..0x037E1C cmpi.w #$22, $60(a2) ; bgt.b $37e36 */
        push_long(m, r, 0x00037E22u);                              /* 0x037E1E jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0)
            return -1;
        d0w = (uint16_t)(r->d[0] & 0x000Fu);                       /* 0x037E22 andi.w #$f, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x037E26 bne.b $37e36 */
            r->d[0] = set_word(r->d[0], 0x0042u);                  /* 0x037E28 move.w #$42, d0 */
            push_long(m, r, 0x00037E32u);                          /* 0x037E2C jsr $2a96a.l */
            r->pc = 0x02A96Au;
            return Kk_02A96A(m, r);
        }
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              ((rd8(m, a2 + 0x0Cu) & 1u) ? 0xF7u : 0xFBu);         /* 0x037E36..0x037E42 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x037E46 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0009u);                          /* 0x037E48 move.w #$9, d0 */
    push_long(m, r, 0x00037E52u);                                  /* 0x037E4C jsr $2a902.l */
    r->pc = 0x02A902u;
    /* Note: 0x02A902 yields via 0x000A86 before returning to 0x037E52. */
    (void)sub_02AA3C_entry;
    return Kk_02A902(m, r);
}
