/* ROM 0x08E7DE: register palette fade entries (0x1AE with 6 bytes of pre-pushed stack args, plus 0x1AF) via Pb_002FC8. */
#include "pb_auto.h"

int Pb_08E7DE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0008F458u);                   /* 0x08E7DE move.l #$8f458, -(a7) */
    push_long(m, r, 0x00083DF4u);                   /* 0x08E7E4 move.l #$83df4, -(a7) */
    push_long(m, r, 0x0008E7F0u);                   /* 0x08E7EA jsr $2fc8.l */
    if ((rc = Pb_002FC8(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x08E7F0 lea.l $e(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x08E7F4 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x08E7F8 move.w #$5, -(a7) */
    push_word(m, r, 0x01AFu);                       /* 0x08E7FC move.w #$1af, -(a7) */
    push_long(m, r, 0x0008F498u);                   /* 0x08E800 move.l #$8f498, -(a7) */
    push_long(m, r, 0x00083974u);                   /* 0x08E806 move.l #$83974, -(a7) */
    push_long(m, r, 0x0008E812u);                   /* 0x08E80C jsr $2fc8.l */
    if ((rc = Pb_002FC8(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x08E812 lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x08E816 rts */
    return 0;
}
