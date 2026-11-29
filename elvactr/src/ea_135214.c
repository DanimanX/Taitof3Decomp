/* ROM 0x135214: advance the A5+0x36DA scroll/zoom ramp by 8, and when it
 * reaches 0x80 rebuild the stage backdrop (0x13523E) and switch the A5+0x3626
 * mode to 6 with the A5+0x3628 flag cleared; then refresh the layer window
 * through 0x1366E8. */
#include "ea_auto.h"

int Ea_135214(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x3628u, 0x0001u);                /* 0x135214 move.w #1,$3628(a5) */
    wr16(m, a5 + 0x36DAu,                          /* 0x13521A addq.w #8,$36da(a5) */
         (uint16_t)(rd16(m, a5 + 0x36DAu) + 8u));

    if (rd16(m, a5 + 0x36DAu) == 0x0080u) {        /* 0x13521E cmpi.w #$80 */
        push_long(m, r, 0x0013522Cu);              /* 0x135228 bsr $13523E */
        Ea_13523E(m, r);
        wr16(m, a5 + 0x3626u, 0x0006u);            /* 0x13522C move.w #6,$3626(a5) */
        wr16(m, a5 + 0x3628u, 0x0000u);            /* 0x135232 move.w #0,$3628(a5) */
    }

    push_long(m, r, 0x0013523Cu);                  /* 0x135238 bsr $1366E8 */
    Ea_1366E8(m, r);
    r->a[7] += 4u;                                 /* 0x13523C rts */
    return 0;
}
