/* ROM 0x132902: XOR-descramble a rectangular block of longs from (A0)+ into a
 * layout-dependent destination: the two dimension words at A0 pick the row and
 * column counts, the top two bits of the long argument at A6+0x14 select one of
 * four inline geometry handlers (table at 0x13295A) that set the column stride
 * D2, the row stride D3 and pre-bias A1, and bits 8:0 of the word at A6+0x12
 * are inserted into the XOR mask D5 before the copy.
 *
 *   132902  link.w a6,#0 ; movem.l d0-d7/a0-a2,-(SP)
 *   13290A  A0 = arg1 (source), A1 = arg2 (dest), D6 = word arg4, D5 = long arg5
 *   13291A  D0 = (A0)+ ; D1 = (A0)+ ; subq.w #1 both
 *   132922  clr.w D5 ; D4 = D5{0:2} (top two bits) ; handler = tbl[D4]
 *   132930  jsr (handler) -> sets D2/D3 and biases A1
 *   132932  D5{7:9} = D6{8:0}
 *   132936  A2 = (int16) word arg3 ; D7 = A2 ; D4 = D1
 *   13293E  copy loop: D6 = (A0)+ ; D6 ^= D5 ; (A1,D7.w) = D6 ; D7 += D2.w
 *   13294C  A2 += (int16) D3.w ; next row
 *   132952  movem.l (SP)+,d0-d6/a0-a2 (D7 is NOT restored) ; unlk a6 ; rts */
#include "ea_auto.h"

int Ea_132902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6, a0, a1, a2, fn;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];

    /* 0x132902 link.w a6,#0 : push A6, A6 = new frame base */
    sp -= 4u;
    wr32(m, sp, r->a[6]);
    a6 = sp;

    /* 0x132906 movem.l d0-d7/a0-a2,-(a7) : 11 longs, D0 lowest, A2 highest */
    sp -= 44u;
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, d1);
    wr32(m, sp + 8u, d2);
    wr32(m, sp + 12u, d3);
    wr32(m, sp + 16u, d4);
    wr32(m, sp + 20u, d5);
    wr32(m, sp + 24u, d6);
    wr32(m, sp + 28u, d7);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);

    /* 0x13290A: source, destination, arg words/long from the caller's frame */
    a0 = rd32(m, a6 + 0x08u);
    a1 = rd32(m, a6 + 0x0Cu);
    d6 = set_word(d6, rd16(m, a6 + 0x12u));        /* 0x132912 move.w 0x12(a6),d6 */
    d5 = rd32(m, a6 + 0x14u);                      /* 0x132916 move.l 0x14(a6),d5 */

    /* 0x13291A: two dimension words, minus one each (dbra counts) */
    d0 = set_word(d0, rd16(m, a0));
    a0 += 2u;
    d1 = set_word(d1, rd16(m, a0));
    a0 += 2u;
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) - 1u));   /* 0x13291E subq.w #1,d0 */
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - 1u));   /* 0x132920 subq.w #1,d1 */

    /* 0x132922 clr.w d5 ; 0x132924 bfextu d5{0:2},d4 (offset from bit 31) */
    d5 &= 0xFFFF0000u;
    d4 = (d5 >> 30) & 3u;

    /* 0x132928 lea.l 0x13295A(pc),a2 ; 0x13292C movea.l (a2,d4.w*4),a2 */
    a2 = 0x0013295Au;
    fn = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)(d4 & 0xFFFFu) * 4));

    /* 0x132930 jsr (a2) : pushes the return address, the handler's rts pops it */
    sp -= 4u;
    wr32(m, sp, 0x00132932u);
    switch (fn) {
    case 0x0013296Au:                              /* 0x13296A: 4-byte cols, 0x100 rows */
        d2 = set_word(d2, 4u);
        d3 = set_word(d3, 0x0100u);
        break;
    case 0x00132974u:                              /* 0x132974: -4 cols, 0x100 rows, A1 bias */
        d2 = set_word(d2, 0xFFFCu);
        d3 = set_word(d3, 0x0100u);
        a1 += (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 4);
        break;
    case 0x00132982u:                              /* 0x132982: 4-byte cols, -0x100 rows */
        d2 = set_word(d2, 4u);
        d3 = set_word(d3, 0xFF00u);
        d4 = set_word(d4, (uint16_t)((d0 & 0xFFFFu) << 7));
        a1 += (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu);
        break;
    case 0x00132992u:                              /* 0x132992: both biases */
        d2 = set_word(d2, 0xFFFCu);
        d3 = set_word(d3, 0xFF00u);
        a1 += (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 4);
        d4 = set_word(d4, (uint16_t)((d0 & 0xFFFFu) << 7));
        a1 += (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu);
        break;
    default:
        return -1;                                 /* target not translated */
    }
    sp += 4u;

    /* 0x132932 bfins d6,d5{7:9}: D5 bits 24..16 = D6 bits 8..0 */
    d5 = (d5 & ~0x01FF0000u) | ((d6 & 0x01FFu) << 16);

    /* 0x132936 movea.w 0x10(a6),a2 : sign-extended word, row offset in D7 */
    a2 = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x10u);

    for (;;) {
        /* 0x13293A move.w a2,d7 ; 0x13293C move.w d1,d4 */
        d7 = set_word(d7, (uint16_t)(a2 & 0xFFFFu));
        d4 = set_word(d4, (uint16_t)(d1 & 0xFFFFu));

        for (;;) {
            d6 = rd32(m, a0);                      /* 0x13293E move.l (a0)+,d6 */
            a0 += 4u;
            d6 ^= d5;                              /* 0x132940 eor.l d5,d6 */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d7 & 0xFFFFu), d6); /* 0x132942 */
            d7 = set_word(d7, (uint16_t)((d7 & 0xFFFFu) + (d2 & 0xFFFFu))); /* 0x132946 */
            d4 = set_word(d4, (uint16_t)((d4 & 0xFFFFu) - 1u));            /* 0x132948 dbra */
            if ((d4 & 0xFFFFu) == 0xFFFFu)
                break;
        }

        /* 0x13294C adda.w d3,a2 : next row, word source is sign-extended */
        a2 += (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu);
        /* 0x13294E dbra d0 */
        d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) - 1u));
        if ((d0 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    /* 0x132952 movem.l (a7)+,d0-d6/a0-a2 : 10 longs, D7 is not in the mask */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = d7;
    r->a[0] = rd32(m, sp + 28u);
    r->a[1] = rd32(m, sp + 32u);
    r->a[2] = rd32(m, sp + 36u);
    sp += 40u;

    /* 0x132956 unlk a6 */
    sp = a6;
    r->a[6] = rd32(m, sp);
    sp += 4u;

    /* 0x132958 rts : pops the caller's return address */
    r->a[7] = sp + 4u;
    return 0;
}
