/* ROM 0x08E85E: decrement timer at A4+0x28; re-arm at 0x08E85E while >= 0, else play sound 0xB1 and clear task pointer at (A6). */
#include "pb_auto.h"

int Pb_08E85E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a4 + 0x28u) - 1u); /* 0x08E85E subq.w #$1, $28(a4) */

    wr16(m, a4 + 0x28u, t);
    if ((int16_t)t >= 0) {                              /* 0x08E862 bpl.b $8e856 */
        wr32(m, a6, 0x0008E85Eu);                       /* 0x08E856 move.l #$8e85e, (a6) */
        r->a[7] += 4u;                                  /* 0x08E85C rts */
        return 0;
    }

    push_word(m, r, 0x00B1u);                           /* 0x08E864 move.w #$b1, -(a7) */
    push_long(m, r, 0x0008E86Eu);                       /* 0x08E868 jsr $3c72.l */
    if (Pb_003C72(m, r) != 0) {
        return -1;
    }
    r->a[7] += 2u;                                      /* 0x08E86E lea.l $2(a7), a7 */
    wr32(m, a6, 0u);                                    /* 0x08E872 clr.l (a6) */
    r->a[7] += 4u;                                      /* 0x08E874 rts */
    return 0;
}
