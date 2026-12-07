/* ROM 0x0C382A: refresh player animation, collision rectangles, and frame effects. */
#include "ea_auto.h"

/* ---- 0x0BD516 / 0x0BD546: map-cell and object-box probes --------------- */

int Ea_0C382A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0C382A..0x0C3848: update animation and player bounds. */
    push_long(m, r, 0x0C3830u);
    Ea_0BFA38(m, r);
    push_long(m, r, 0x0C3836u);
    Ea_0C00A2(m, r);
    push_long(m, r, 0x0C383Cu);
    Ea_0C05A2(m, r);
    push_long(m, r, 0x0C3842u);
    Ea_0C03CC(m, r);
    push_long(m, r, 0x0C3848u);
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C384Eu);
    Ea_0C0196(m, r);

    /* 0x0C384E..0x0C386A: clear motion fields and update contact. */
    uint32_t a4 = r->a[4];
    wr16(m, a4 + 0x46u, 0);
    wr32(m, a4 + 0x42u, 0);
    wr32(m, a4 + 0xC2u, 0);
    wr32(m, a4 + 0xC6u, 0);
    push_long(m, r, 0x0C3864u);
    if (Ea_0C231E(m, r) != 0) return -1;
    push_long(m, r, 0x0C386Au);
    Ea_0C205A(m, r);
    push_long(m, r, 0x0C386Eu);
    Ea_0C38D4(m, r);

    /* 0x0C386E..0x0C387A: frame effects, actor hook, and tail call. */
    push_long(m, r, 0x0C3874u);
    Ea_0C2416(m, r);
    push_long(m, r, 0x0C387Au);
    Ea_0C2706(m, r);
    return Ea_0C24D4(m, r);
}
