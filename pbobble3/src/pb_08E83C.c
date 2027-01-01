/* ROM 0x08E83C: decrement object timer word A4+0x28; while non-negative, re-arm
 * state pointer (A6) to 0x08E83C, otherwise play sound 0xB0 via Pb_003C72,
 * reset timer to 0x1D, and advance state pointer (A6) to 0x08E85E. */
#include "pb_auto.h"

int Pb_08E83C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x28u) - 1u); /* 0x08E83C subq.w #$1, $28(a4) */

    wr16(m, a4 + 0x28u, timer);
    if ((int16_t)timer >= 0) {                      /* 0x08E840 bpl.b $8e834 */
        wr32(m, r->a[6], 0x0008E83Cu);              /* 0x08E834 move.l #$8e83c, (a6) */
        r->a[7] += 4u;                              /* 0x08E83A rts */
        return 0;
    }

    /* 0x08E842..0x08E85C (no capture reaches it yet, not counted; existing repo capture not overwritten) */
    push_word(m, r, 0x00B0u);                       /* 0x08E842 move.w #$b0, -(a7) */
    push_long(m, r, 0x0008E84Cu);                   /* 0x08E846 jsr $3c72.l */
    if (Pb_003C72(m, r) != 0)
        return -1;
    r->a[7] += 2u;                                  /* 0x08E84C lea.l $2(a7), a7 */
    wr16(m, a4 + 0x28u, 0x001Du);                   /* 0x08E850 move.w #$1d, $28(a4) */
    wr32(m, r->a[6], 0x0008E85Eu);                  /* 0x08E856 move.l #$8e85e, (a6) */
    r->a[7] += 4u;                                  /* 0x08E85C rts */
    return 0;
}
