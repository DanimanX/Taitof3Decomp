/* ROM 0x098A2A: clear tilemap rows 0..0xE7 across layers 0..3 via 0x08BCB4 and advance state pointer A5-0x3DA to 0x098A3A. */
#include "pb_auto.h"

/* ROM 0x08BCB4: clear tilemap rows 0..0xE7 across layers 0..3 via Pb_08BD66 and Pb_08BDB8. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_d66[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret_db8[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;

    for (i = 0u; i < 4u; i++) {                     /* 0x08BCB4..0x08BD08 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, ret_d66[i]);
        if (Pb_08BD66(m, r) < 0) return -1;
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {                     /* 0x08BD0C..0x08BD60 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, ret_db8[i]);
        if (Pb_08BDB8(m, r) < 0) return -1;
        r->a[7] += 6u;
    }
    r->a[7] += 4u;                                  /* 0x08BD64 rts */
    return 0;
}

int Pb_098A2A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00098A30u);                   /* 0x098A2A jsr $8bcb4.l */
    if (sub_08BCB4(m, r) < 0) return -1;

    wr32(m, r->a[5] - 0x03DAu, 0x00098A3Au);        /* 0x098A30 move.l #$98a3a, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098A38 rts */
    return 0;
}
