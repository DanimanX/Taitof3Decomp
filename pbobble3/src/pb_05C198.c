/* ROM 0x05C198: draw 3 RLE tilemap strips (mid-push entry after 0x05C188..0x05C197) into 0x610000, 0x611000, 0x612000 via Pb_005430, set D7=0x1F and A5-0x44E=0x13DB86. */
#include "pb_auto.h"

int Pb_05C198(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t width;
        uint32_t vram;
        uint32_t src;
        uint32_t ret_pc;
    } k_strips[2] = {
        { 0x01A0u, 0x00611000u, 0x0016B874u, 0x0005C1C4u }, /* 0x05C1A8..0x05C1C7 */
        { 0x0024u, 0x00612000u, 0x0016F272u, 0x0005C1E4u }  /* 0x05C1C8..0x05C1E7 */
    };
    int rc;

    push_long(m, r, 0x0016B6C2u);                   /* 0x05C198 move.l #$16b6c2, -(a7) */
    push_long(m, r, 0x0005C1A4u);                   /* 0x05C19E jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x05C1A4 lea.l $10(a7), a7 */

    for (uint32_t i = 0u; i < 2u; i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, k_strips[i].width);         /* move.w #width, -(a7) */
        push_long(m, r, k_strips[i].vram);          /* pea.l vram.l */
        push_long(m, r, k_strips[i].src);           /* move.l #src, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x05C1E8 move.w #$1f, d7 */
    wr32(m, r->a[5] - 0x044Eu, 0x0013DB86u);        /* 0x05C1EC move.l #$13db86, -$44e(a5) */
    r->a[7] += 4u;                                  /* 0x05C1F4 rts */
    return 0;
}
