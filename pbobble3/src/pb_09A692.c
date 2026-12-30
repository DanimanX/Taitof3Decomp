/* ROM 0x09A692: set flag A5+0x30FE, tick coroutine slots via Pb_08A6C0, and set state handler A5+0x30EC to 0x09A6A6. */
#include "pb_auto.h"

int Pb_09A692(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x30FEu, 0xFFu);                    /* 0x09A692 st.b $30fe(a5) */
    push_long(m, r, 0x0009A69Cu);                   /* 0x09A696 jsr $8a6c0.l */
    if (Pb_08A6C0(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 + 0x30ECu, 0x0009A6A6u);             /* 0x09A69C move.l #$9a6a6, $30ec(a5) */
    r->a[7] += 4u;                                  /* 0x09A6A4 rts */
    return 0;
}
