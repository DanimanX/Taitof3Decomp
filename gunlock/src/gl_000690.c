/* ROM 0x000690: OR a fixed mask into the long at (A2), move the long at (A0) down
 * into the slot below (A2) (both pointers pre-decremented), reload D0's low word
 * from a word $4E71 above the new (A2) and store D0 back through (A0)+ (A0 nets out). */
#include "gl_auto.h"

int Gl_000690(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t d0 = r->d[0];

    /* 0x000690  ori.l #$4E71D0BB,(A2) */
    wr32(m, a2, rd32(m, a2) | 0x4E71D0BBu);

    /* 0x000696  move.l -(A0),-(A2) */
    a0 -= 4u;
    a2 -= 4u;
    wr32(m, a2, rd32(m, a0));

    /* 0x000698  movep.w $4E71(A2),D0  (word only: high word of D0 kept) */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a2 + 0x4E71u);

    /* 0x00069C  move.l D0,(A0)+ */
    wr32(m, a0, d0);
    a0 += 4u;

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] = r->a[7] + 4u;   /* rts pops the caller's PC */
    return 0;
}
