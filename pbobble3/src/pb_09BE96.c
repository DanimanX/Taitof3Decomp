/* ROM 0x09BE96: initialize background tilemap via Pb_08CDAA, draw 6 RLE tilemap blocks from $24A30 into $610000..$610728 via Pb_0053A0, set D7=0x1F, and advance state pointer A5-0x3DA to $9BF72. */
#include "pb_auto.h"

int Pb_09BE96(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t dst;
        uint32_t ret_pc;
    } k_strips[6] = {
        { 0x00610000u, 0x0009BEC0u }, /* 0x09BEA4..0x09BEC0 */
        { 0x00610028u, 0x0009BEE0u }, /* 0x09BEC4..0x09BEE0 */
        { 0x00610380u, 0x0009BF00u }, /* 0x09BEE4..0x09BF00 */
        { 0x006103A8u, 0x0009BF20u }, /* 0x09BF04..0x09BF20 */
        { 0x00610700u, 0x0009BF40u }, /* 0x09BF24..0x09BF40 */
        { 0x00610728u, 0x0009BF60u }  /* 0x09BF44..0x09BF60 */
    };
    int rc;

    r->d[0] = set_word(r->d[0], 0x0006u);           /* 0x09BE96 move.w #$6, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);           /* 0x09BE9A move.w #$3, d1 */
    push_long(m, r, 0x0009BEA4u);                   /* 0x09BE9E jsr $8cdaa.l */
    if ((rc = Pb_08CDAA(m, r)) < 0) {
        return rc;
    }

    for (uint32_t i = 0u; i < 6u; i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0020u);                   /* move.w #$20, -(a7) */
        push_long(m, r, k_strips[i].dst);           /* pea.l dst.l */
        push_long(m, r, 0x00024A30u);               /* move.l #$24a30, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $53a0.l */
        if ((rc = Pb_0053A0(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x09BF64 move.w #$1f, d7 */
    wr32(m, r->a[5] - 0x03DAu, 0x0009BF72u);        /* 0x09BF68 move.l #$9bf72, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09BF70 rts */
    return 0;
}
