/* ROM 0x09C6F8: draw RLE tilemap 0x0247EA to 0x610000 via 0x0053A0, init D7=0x1F and state 0x09C726. */
#include "pb_auto.h"

int Pb_09C6F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_word(m, r, 0x0000u);                      /* 0x09C6F8 clr.w -(a7) */
    push_word(m, r, 0x0000u);                      /* 0x09C6FA clr.w -(a7) */
    push_word(m, r, 0x0000u);                      /* 0x09C6FC clr.w -(a7) */
    push_word(m, r, 0x0020u);                      /* 0x09C6FE move.w #$20, -(a7) */
    push_long(m, r, 0x00610000u);                  /* 0x09C702 pea.l $610000.l */
    push_long(m, r, 0x000247EAu);                  /* 0x09C708 move.l #$247ea, -(a7) */
    push_long(m, r, 0x0009C714u);                  /* 0x09C70E jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                /* 0x09C714 lea.l $10(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x001Fu);          /* 0x09C718 move.w #$1f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0009C726u);            /* 0x09C71C move.l #$9c726, -$3da(a5) */
    r->a[7] += 4u;                                 /* 0x09C724 rts */
    return 0;
}
