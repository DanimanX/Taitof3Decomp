/* ROM 0x00067E: push two bytes, call 0x00077C twice, pop bytes, return */
#include "ea_auto.h"

static int ea_00067e_body(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                /* 0x00067E move.b #$e5,-(SP) */
    wr8(m, r->a[7], 0xE5u);
    push_long(m, r, 0x000686u);                   /* 0x000682 bsr.w $77c */
    Ea_00077C(m, r);
    r->a[7] += 2u;                                /* 0x000686 addq.l #2,SP */
    r->a[7] -= 2u;                                /* 0x000688 move.b #$ff,-(SP) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000690u);                   /* 0x00068C bsr.w $77c */
    Ea_00077C(m, r);
    r->a[7] += 2u;                                /* 0x000690 addq.l #2,SP */
    return 0;
}

/* 0x00067E leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_00067E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_00067e_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
