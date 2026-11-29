/* ROM 0x0063AC: install the 5 identification bytes of the EEPROM header copy
 * at 0x1744A8 plus the board byte at ROM 0x1FFFFE into the settings block at
 * 0x4001F0, then recompute the block's 0x20-byte checksum (0x0060F8). */
#include "ea_auto.h"

/* 0x0060F8: checksum the block at arg1 (frame 4(SP) = block, 8(SP) = byte
 * count). Sums words 0..(n/2-2), adds the last word and negates the total into
 * the last word, so the block sums to zero; D0 = zero-extended checksum. */
static void sub_60f8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a1;

    r->a[7] = sp0 - 8u;                                  /* 0x0060F8 movem.l d3 */
    wr32(m, r->a[7], d2);                                /* 0x0060FA movem.l d2 */
    wr32(m, r->a[7] + 4u, d3);

    a1 = rd32(m, sp0 + 4u);                              /* 0x0060FC movea.l $c(a7),a1 */
    d3 = 0u;                                             /* 0x006100 moveq #0,d3 */
    d2 = 0u;                                             /* 0x006102 moveq #0,d2 */
    d0 = rd32(m, sp0 + 8u);                              /* 0x00610C move.l $10(a7),d0 */
    if ((int32_t)d0 < 0)                                 /* 0x006110 bpl */
        d0 += 1u;
    d0 = (uint32_t)((int32_t)d0 >> 1);                   /* 0x006114 asr.l #1 */
    d0 -= 1u;                                            /* 0x006116 subq.l #1 */
    while ((int32_t)d2 < (int32_t)d0) {                  /* 0x006118/0x00611A blt */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a1 + d2 * 2u))); /* 0x006106 */
        d2 += 1u;                                        /* 0x00610A */
    }
    a0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;       /* 0x00611C movea.w d3,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + d2 * 2u); /* 0x00611E adda.w */
    d1 = a0;                                             /* 0x006122 move.l a0,d1 */
    d0 = set_word(0u, (uint16_t)d1);                     /* 0x006124/0x006126 */
    d1 = set_word(d1, (uint16_t)d3);                     /* 0x006128 move.w d3,d1 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;       /* 0x00612A ext.l */
    d1 = (uint32_t)(-(int32_t)d1);                       /* 0x00612C neg.l */
    wr16(m, a1 + d2 * 2u, (uint16_t)d1);                 /* 0x00612E */

    d2 = rd32(m, r->a[7]);                               /* 0x006132 movem.l (a7)+ */
    d3 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp0 + 4u;                                  /* 0x006136 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
}

int Ea_0063AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x4001F0u;                             /* 0x0063AC movea.l #$4001f0,a0 */
    uint32_t a1 = 0x1744A8u;                             /* 0x0063B2 movea.l #$1744a8,a1 */
    uint32_t d0 = r->d[0];

    wr8(m, a0 + 0u, rd8(m, a1 + 0u));                    /* 0x0063B8 move.b (a1),(a0) */
    wr8(m, a0 + 1u, rd8(m, a1 + 1u));                    /* 0x0063BA */
    wr8(m, a0 + 2u, rd8(m, a1 + 2u));                    /* 0x0063C0 */
    wr8(m, a0 + 3u, rd8(m, a1 + 3u));                    /* 0x0063C6 */
    wr8(m, a0 + 4u, rd8(m, a1 + 4u));                    /* 0x0063CC */

    d0 = set_word(d0, rd16(m, 0x1FFFFEu));               /* 0x0063D2 move.w $1ffffe.l,d0 */
    wr8(m, a0 + 5u, (uint8_t)d0);                        /* 0x0063D8 move.b d0,$5(a0) */

    /* 0x0063DC pea.l $20.w ; 0x0063E0 move.l a0,-(a7) ; 0x0063E2 jsr $60f8(pc) */
    push_long(m, r, 0x20u);
    push_long(m, r, a0);
    push_long(m, r, 0x0063E6u);
    sub_60f8(m, r);
    r->a[7] += 8u;                                       /* 0x0063E6 addq.l #8,a7 */

    /* D0 is left as 0x0060F8 returns it; the byte above was its only use. */
    r->a[7] += 4u;                                       /* 0x0063E8 rts */
    return 0;
}
