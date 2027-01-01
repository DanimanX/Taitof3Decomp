/* ROM 0x052E00: UNVERIFIED (unreferenced in unver_ok.tsv; 0x052E00 is mid-instruction of 0x052DFE move.w #$7, d2 in routine 0x052DE8..0x052E84): select palette/color indices A5+0x2FB0/A5+0x2FB2 from 0x41F848/0x41F849 via table 0x052E86. */
#include "pb_auto.h"

int Pb_052E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d7 = 0u;
    uint16_t d0w, d1w, d2w, d7w;

    /* 0x052E00-0x052E13: misaligned view of 0x052DFE..0x052E13 */
    wr16(m, a5 - 0x0464u, rd16(m, a5 + 0x2FA4u));  /* 0x052DE8 move.w $2fa4(a5), -$464(a5) */
    wr16(m, a5 + 0x2FAEu, 0x0007u);                 /* 0x052DEE move.w #$7, $2fae(a5) */
    a0 = 0x00052E86u;                               /* 0x052DF4 lea.l $52e86(pc), a0 */
    r->a[0] = a0;
    r->d[7] = 0u;                                   /* 0x052DF8 moveq #$0, d7 */
    d1w = 0x0000u;                                  /* 0x052DFA move.w #$0, d1 */
    d2w = 0x0007u;                                  /* 0x052DFE move.w #$7, d2 (0x052E00 is the #7 word) */

    d0w = rd16(m, a5 + 0x2FA4u);                    /* 0x052E02 move.w $2fa4(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if ((d0w & 0x0001u) != 0u &&                    /* 0x052E06..0x052E0A btst.b #$0, d0 ; beq.w $52e32 */
        (rd8(m, a5 + 0x2FB6u) & 0x01u) == 0u) {     /* 0x052E0E..0x052E14 btst.b #$0, $2fb6(a5) ; bne.w $52e32 */
        d7 = (d7 & 0xFFFFFF00u) | rd8(m, 0x0041F848u); /* 0x052E18 move.b $41f848.l, d7 */
        d7w = (uint16_t)((uint16_t)d7 << 1);        /* 0x052E1E lsl.w #$1, d7 */
        d7 = set_word(d7, d7w);
        d1w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d7w); /* 0x052E20 move.w (a0, d7.w), d1 */
        if ((rd8(m, a5 + 0x2FB4u) & 0x01u) != 0u) { /* 0x052E24..0x052E2A btst.b #$0, $2fb4(a5) ; beq.b $52e32 */
            wr8(m, a5 - 0x0463u, (uint8_t)(rd8(m, a5 - 0x0463u) & ~0x01u)); /* 0x052E2C bclr.b #$0, -$463(a5) */
        }
    }

    if ((d0w & 0x0002u) != 0u &&                    /* 0x052E32..0x052E36 btst.b #$1, d0 ; beq.w $52e5e */
        (rd8(m, a5 + 0x2FB6u) & 0x02u) == 0u) {     /* 0x052E3A..0x052E40 btst.b #$1, $2fb6(a5) ; bne.w $52e5e */
        d7 = (d7 & 0xFFFFFF00u) | rd8(m, 0x0041F849u); /* 0x052E44 move.b $41f849.l, d7 */
        d7w = (uint16_t)((uint16_t)d7 << 1);        /* 0x052E4A lsl.w #$1, d7 */
        d7 = set_word(d7, d7w);
        d2w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d7w); /* 0x052E4C move.w (a0, d7.w), d2 */
        if ((rd8(m, a5 + 0x2FB4u) & 0x02u) != 0u) { /* 0x052E50..0x052E56 btst.b #$1, $2fb4(a5) ; beq.b $52e5e */
            wr8(m, a5 - 0x0463u, (uint8_t)(rd8(m, a5 - 0x0463u) & ~0x02u)); /* 0x052E58 bclr.b #$1, -$463(a5) */
        }
    }

    r->d[7] = d7;
    if (d2w == d1w) {                               /* 0x052E5E..0x052E60 cmp.w d1, d2 ; bne.b $52e74 */
        if ((rd8(m, a5 + 0x2FB6u) & 0x01u) != 0u) { /* 0x052E62..0x052E68 btst.b #$0, $2fb6(a5) ; beq.w $52e72 */
            d1w = (uint16_t)(d1w - 1u);             /* 0x052E6C subq.w #$1, d1 */
            /* 0x052E6E bra.w $52e74 */
        } else {
            d2w = (uint16_t)(d2w + 1u);             /* 0x052E72 addq.w #$1, d2 */
        }
    }

    d1w &= 0x0007u;                                 /* 0x052E74 andi.w #$7, d1 */
    d2w &= 0x0007u;                                 /* 0x052E78 andi.w #$7, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    wr16(m, a5 + 0x2FB0u, d1w);                     /* 0x052E7C move.w d1, $2fb0(a5) */
    wr16(m, a5 + 0x2FB2u, d2w);                     /* 0x052E80 move.w d2, $2fb2(a5) */
    r->a[7] += 4u;                                  /* 0x052E84 rts */
    return 0;
}
