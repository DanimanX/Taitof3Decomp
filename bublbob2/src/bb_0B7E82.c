/* ROM 0x0B7E82: initialize spawned projectile/enemy A6 (type 0x17): set active
 * flags, Z depth (A5+0x6E1A - 0x10), sprite 0xC32, size 0x1111, compute
 * offset/velocity from angle A5+0x6E1C and speed 0x200 via 0x0BDD3E (mirrored
 * by bit 0 of +3 of *(A5+0x6CFC)), set timer/mode +0x64, script 0x0B6B0C, and
 * enter mode 4 via 0x01BE54. */
#include "bb_auto.h"

int Bb_0B7E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0, d3, d4;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));       /* 0x0B7E82 */
    wr8(m, a6 + 3u, 0x80u);                                    /* 0x0B7E88 */
    wr8(m, a6 + 0x0Fu, 1u);                                    /* 0x0B7E8E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 0x10u)); /* 0x0B7E94-0x0B7E9A */
    wr16(m, a6 + 4u, 0x0C32u);                                 /* 0x0B7EA0 */
    wr16(m, a6 + 0x18u, 0x1111u);                              /* 0x0B7EA6 */
    wr16(m, a6 + 0x16u, 0u);                                   /* 0x0B7EAC */
    push_word(m, r, rd16(m, a5 + 0x6E1Cu));                    /* 0x0B7EB0 */
    push_word(m, r, 0x0200u);                                  /* 0x0B7EB4 */
    push_long(m, r, 0u);                                       /* 0x0B7EB8 */
    push_long(m, r, 0u);                                       /* 0x0B7EBE */
    push_long(m, r, 0x000B7ECAu);                              /* 0x0B7EC4 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d3 = rd32(m, r->a[7] + 4u);                                /* 0x0B7ECA */
    d4 = rd32(m, r->a[7]);                                     /* 0x0B7ECE */
    r->a[7] += 0x0Cu;                                          /* 0x0B7ED0 */
    a0 = rd32(m, a5 + 0x6CFCu);                                /* 0x0B7ED4 */
    r->a[0] = a0;
    if (rd8(m, a0 + 3u) & 1u)                                  /* 0x0B7ED8-0x0B7EDE */
        d3 = (uint32_t)(-(int32_t)d3);                         /* 0x0B7EE0 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d3);                   /* 0x0B7EE2 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d4);             /* 0x0B7EE6 */
    d3 = (uint32_t)((int32_t)d3 >> 2);                         /* 0x0B7EEA */
    d4 = (uint32_t)((int32_t)d4 >> 2);                         /* 0x0B7EEC */
    r->d[3] = d3;
    r->d[4] = d4;
    wr32(m, a6 + 0x68u, d3);                                   /* 0x0B7EEE */
    wr32(m, a6 + 0x6Cu, d4);                                   /* 0x0B7EF2 */
    wr16(m, a6 + 0x64u, rd16(m, a5 + 0x6E1Eu));                /* 0x0B7EF6 */
    wr8(m, a6 + 0x64u, 6u);                                    /* 0x0B7EFC */
    wr32(m, a6 + 0x26u, 0x000B6B0Cu);                          /* 0x0B7F02 */
    wr32(m, a6 + 0x2Au, 0x000B6B0Cu);                          /* 0x0B7F0A */
    wr16(m, a6 + 0x2Eu, 0u);                                   /* 0x0B7F12 */
    push_long(m, r, a6);                                       /* 0x0B7F16 pea (a6) */
    push_word(m, r, 4u);                                       /* 0x0B7F18 move.w #4,-(a7) */
    push_long(m, r, 0x000B7F22u);                              /* 0x0B7F1C jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                             /* 0x0B7F22 adda.w #6,a7 */
    r->a[7] += 4u;                                             /* 0x0B7F26 rts */
    return 0;
}
