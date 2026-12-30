/* ROM 0x098A1A: clear all five tilemap/GFX layers via 0x00593C and advance state pointer A5-0x3DA to 0x098A2A. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all five tilemap/GFX layers via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_098A1A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00098A20u);                   /* 0x098A1A jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;

    wr32(m, r->a[5] - 0x03DAu, 0x00098A2Au);        /* 0x098A20 move.l #$98a2a, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098A28 rts */
    return 0;
}
