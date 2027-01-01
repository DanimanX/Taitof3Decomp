/* ROM 0x09F49C: draw background layout (8, 3) via Pb_08CDAA and RLE tilemap 0x000247EA to 0x00610000 via Pb_0053A0, set D7=0x1F and state -$3DA(A5) to 09F4D8. */
#include "pb_auto.h"

int Pb_09F49C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = set_word(r->d[0], 0x0008u);           /* 0x09F49C move.w #$8, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);           /* 0x09F4A0 move.w #$3, d1 */
    push_long(m, r, 0x0009F4AAu);                   /* 0x09F4A4 jsr $8cdaa.l */
    if ((rc = Pb_08CDAA(m, r)) < 0) {
        return rc;
    }

    push_word(m, r, 0u);                            /* 0x09F4AA clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x09F4AC clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x09F4AE clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x09F4B0 move.w #$20, -(a7) */
    push_long(m, r, 0x00610000u);                   /* 0x09F4B4 pea.l $610000.l */
    push_long(m, r, 0x000247EAu);                   /* 0x09F4BA move.l #$247ea, -(a7) */
    push_long(m, r, 0x0009F4C6u);                   /* 0x09F4C0 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09F4C6 lea.l $10(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x09F4CA move.w #$1f, d7 */
    wr32(m, r->a[5] - 0x03DAu, 0x0009F4D8u);        /* 0x09F4CE move.l #$9f4d8, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09F4D6 rts */
    return 0;
}
