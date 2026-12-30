/* ROM 0x058818: ROM word table lookup at 0x13A236[D0.w] into D0.w. */
#include "pb_auto.h"

int Pb_058818(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int16_t idx = (int16_t)(uint16_t)r->d[0];
    uint16_t val;

    r->a[7] = sp - 4u;                                  /* 0x058818 movem.l a0, -(a7) */
    wr32(m, r->a[7], r->a[0]);

    val = rd16(m, (uint32_t)(0x0013A236u + (int32_t)idx * 2)); /* 0x05881C..0x058822 */
    r->d[0] = set_word(r->d[0], val);

    r->a[0] = rd32(m, r->a[7]);                         /* 0x058826 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                                  /* 0x05882A rts */
    return 0;
}
