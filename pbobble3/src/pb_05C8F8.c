/* ROM 0x05C8F8: draw 7 RLE tilemap strips into 0x610298 and 0x611000..0x611440 via Pb_005430, set D7=0x1F and A5-0x44E=0x13E366. */
#include "pb_auto.h"

int Pb_05C8F8(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t vram;
        uint32_t ret_pc;
    } k_strips[6] = {
        { 0x00611000u, 0x0005C924u }, /* 0x05C908..0x05C927 */
        { 0x00611020u, 0x0005C944u }, /* 0x05C928..0x05C947 */
        { 0x00611040u, 0x0005C964u }, /* 0x05C948..0x05C967 */
        { 0x00611400u, 0x0005C984u }, /* 0x05C968..0x05C987 */
        { 0x00611420u, 0x0005C9A4u }, /* 0x05C988..0x05C9A7 */
        { 0x00611440u, 0x0005C9C4u }  /* 0x05C9A8..0x05C9C7 */
    };
    int rc;

    push_long(m, r, 0x0016D9ECu);                   /* 0x05C8F8 move.l #$16d9ec, -(a7) */
    push_long(m, r, 0x0005C904u);                   /* 0x05C8FE jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x05C904 lea.l $10(a7), a7 */

    for (uint32_t i = 0u; i < 6u; i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0020u);                   /* move.w #$20, -(a7) */
        push_long(m, r, k_strips[i].vram);          /* pea.l vram.l */
        push_long(m, r, 0x0016DA08u);               /* move.l #$16da08, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x05C9C8 move.w #$1f, d7 */
    wr32(m, r->a[5] - 0x044Eu, 0x0013E366u);        /* 0x05C9CC move.l #$13e366, -$44e(a5) */
    r->a[7] += 4u;                                  /* 0x05C9D4 rts */
    return 0;
}
