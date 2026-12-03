/* ROM 0x0B8036: initialize enemy object A6 (type 0x16): set active/visible
 * flags, +3 = 0x80, size 0x797A, collision type 6, Z depth (A5+0x6E1A - 0x10),
 * timer 1, clear +0xE/+0x10/+0x66, and enter mode 4 via 0x01BE54. */
#include "bb_auto.h"

int Bb_0B8036(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));       /* 0x0B8036 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));       /* 0x0B803C */
    wr8(m, a6 + 3u, 0x80u);                                    /* 0x0B8042 */
    wr8(m, a6 + 0x0Fu, 1u);                                    /* 0x0B8048 */
    wr16(m, a6 + 0x18u, 0x797Au);                              /* 0x0B804E */
    wr16(m, a6 + 0x16u, 6u);                                   /* 0x0B8054 */
    wr8(m, a6 + 0x0Eu, 0u);                                    /* 0x0B805A */
    wr16(m, a6 + 0x10u, 0u);                                   /* 0x0B805E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 0x10u)); /* 0x0B8062-0x0B8068 */
    wr16(m, a6 + 0x60u, 1u);                                   /* 0x0B806E */
    wr16(m, a6 + 0x66u, 0u);                                   /* 0x0B8074 */
    push_long(m, r, a6);                                       /* 0x0B8078 pea (a6) */
    push_word(m, r, 4u);                                       /* 0x0B807A move.w #4,-(a7) */
    push_long(m, r, 0x000B8084u);                              /* 0x0B807E jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                             /* 0x0B8084 adda.w #6,a7 */
    r->a[7] += 4u;                                             /* 0x0B8088 rts */
    return 0;
}
