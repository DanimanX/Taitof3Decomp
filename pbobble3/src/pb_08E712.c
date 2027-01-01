/* ROM 0x08E712: register palette fade entries (0x1A8 with 6 bytes of pre-pushed stack args, plus 0x1A9..0x1AF) via Pb_002FC8. */
#include "pb_auto.h"

typedef struct {
    uint32_t ret_pc;
    uint16_t id;
    uint32_t arg1;
    uint32_t arg2;
} reg_entry_08e712_t;

int Pb_08E712(const f3mem_t *m, f3regs_t *r)
{
    static const reg_entry_08e712_t entries[] = {
        { 0x0008E746u, 0x01A9u, 0x0008F318u, 0x00084334u }, /* 0x08E728..0x08E746 */
        { 0x0008E768u, 0x01AAu, 0x0008F358u, 0x000838B4u }, /* 0x08E74A..0x08E768 */
        { 0x0008E78Au, 0x01ABu, 0x0008F398u, 0x000837B4u }, /* 0x08E76C..0x08E78A */
        { 0x0008E7ACu, 0x01ADu, 0x0008F3D8u, 0x00083534u }, /* 0x08E78E..0x08E7AC */
        { 0x0008E7CEu, 0x01ACu, 0x0008F418u, 0x00083AB4u }, /* 0x08E7B0..0x08E7CE */
        { 0x0008E7F0u, 0x01AEu, 0x0008F458u, 0x00083DF4u }, /* 0x08E7D2..0x08E7F0 */
        { 0x0008E812u, 0x01AFu, 0x0008F498u, 0x00083974u }, /* 0x08E7F4..0x08E812 */
    };
    unsigned i;
    int rc;

    push_long(m, r, 0x0008F2D8u);                   /* 0x08E712 move.l #$8f2d8, -(a7) */
    push_long(m, r, 0x0008B11Cu);                   /* 0x08E718 move.l #$8b11c, -(a7) */
    push_long(m, r, 0x0008E724u);                   /* 0x08E71E jsr $2fc8.l */
    if ((rc = Pb_002FC8(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x08E724 lea.l $e(a7), a7 */

    for (i = 0u; i < 7u; i++) {
        push_word(m, r, 0x0010u);                   /* move.w #$10, -(a7) */
        push_word(m, r, 0x0005u);                   /* move.w #$5, -(a7) */
        push_word(m, r, entries[i].id);             /* move.w #id, -(a7) */
        push_long(m, r, entries[i].arg1);           /* move.l #arg1, -(a7) */
        push_long(m, r, entries[i].arg2);           /* move.l #arg2, -(a7) */
        push_long(m, r, entries[i].ret_pc);         /* jsr $2fc8.l */
        if ((rc = Pb_002FC8(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 14u;                             /* lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x08E816 rts */
    return 0;
}
