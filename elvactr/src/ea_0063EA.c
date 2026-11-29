/* ROM 0x0063EA: seed the 0x20-byte player-motion record at 0x4001F0 from the
 * template at ROM 0x1744A8 (fields +6/+8, the packed +0xA..+0xD block, and the
 * four bytes +0xE..+0x11) and close it with its checksum.
 *
 *   0063EA  A0 = 0x4001F0, A1 = 0x1744A8
 *   0063F6  +6/+8 = the template words
 *   006402  +0xA/+0xC: the three flags at bits 0..2 go through btst/sne/neg
 *           (sne+neg normalise them to 0/1, so the value is copied) and the
 *           remaining fields at bits 3..15 are copied verbatim
 *   006498  when the region word 0x1FFFFE is 3 the +0xC low nibble becomes 2
 *   0064AE  +0xE..+0x11 = the template bytes
 *   0064C6  jsr 0x0060F8 with (record, 0x20): the checksum word at +0x1E
 *   0064D2  rts
 *
 * Unlike 0x0064D4 this entry does not touch +0x12..+0x19, so those record
 * bytes keep their RAM content and still feed the checksum. */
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

int Ea_0063EA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = 0x004001F0u;                 /* 0x0063EA movea.l #$4001f0,a0 */
    const uint32_t a1 = 0x001744A8u;                 /* 0x0063F0 movea.l #$1744a8,a1 */

    r->a[0] = a0;
    r->a[1] = a1;

    wr16(m, a0 + 0x0006u, rd16(m, a1 + 0x0006u));    /* 0x0063F6 */
    wr16(m, a0 + 0x0008u, rd16(m, a1 + 0x0008u));    /* 0x0063FC */

    /* 0x006402..0x006456: +0xA flags filtered through btst/sne/neg and the
     * remaining bit fields copied (net effect: a verbatim word copy). */
    wr16(m, a0 + 0x000Au, rd16(m, a1 + 0x000Au));

    /* 0x006468..0x006492: the four nibbles of +0xC (verbatim), then the
     * 0x1FFFFE == 3 override. */
    {
        uint16_t w = rd16(m, a1 + 0x000Cu);

        if (rd16(m, 0x001FFFFEu) == 3u)              /* 0x006498 bne.b $64ae */
            w = (uint16_t)((w & 0xFFF0u) | 0x0002u); /* 0x0064A2/0x0064A8 */
        wr16(m, a0 + 0x000Cu, w);
    }

    wr8(m, a0 + 0x0Eu, rd8(m, a1 + 0x0Eu));          /* 0x0064AE */
    wr8(m, a0 + 0x0Fu, rd8(m, a1 + 0x0Fu));          /* 0x0064B4 */
    wr8(m, a0 + 0x10u, rd8(m, a1 + 0x10u));          /* 0x0064BA */
    wr8(m, a0 + 0x11u, rd8(m, a1 + 0x11u));          /* 0x0064C0 */

    push_long(m, r, 0x00000020u);                    /* 0x0064C6 pea.l $20.w */
    push_long(m, r, a0);                             /* 0x0064CA move.l a0,-(a7) */
    push_long(m, r, 0x0064D0u);                      /* 0x0064CC jsr $60f8(pc) */
    h_0060F8(m, r);
    r->a[7] += 8u;                                   /* 0x0064D0 addq.l #$8,a7 */
    r->a[7] += 4u;                                   /* 0x0064D2 rts */
    return 0;
}
