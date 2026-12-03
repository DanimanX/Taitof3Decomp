/* ROM 0x0B7C18: initialize enemy object A6 (type 0x15): clear bit 3 of
 * +0x72, set sprite 0xC26, active/visible flags, Z depth (A5+0x6E1A - 4),
 * palette 0xAA, size 0x3A3A, collision type 6, and enter mode 4 via 0x01BE54. */
#include "bb_auto.h"

int Bb_0B7C18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 0x72u, (uint8_t)(rd8(m, a6 + 0x72u) & ~0x08u)); /* 0x0B7C18 */
    wr16(m, a6 + 4u, 0x0C26u);                                  /* 0x0B7C1E */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));        /* 0x0B7C24 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));        /* 0x0B7C2A */
    wr8(m, a6 + 3u, 0xC0u);                                     /* 0x0B7C30 */
    wr8(m, a6 + 0x0Fu, 1u);                                     /* 0x0B7C36 */
    wr16(m, a6 + 0x10u, 0u);                                    /* 0x0B7C3C */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 4u)); /* 0x0B7C40-0x0B7C46 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                                  /* 0x0B7C4A */
    wr16(m, a6 + 0x18u, 0x3A3Au);                               /* 0x0B7C50 */
    wr16(m, a6 + 0x16u, 6u);                                    /* 0x0B7C56 */
    push_long(m, r, a6);                                        /* 0x0B7C5C pea (a6) */
    push_word(m, r, 4u);                                        /* 0x0B7C5E move.w #4,-(a7) */
    push_long(m, r, 0x000B7C68u);                               /* 0x0B7C62 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                              /* 0x0B7C68 adda.w #6,a7 */
    r->a[7] += 4u;                                              /* 0x0B7C6C rts */
    return 0;
}
