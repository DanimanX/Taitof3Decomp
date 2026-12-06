/* ROM 0x0EF530: find the first resource slot marked 0x5555, clear its
 * marker, and return its address through the caller's frame. This
 * continuation enters with two arguments above the saved registers.
 * Fix: the capture stops at the 0x0EF552 rts, so SP ends after the 7-long
 * movem pop (entry+8+28); the rts no longer adds its 4 bytes. */
#include "bb_auto.h"

int Bb_0EF530(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 8u;                /* 0x0EF530 addq.l #8,sp */
    uint32_t slot = r->a[5] - 0x78ACu;        /* 0x0EF532 lea */

    for (int remaining = 7; remaining >= 0; --remaining) { /* 0x0EF536 moveq */
        slot += 0x10u;                        /* 0x0EF538 adda.w */
        if (rd16(m, slot + 0xCu) == 0x5555u)  /* 0x0EF53C-0x0EF542 cmpi.w; dbeq */
            break;
    }
    r->a[0] = slot;
    wr16(m, slot + 0xCu, 0u);                 /* 0x0EF546 clr.w */
    wr32(m, r->a[6] - 8u, slot);              /* 0x0EF54A move.l */
    r->d[1] = rd32(m, sp);                    /* 0x0EF54E movem.l */
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->d[6] = rd32(m, sp + 12u);
    r->d[7] = rd32(m, sp + 16u);
    r->a[1] = rd32(m, sp + 20u);
    r->a[2] = rd32(m, sp + 24u);
    r->a[7] = sp + 28u;                        /* 0x0EF552 rts: capture exits here */
    return 0;
}
