/* ROM 0x0D00F0: initialize boss part state (mode 4, script 0x0CDE4C, hit box, counters). */
#include "bb_auto.h"

int Bb_0D00F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x0D00F0 pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], 4u);       /* 0x0D00F2 move.w #4, -(a7) */
    push_long(m, r, 0x000D00FCu);              /* 0x0D00F6 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0) return -1;
    r->a[7] += 6u;                             /* 0x0D00FC adda.w #6, a7 */
    wr32(m, a6 + 0x26u, 0x000CDE4Cu);          /* 0x0D0100 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));  /* 0x0D0108 */
    wr32(m, a6 + 0x2Eu, 0u);                   /* 0x0D010E */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));  /* 0x0D0112 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                 /* 0x0D0118 */
    wr16(m, a6 + 0x18u, 0x3838u);              /* 0x0D011E */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0D0124 */
    wr8(m, a6 + 0x6Au, 0u);                    /* 0x0D012A */
    wr8(m, a6 + 0x6Bu, 0u);                    /* 0x0D012E */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0D0132 */
    wr8(m, a6 + 0x72u, 0u);                    /* 0x0D0136 */
    wr16(m, a6 + 0x60u, 0x00C8u);              /* 0x0D013A */
    r->a[7] += 4u;                             /* 0x0D0140 rts */
    return 0;
}
