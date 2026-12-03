/* ROM 0x0CF7E0: initialize boss part state (mode 4, script 0x0CDE30, hit box, counters). */
#include "bb_auto.h"

int Bb_0CF7E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];

    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x0CF7E0 pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], 4u);       /* 0x0CF7E2 move.w #4, -(a7) */
    push_long(m, r, 0x000CF7ECu);              /* 0x0CF7E6 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0) return -1;
    r->a[7] += 6u;                             /* 0x0CF7EC adda.w #6, a7 */
    wr32(m, a6 + 0x26u, 0x000CDE30u);          /* 0x0CF7F0 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));  /* 0x0CF7F8 */
    wr32(m, a6 + 0x2Eu, 0u);                   /* 0x0CF7FE */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));  /* 0x0CF802 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                 /* 0x0CF808 */
    wr16(m, a6 + 0x18u, 0x3737u);              /* 0x0CF80E */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0CF814 */
    wr8(m, a6 + 0x6Au, 0u);                    /* 0x0CF81A */
    wr8(m, a6 + 0x6Bu, 0u);                    /* 0x0CF81E */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0CF822 */
    wr8(m, a6 + 0x72u, 0u);                    /* 0x0CF826 */
    wr8(m, a6 + 0x73u, 0u);                    /* 0x0CF82A */
    wr16(m, a6 + 0x6Cu, 3u);                   /* 0x0CF82E */
    wr16(m, a6 + 0x12u, rd16(m, a6 + 0x74u));  /* 0x0CF834 */
    wr8(m, a5 + 0x6F08u, 0u);                  /* 0x0CF83A */
    wr8(m, a5 + 0x6F09u, 0u);                  /* 0x0CF83E */
    wr16(m, a6 + 0x60u, 0x00C8u);              /* 0x0CF842 */
    r->a[7] += 4u;                             /* 0x0CF848 rts */
    return 0;
}
