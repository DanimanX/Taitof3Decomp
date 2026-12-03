/* ROM 0x0C92D2: clear and initialize the A5+0x6E86..0x6EF5 state block (enemies/round boss state). */
#include "bb_auto.h"

int Bb_0C92D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x6EA6u, 0xFFFFFFFFu);        /* 0x0C92D2 */
    wr8(m, a5 + 0x6EAAu, 0u);                  /* 0x0C92DA */
    wr8(m, a5 + 0x6EABu, 0u);                  /* 0x0C92DE */
    wr32(m, a5 + 0x6EACu, 0u);                 /* 0x0C92E2 */
    wr32(m, a5 + 0x6EB0u, 0u);                 /* 0x0C92E6 */
    wr32(m, a5 + 0x6EB4u, 0u);                 /* 0x0C92EA */
    wr32(m, a5 + 0x6EB8u, 0u);                 /* 0x0C92EE */
    wr32(m, a5 + 0x6EBCu, 0u);                 /* 0x0C92F2 */
    wr8(m, a5 + 0x6EC0u, 0u);                  /* 0x0C92F6 */
    wr8(m, a5 + 0x6EC1u, 0u);                  /* 0x0C92FA */
    wr8(m, a5 + 0x6EC3u, 0u);                  /* 0x0C92FE */
    wr8(m, a5 + 0x6EC4u, 0u);                  /* 0x0C9302 */
    wr16(m, a5 + 0x6EC6u, 0x00F0u);            /* 0x0C9306 */
    wr8(m, a5 + 0x6EC5u, 0u);                  /* 0x0C930C */
    wr8(m, a5 + 0x6ED4u, 0u);                  /* 0x0C9310 */
    wr32(m, a5 + 0x6ED0u, 0u);                 /* 0x0C9314 */
    wr8(m, a5 + 0x6ED5u, 0u);                  /* 0x0C9318 */
    wr8(m, a5 + 0x6E86u, 0u);                  /* 0x0C931C */
    wr8(m, a5 + 0x6EF5u, 0u);                  /* 0x0C9320 */
    wr8(m, a5 + 0x6ED8u, 0u);                  /* 0x0C9324 */

    r->a[7] += 4u;                             /* 0x0C9328 rts */
    return 0;
}
