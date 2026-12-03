/* ROM 0x0B7A9C: initialize enemy object A6 (type 0x13): set active/visible
 * flags, sprite 0xC24, Z depth (A5+0x6E1A - 2), palette 0xAA, size 0x3B3B,
 * collision type 6, clear +0x66, and enter mode 4 via 0x01BE54. */
#include "bb_auto.h"

int Bb_0B7A9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));       /* 0x0B7A9C */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));       /* 0x0B7AA2 */
    wr8(m, a6 + 3u, 0xC0u);                                    /* 0x0B7AA8 */
    wr8(m, a6 + 0x0Fu, 1u);                                    /* 0x0B7AAE */
    wr16(m, a6 + 4u, 0x0C24u);                                 /* 0x0B7AB4 */
    wr16(m, a6 + 0x10u, 0u);                                   /* 0x0B7ABA */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 2u)); /* 0x0B7ABE-0x0B7AC4 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                                 /* 0x0B7AC8 */
    wr16(m, a6 + 0x18u, 0x3B3Bu);                              /* 0x0B7ACE */
    wr16(m, a6 + 0x16u, 6u);                                   /* 0x0B7AD4 */
    wr16(m, a6 + 0x66u, 0u);                                   /* 0x0B7ADA */
    push_long(m, r, a6);                                       /* 0x0B7ADE pea (a6) */
    push_word(m, r, 4u);                                       /* 0x0B7AE0 move.w #4,-(a7) */
    push_long(m, r, 0x000B7AEAu);                              /* 0x0B7AE4 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                             /* 0x0B7AEA adda.w #6,a7 */
    r->a[7] += 4u;                                             /* 0x0B7AEE rts */
    return 0;
}
