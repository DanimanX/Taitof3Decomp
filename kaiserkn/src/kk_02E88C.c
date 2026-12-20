/* ROM 0x02E88C: AI dispatcher; reset task SP from A2+0x120, call Kk_02EF0C (exit to 0x02F07E if Z=1), test D6 bit 12 (exit to 0x02EE0C), set A2+0x67=0xFF, optionally call Kk_02A770 on Kk_02AE04 hit, and jump via weighted difficulty table 0x02E8E8. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02E88C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d4w;

    r->a[7] = rd32(m, a2 + 0x0120u);                               /* 0x02E88C movea.l $120(a2),a7 */

    push_long(m, r, 0x0002E894u);                                  /* 0x02E890 jsr $2ef0c(pc) */
    if (Kk_02EF0C(m, r) < 0) {
        return -1;
    }
    if (r->d[0] == 0u) {                                           /* 0x02E894 beq.w $2f07e */
        return 0;                                                  /* exits to 0x02F07E */
    }
    if ((r->d[6] & 0x1000u) != 0u) {                               /* 0x02E898..0x02E89C btst #$c,d6 ; bne.w $2ee0c */
        return 0;                                                  /* exits to 0x02EE0C */
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x02E8A0 move.b #$ff,$67(a2) */

    push_long(m, r, 0x0002E8ACu);                                  /* 0x02E8A6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02E8AC beq.b $2e8b4 */
        push_long(m, r, 0x0002E8B4u);                              /* 0x02E8AE jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x0002E8B8u);                                  /* 0x02E8B4 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02E8B8 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    a0 = 0x0002E8E8u;                                              /* 0x02E8BC lea.l $2e8e8(pc),a0 */
    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x02E8C0 move.w $13be(a5),d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x02E8C4 asr.w #$3,d1 */
    d1w &= 0x0003u;                                                /* 0x02E8C6 andi.w #$3,d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x02E8CA move.w $13bc(a5),d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02E8CE add.w d4,d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02E8D0 add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x02E8D2 add.w d4,d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x02E8D4 add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint16_t weight = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02E8D6 sub.w (a0,d1.w),d0 */
        int borrow = (d0w < weight);
        d0w = (uint16_t)(d0w - weight);
        if (borrow) {                                              /* 0x02E8DA bcs.b $2e8e2 */
            break;
        }
        a0 += 0x24u;                                               /* 0x02E8DC lea.l $24(a0),a0 ; 0x02E8E0 bra.b $2e8d6 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, a0 + 0x20u);                                 /* 0x02E8E2 movea.l $20(a0),a0 */
    return 0;                                                      /* 0x02E8E6 jmp (a0) */
}
