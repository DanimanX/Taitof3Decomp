/* ROM 0x004BD0: bracket the 0x004A50 update with the "on elevator" flag in
 * bit 3 of A0+0x10: clear it, run 0x004A50 (which picks the A5-0x842 bucket
 * when the bit is clear), set it, run 0x004A50 again (bucket A5+0x9A), so the
 * same step delta is booked to the two different accumulators. */
#include "ea_auto.h"

/* 0x004BE6: clear bit 3 of the object flag byte, then 0x004A50. */
static void s_4be6(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[0] + 0x10u,                        /* 0x004BE6 bclr.b #$3,$10(a0) */
        (uint8_t)(rd8(m, r->a[0] + 0x10u) & ~0x08u));
    push_long(m, r, 0x004BF0u);                    /* 0x004BEC bsr.w $4a50 */
    (void)Ea_004A50(m, r);
    r->a[7] += 4u;                                 /* 0x004BF0 rts */
}

/* 0x004BF2: set bit 3 of the object flag byte, then 0x004A50. */
static void s_4bf2(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[0] + 0x10u,                        /* 0x004BF2 bset.b #$3,$10(a0) */
        (uint8_t)(rd8(m, r->a[0] + 0x10u) | 0x08u));
    push_long(m, r, 0x004BFCu);                    /* 0x004BF8 bsr.w $4a50 */
    (void)Ea_004A50(m, r);
    r->a[7] += 4u;                                 /* 0x004BFC rts */
}

int Ea_004BD0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x004BD4u);                    /* 0x004BD0 bsr.w $4be6 */
    s_4be6(m, r);
    push_long(m, r, 0x004BD8u);                    /* 0x004BD4 bsr.w $4bf2 */
    s_4bf2(m, r);
    r->a[7] += 4u;                                 /* 0x004BD8 rts */
    return 0;
}
