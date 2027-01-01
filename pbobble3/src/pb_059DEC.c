/* ROM 0x059DEC: draw 6 RLE tilemap strips (mid-push entry after 0x059DCE..0x059DEB) into 0x610000..0x610728 via Pb_005430, set D7=0x1F and A5-0x44E=0x13B83A. */
#include "pb_auto.h"

int Pb_059DEC(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t vram;
        uint32_t ret_pc;
    } k_strips[5] = {
        { 0x00610028u, 0x00059E18u }, /* 0x059DFC..0x059E1B */
        { 0x00610380u, 0x00059E38u }, /* 0x059E1C..0x059E3B */
        { 0x006103A8u, 0x00059E58u }, /* 0x059E3C..0x059E5B */
        { 0x00610700u, 0x00059E78u }, /* 0x059E5C..0x059E7B */
        { 0x00610728u, 0x00059E98u }  /* 0x059E7C..0x059E9B */
    };
    int rc;

    push_long(m, r, 0x0016BDA2u);                   /* 0x059DEC move.l #$16bda2, -(a7) */
    push_long(m, r, 0x00059DF8u);                   /* 0x059DF2 jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x059DF8 lea.l $10(a7), a7 */

    for (uint32_t i = 0u; i < 5u; i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0020u);                   /* move.w #$20, -(a7) */
        push_long(m, r, k_strips[i].vram);          /* pea.l vram.l */
        push_long(m, r, 0x0016BDA2u);               /* move.l #$16bda2, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x059E9C move.w #$1f, d7 */
    wr32(m, r->a[5] - 0x044Eu, 0x0013B83Au);        /* 0x059EA0 move.l #$13b83a, -$44e(a5) */
    r->a[7] += 4u;                                  /* 0x059EA8 rts */
    return 0;
}
