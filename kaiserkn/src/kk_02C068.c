/* ROM 0x02C068: AI dispatcher; reset task SP from A2+0x120, call Kk_02C5EE (exit to 0x02C7AA if Z=1), test D6 bit 12 (exit to 0x02C4EE), set A2+0x67=0xFF, optionally call Kk_02A770 on Kk_02AE04 hit, and jump via weighted difficulty table 0x02C0C4. */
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

int Kk_02C068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d4w;

    r->a[7] = rd32(m, a2 + 0x0120u);                               /* 0x02C068 movea.l $120(a2),a7 */

    push_long(m, r, 0x0002C070u);                                  /* 0x02C06C jsr $2c5ee(pc) */
    if (Kk_02C5EE(m, r) < 0) {
        return -1;
    }
    if (r->d[0] == 0u) {                                           /* 0x02C070 beq.w $2c7aa */
        return 0;                                                  /* exits to 0x02C7AA */
    }
    if ((r->d[6] & 0x1000u) != 0u) {                               /* 0x02C074..0x02C078 btst #$c,d6 ; bne.w $2c4ee */
        return 0;                                                  /* exits to 0x02C4EE */
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x02C07C move.b #$ff,$67(a2) */

    push_long(m, r, 0x0002C088u);                                  /* 0x02C082 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02C088 beq.b $2c090 */
        push_long(m, r, 0x0002C090u);                              /* 0x02C08A jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x0002C094u);                                  /* 0x02C090 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02C094 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    a0 = 0x0002C0C4u;                                              /* 0x02C098 lea.l $2c0c4(pc),a0 */
    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x02C09C move.w $13be(a5),d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x02C0A0 asr.w #$3,d1 */
    d1w &= 0x0003u;                                                /* 0x02C0A2 andi.w #$3,d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x02C0A6 move.w $13bc(a5),d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02C0AA add.w d4,d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02C0AC add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x02C0AE add.w d4,d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x02C0B0 add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint16_t weight = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02C0B2 sub.w (a0,d1.w),d0 */
        int borrow = (d0w < weight);
        d0w = (uint16_t)(d0w - weight);
        if (borrow) {                                              /* 0x02C0B6 bcs.b $2c0be */
            break;
        }
        a0 += 0x24u;                                               /* 0x02C0B8 lea.l $24(a0),a0 ; 0x02C0BC bra.b $2c0b2 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, a0 + 0x20u);                                 /* 0x02C0BE movea.l $20(a0),a0 */
    return 0;                                                      /* 0x02C0C2 jmp (a0) */
}
