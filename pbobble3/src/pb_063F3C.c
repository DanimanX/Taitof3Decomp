/* ROM 0x063F3C: mid-instruction entry into 0x063F3A; executes ori.b #0,d0 and subx.w d4,d7, then clears A5-0x60B8..A5-0x60B2 and A5-0x60CC..A5-0x60C6. */
#include "pb_auto.h"

int Pb_063F3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t x = (uint16_t)((r->sr >> 4) & 1u);
    uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - (uint16_t)r->d[4] - x);

    /* 0x063F3C ori.b #$0, d0 (no-op on D0, preserves X) */
    r->d[7] = set_word(r->d[7], d7w);              /* 0x063F40 subx.w d4, d7 */

    wr32(m, a5 - 0x60B8u, 0u);                      /* 0x063F42 move.l #$0, -$60b8(a5) */
    wr16(m, a5 - 0x60B4u, 0u);                      /* 0x063F4A move.w #$0, -$60b4(a5) */
    wr16(m, a5 - 0x60B2u, 0u);                      /* 0x063F50 move.w #$0, -$60b2(a5) */
    wr16(m, a5 - 0x60CCu, 0u);                      /* 0x063F56 move.w #$0, -$60cc(a5) */
    wr16(m, a5 - 0x60CAu, 0u);                      /* 0x063F5C move.w #$0, -$60ca(a5) */
    wr16(m, a5 - 0x60C8u, 0u);                      /* 0x063F62 move.w #$0, -$60c8(a5) */
    wr16(m, a5 - 0x60C6u, 0u);                      /* 0x063F68 move.w #$0, -$60c6(a5) */

    r->a[7] += 4u;                                  /* 0x063F6E rts */
    return 0;
}
