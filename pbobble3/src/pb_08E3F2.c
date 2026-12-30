/* ROM 0x08E3F2: spawn a particle/bullet object (0x08EC40) via Pb_08A49C, clear A5-0x3EE, and set A5-0x3DA = 0x08E41E. */
#include "pb_auto.h"

int Pb_08E3F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], 0xFFC8u);           /* 0x08E3F2 move.w #$ffc8, d0 */
    r->d[1] = set_word(r->d[1], 0xFFC8u);           /* 0x08E3F6 move.w #$ffc8, d1 */
    r->d[2] = set_word(r->d[2], 0x0020u);           /* 0x08E3FA move.w #$20, d2 */
    r->d[3] = set_word(r->d[3], 0x01A1u);           /* 0x08E3FE move.w #$1a1, d3 */
    push_long(m, r, 0x0008EC40u);                   /* 0x08E402 move.l #$8ec40, -(a7) */
    push_long(m, r, 0x0008E40Eu);                   /* 0x08E408 jsr $8a49c.l */
    if (Pb_08A49C(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x08E40E addq.w #$4, a7 */
    wr8(m, a5 - 0x03EEu, 0u);                       /* 0x08E410 sf.b -$3ee(a5) */
    wr32(m, a5 - 0x03DAu, 0x0008E41Eu);             /* 0x08E414 move.l #$8e41e, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E41C rts */
    return 0;
}
