/* ROM 0x08CE4C: draw RLE tilemap descriptor at A0 onto tilemap layer 0
 * (0x610000 + col*4 + row*0x80) via Pb_0053A0 and clear bit 0 of D3. */
#include "pb_auto.h"

int Pb_08CE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t col = rd16(m, a0 + 6u);                /* 0x08CE4C move.w $6(a0), d0 */
    uint16_t row = rd16(m, a0 + 8u);                /* 0x08CE50 move.w $8(a0), d1 */
    uint16_t attr = (uint16_t)((rd16(m, a0 + 0xCu) | rd16(m, a0 + 0xAu)) ^ (uint16_t)r->d[4]); /* 0x08CE54..0x08CE5C */
    uint32_t d0 = set_word(r->d[0], col);
    uint32_t d1 = set_word(r->d[1], row);
    uint32_t d2 = set_word(r->d[2], attr);
    uint32_t dst;
    int rc;

    r->a[7] = sp - 8u;                              /* 0x08CE5E movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);

    push_word(m, r, rd16(m, a0 + 0x12u));           /* 0x08CE62 move.w $12(a0), -(a7) */
    push_word(m, r, rd16(m, a0 + 0x10u));           /* 0x08CE66 move.w $10(a0), -(a7) */
    push_word(m, r, rd16(m, a0 + 0x0Eu));           /* 0x08CE6A move.w $e(a0), -(a7) */
    push_word(m, r, attr);                          /* 0x08CE6E move.w d2, -(a7) */

    dst = 0x00610000u + (uint32_t)(int32_t)(int16_t)(((int16_t)col << 2) + ((int16_t)row << 7)); /* 0x08CE70..0x08CE78 */
    push_long(m, r, dst);                           /* 0x08CE7E move.l d0, -(a7) */
    push_long(m, r, rd32(m, a0));                   /* 0x08CE80 move.l (a0), -(a7) */

    r->d[0] = dst;
    r->d[1] = set_word(d1, (uint16_t)(row << 7));
    r->d[2] = d2;
    push_long(m, r, 0x08CE88u);                     /* 0x08CE82 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 16u;                                 /* 0x08CE88 lea.l $10(a7), a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08CE8C movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[3] &= ~0x00000001u;                        /* 0x08CE90 bclr.b #$0, d3 */
    r->a[7] = sp + 4u;                              /* 0x08CE94 rts */
    return 0;
}
