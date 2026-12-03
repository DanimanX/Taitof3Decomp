/* ROM 0x0D0B12: set enemy mode 4 via 0x01BE54, start script 0xCDE5C, and reset boss part state. */
#include "bb_auto.h"

int Bb_0D0B12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];

    push_long(m, r, a6);                                       /* 0x0D0B12 */
    push_word(m, r, 4u);                                       /* 0x0D0B14 */
    push_long(m, r, 0x000D0B1Eu);                              /* 0x0D0B18 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                             /* 0x0D0B1E */
    wr32(m, a6 + 0x26u, 0x000CDE5Cu);                          /* 0x0D0B22 */
    wr32(m, a6 + 0x2Au, 0x000CDE5Cu);                          /* 0x0D0B2A */
    wr32(m, a6 + 0x2Eu, 0u);                                   /* 0x0D0B30 */
    wr32(m, a6 + 0x66u, 0x000CDE5Cu);                          /* 0x0D0B34 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                                 /* 0x0D0B3A */
    wr8(m, a6 + 0x6Au, 0u);                                    /* 0x0D0B40 */
    wr8(m, a6 + 0x6Bu, 0u);                                    /* 0x0D0B44 */
    wr8(m, a6 + 0x70u, 0u);                                    /* 0x0D0B48 */
    wr8(m, a6 + 0x72u, 0u);                                    /* 0x0D0B4C */
    wr8(m, a5 + 0x6F08u, 0u);                                  /* 0x0D0B50 */
    wr8(m, a5 + 0x6F09u, 0u);                                  /* 0x0D0B54 */
    wr16(m, a6 + 0x60u, 0x00C8u);                              /* 0x0D0B58 */
    r->a[7] += 4u;                                             /* 0x0D0B5E rts */
    return 0;
}
