/* ROM 0x097412: look up coordinates from table 0x097450 by A5+0x3070 and update A5+0x3064..A5+0x306E. */
#include "pb_auto.h"

/* ROM 0x09743E: load (d0.w, d1.w) pair from 0x097450 indexed by d0.w * 4. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int32_t off = (int32_t)(int16_t)(uint16_t)r->d[0] * 4;
    uint16_t d1 = rd16(m, (uint32_t)(0x00097452 + off)); /* 0x09743E move.w $97452(pc, d0.w*4), d1 */
    uint16_t d0 = rd16(m, (uint32_t)(0x00097450 + off)); /* 0x097446 move.w $97450(pc, d0.w*4), d0 */

    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                  /* 0x09744E rts */
    return 0;
}

int Pb_097412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d1;

    wr32(m, a5 + 0x3064u, 0u);                      /* 0x097412 clr.l $3064(a5) */
    wr32(m, a5 + 0x3068u, 0u);                      /* 0x097416 clr.l $3068(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u)); /* 0x09741A move.w $3070(a5), d0 */

    push_long(m, r, 0x00097422u);                   /* 0x09741E bsr.w $9743e */
    sub_09743E(m, r);

    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    wr16(m, a5 + 0x3064u, d0);                      /* 0x097422 move.w d0, $3064(a5) */
    wr16(m, a5 + 0x3068u, d1);                      /* 0x097426 move.w d1, $3068(a5) */
    d1 = d0;                                        /* 0x09742A move.w d0, d1 */
    d0 = (uint16_t)(d0 - 0x0060u);                  /* 0x09742C subi.w #$60, d0 */
    d1 = (uint16_t)(d1 + 0x0060u);                  /* 0x097430 addi.w #$60, d1 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    wr16(m, a5 + 0x306Cu, d0);                      /* 0x097434 move.w d0, $306c(a5) */
    wr16(m, a5 + 0x306Eu, d1);                      /* 0x097438 move.w d1, $306e(a5) */
    r->a[7] += 4u;                                  /* 0x09743C rts */
    return 0;
}
