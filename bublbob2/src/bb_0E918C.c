/* ROM 0x0E918C: discard the 16-byte argument block and initialize the work RAM allocator. */
#include "bb_auto.h"

/* ROM 0x0E93E8: reset the allocator header at 0x410000. */
static void reset_allocator(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x410000u;             /* 0x0E93E8 lea */
    wr32(m, r->a[0], 0u);            /* 0x0E93EE clr.l */
    r->a[0] += 4u;
    wr32(m, r->a[0], 0x20u);         /* 0x0E93F0 move.l */
    r->a[0] += 4u;
    wr32(m, r->a[0], 0u);            /* 0x0E93F6 clr.l */
    r->a[0] += 4u;
    wr32(m, r->a[0], 0u);            /* 0x0E93F8 clr.l */
    r->a[0] += 4u;
    r->a[7] += 4u;                   /* 0x0E93FA rts */
}

int Bb_0E918C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                /* 0x0E918C adda.w #$10,a7 */
    push_long(m, r, 0x000E9196u);    /* 0x0E9190 jsr */
    reset_allocator(m, r);
    r->pc = rd32(m, r->a[7]);        /* 0x0E9196 rts */
    r->a[7] += 4u;
    return 0;
}
