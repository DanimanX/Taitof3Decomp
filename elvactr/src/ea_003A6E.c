/* ROM 0x003A6E: arm an object for the task loop at 0x3A7A -- store A0 at
 * obj+0x20 (its data pointer), then set obj+0 = 0x3A7A (the task entry) and
 * leave that same address in A6:
 *
 *   003A6E  move.l a0,$20(a4)
 *   003A72  lea.l $3a7a(pc),a6     ; ext word at 0x3A74 + 6 = 0x3A7A
 *   003A76  move.l a6,(a4)
 *   003A78  rts
 *
 * Only obj+0/obj+0x20 and A6 change; A0 and A4 keep their values. */
#include "ea_auto.h"

int Ea_003A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x20u, a0);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x003A7Au;                    /* 0x003A72 lea.l $3A7A(pc),a6 */
    wr32(m, a4 + 0u, r->a[6]);              /* 0x003A76 move.l a6,(a4) */
    r->a[7] = r->a[7] + 4u;                 /* 0x003A78 rts pops the caller PC */
    return 0;
}
