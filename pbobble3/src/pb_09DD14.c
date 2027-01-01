/* ROM 0x09DD14: enqueue two sprite entries (0x017C96 at (0xA0, 0x70) and 0x017CE8 at (0x120, 0xA0)) via Pb_08A5E2. */
#include "pb_auto.h"

int Pb_09DD14(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0004u);                       /* 0x09DD14 move.w #$4, -(a7) */
    push_word(m, r, 0x01D1u);                       /* 0x09DD18 move.w #$1d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DD1C move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DD20 move.w #$0, -(a7) */
    push_word(m, r, 0x0070u);                       /* 0x09DD24 move.w #$70, -(a7) */
    push_word(m, r, 0x00A0u);                       /* 0x09DD28 move.w #$a0, -(a7) */
    push_long(m, r, 0x00017C96u);                   /* 0x09DD2C move.l #$17c96, -(a7) */
    push_long(m, r, 0x0009DD38u);                   /* 0x09DD32 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09DD38 lea.l $10(a7), a7 */

    push_word(m, r, 0x0004u);                       /* 0x09DD3C move.w #$4, -(a7) */
    push_word(m, r, 0x01D1u);                       /* 0x09DD40 move.w #$1d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DD44 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DD48 move.w #$0, -(a7) */
    push_word(m, r, 0x00A0u);                       /* 0x09DD4C move.w #$a0, -(a7) */
    push_word(m, r, 0x0120u);                       /* 0x09DD50 move.w #$120, -(a7) */
    push_long(m, r, 0x00017CE8u);                   /* 0x09DD54 move.l #$17ce8, -(a7) */
    push_long(m, r, 0x0009DD60u);                   /* 0x09DD5A jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09DD60 lea.l $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x09DD64 rts */
    return 0;
}
