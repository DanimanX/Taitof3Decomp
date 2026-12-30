/* ROM 0x096A90: read grid/cell index from A5+0x3070, decode (X, Y) offsets via 0x09743E, and store at A5+0x308E/A5+0x3090. */
#include "pb_auto.h"

/* ROM 0x09743E: decode cell index D0.w into (X, Y) offsets in (D0.w, D1.w) from table 0x097450. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)r->d[0];
    uint16_t y = rd16(m, (uint32_t)(0x00097452 + (int32_t)idx * 4)); /* 0x09743E move.w $97452(pc, d0.w*4), d1 */
    uint16_t x = rd16(m, (uint32_t)(0x00097450 + (int32_t)idx * 4)); /* 0x097446 move.w $97450(pc, d0.w*4), d0 */

    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);
    r->a[7] += 4u;                                  /* 0x09744E rts */
    return 0;
}

int Pb_096A90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    d0w = rd16(m, a5 + 0x3070u);                    /* 0x096A90 move.w $3070(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00096A98u);                   /* 0x096A94 bsr.w $9743e */
    sub_09743E(m, r);
    wr16(m, a5 + 0x308Eu, (uint16_t)r->d[0]);       /* 0x096A98 move.w d0, $308e(a5) */
    wr16(m, a5 + 0x3090u, (uint16_t)r->d[1]);       /* 0x096A9C move.w d1, $3090(a5) */
    r->a[7] += 4u;                                  /* 0x096AA0 rts */
    return 0;
}
