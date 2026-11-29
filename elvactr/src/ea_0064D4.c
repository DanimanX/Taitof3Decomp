/* ROM 0x0064D4: initialise the 0x20-byte player-motion record at 0x4001F0
 * from the template at ROM 0x1744A8 and close it with its checksum word.
 *
 *   0064D4  A0 = 0x4001F0 (the record), A1 = 0x1744A8 (the template)
 *   0064E0  +0x12/+0x13 = the two bytes at 0x174544/0x174545
 *   0064F0  bit-block copy +0x14..+0x19: the four nibbles of +0x14 and +0x16
 *           into the same bit positions, the flag pair at +0x18 normalised
 *           to 0/1 by btst/sne/neg and inserted, and the remaining
 *           +0x18/+0x19 fields copied verbatim
 *   0065AA  +0x1A/+0x1C = the template words
 *   0065B6  jsr 0x0060F8 with (record, 0x20): sum the 16 words and store
 *           -(sum) in the last one, returning its low word and the negated sum
 *   0065C2  rts
 *
 * Only the record bytes 0x12..0x1F are written; 0x00..0x11 keep their RAM
 * content, and the checksum covers all 16 words including them. */
#include "ea_auto.h"

/* 0x0060F8: checksum the `size` bytes (a word count) of the record at A1.
 * D3 accumulates the first (size/2 - 1) words, then the last word is replaced
 * by -(sum); D0 = (sum + old last) & 0xFFFF, D1 = -sum, A0 = sum + old last.
 * D2/D3 are saved and restored; the word argument at 0x10(SP) and the record
 * pointer at 0xC(SP) are the caller's. */
static void h_0060F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t d3saved = r->d[3], d2saved = r->d[2];
    uint32_t a1;                                     /* 0x0060FC movea.l $c(a7),a1 */
    uint32_t d0, d1, d2, d3, a0;

    r->a[7] = sp - 8u;                               /* 0x0060F8/0x0060FA */
    wr32(m, r->a[7] + 0u, d3saved);
    wr32(m, r->a[7] + 4u, d2saved);
    a1 = rd32(m, r->a[7] + 0x0Cu);                   /* the record pointer argument */

    d3 = 0u;                                         /* 0x006100 moveq #$0,d3 */
    d2 = 0u;                                         /* 0x006102 moveq #$0,d2 */

    d0 = rd32(m, r->a[7] + 0x10u);                   /* 0x00610C move.l $10(a7),d0 */
    if ((int32_t)d0 >= 0)                            /* 0x006110 bpl */
        goto L610C;
    d0 += 1u;                                        /* 0x006112 addq.l #1,d0 */
L610C:
    d0 = (uint32_t)((int32_t)d0 >> 1);               /* 0x006114 asr.l #1 */
    d0 -= 1u;                                        /* 0x006116 subq.l #1 */
    while ((int32_t)d2 < (int32_t)d0) {              /* 0x006118 cmp.l / blt */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 +
                     rd16(m, a1 + 2u * d2)));        /* 0x006106 add.w (a1,d2.l*2),d3 */
        d2 += 1u;                                    /* 0x00610A */
    }

    a0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;   /* 0x00611C movea.w d3,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + 2u * d2); /* 0x00611E adda.w */
    d1 = a0;                                         /* 0x006122 move.l a0,d1 */
    d0 = 0u;                                         /* 0x006124 moveq #$0,d0 */
    d0 = d1 & 0xFFFFu;                               /* 0x006126 move.w d1,d0 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;   /* 0x006128 move.w d3,d1 */
    d1 = (uint32_t)(0u - d1);                        /* 0x00612A ext.l / 0x00612C neg.l */
    wr16(m, a1 + 2u * d2, (uint16_t)d1);             /* 0x00612E move.w d1,(a1,d2.l*2) */

    r->d[2] = rd32(m, r->a[7] + 4u);                 /* 0x006132 move.l (a7)+,d2 */
    r->d[3] = rd32(m, r->a[7] + 0u);                 /* 0x006134 move.l (a7)+,d3 */
    r->a[7] = sp + 4u;                               /* 0x006136 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
}

int Ea_0064D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = 0x004001F0u;                 /* 0x0064D4 movea.l #$4001f0,a0 */
    const uint32_t a1 = 0x001744A8u;                 /* 0x0064DA movea.l #$1744a8,a1 */
    uint32_t d0 = r->d[0];

    r->a[0] = a0;
    r->a[1] = a1;

    wr8(m, a0 + 0x12u, rd8(m, 0x00174544u));         /* 0x0064E0 */
    wr8(m, a0 + 0x13u, rd8(m, 0x00174545u));         /* 0x0064E8 */

    /* 0x0064F0..0x00654A: +0x14 and +0x16 nibble by nibble (identity). */
    wr8(m, a0 + 0x14u, rd8(m, a1 + 0x14u));
    wr8(m, a0 + 0x15u, rd8(m, a1 + 0x15u));
    wr8(m, a0 + 0x16u, rd8(m, a1 + 0x16u));
    wr8(m, a0 + 0x17u, rd8(m, a1 + 0x17u));

    /* 0x006550..0x0065A4: the two flags at +0x18 go through
     * btst/sne/neg/bfins (sne sets 0xFF for a set bit, neg fits it to 0/1,
     * so the value is copied), and the rest of +0x18/+0x19 is copied. */
    d0 = set_word(d0, (uint16_t)(((uint16_t)rd8(m, a1 + 0x18u) << 8) |
                      (uint16_t)rd8(m, a1 + 0x19u)));
    wr16(m, a0 + 0x18u, (uint16_t)d0);               /* 0x00655C..0x0065A4 */
    r->d[0] = d0;

    wr16(m, a0 + 0x1Au, rd16(m, a1 + 0x1Au));        /* 0x0065AA */
    wr16(m, a0 + 0x1Cu, rd16(m, a1 + 0x1Cu));        /* 0x0065B0 */

    push_long(m, r, 0x00000020u);                    /* 0x0065B6 pea.l $20.w */
    push_long(m, r, a0);                             /* 0x0065BA move.l a0,-(a7) */
    push_long(m, r, 0x0065C0u);                      /* 0x0065BC jsr $60f8(pc) */
    h_0060F8(m, r);
    r->a[7] += 8u;                                   /* 0x0065C0 addq.l #$8,a7 */
    r->a[7] += 4u;                                   /* 0x0065C2 rts */
    return 0;
}
