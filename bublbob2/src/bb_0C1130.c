/* ROM 0x0C1130: initialize the angular movement state and select its animation */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static int call_object_action(const f3mem_t *m, f3regs_t *r,
                              int (*callee)(const f3mem_t *, f3regs_t *),
                              uint16_t action, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    r->a[7] -= 2u;
    wr16(m, r->a[7], action);
    push_long(m, r, ret);
    int result = callee(m, r);
    r->a[7] += 6u;
    return result;
}

int Bb_0C1130(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], d0 = r->d[0];
    uint32_t sp = r->a[7];
    wr32(m, sp - 8u, d0);
    wr32(m, sp - 4u, enemy);                          /* 0x0C1130 */
    r->a[7] = sp - 8u;
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x18u);  /* 0x0C1134-0x0C113A */
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x80u);   /* 0x0C1140 */
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x40u);   /* 0x0C1146 */
    wr16(m, enemy + 0x16u, 5);                        /* 0x0C114C */
    wr16(m, enemy + 0x18u, 0x1919);                   /* 0x0C1152 */
    if (call_object_action(m, r, Bb_01B308, 0, 0x0C1164u) < 0) /* 0x0C1158-0x0C1164 */
        return -1;
    r->a[0] = 0x404948u;                              /* 0x0C1168 */
    uint16_t player_x = rd16(m, r->a[0] + 6u);
    r->d[0] = low_word(r->d[0], player_x);            /* 0x0C116E */
    int turn = player_x > rd16(m, enemy + 6u);        /* 0x0C1172-0x0C1176 */
    wr8(m, enemy + 0x61u, turn);                      /* 0x0C1178 / 0x0C1186 */
    wr8(m, enemy + 0x60u, turn ? 0x60 : 0x20);        /* 0x0C117E / 0x0C118C */
    wr8(m, enemy + 0x62u, 0);                         /* 0x0C1192 */
    if (call_object_action(m, r, Bb_01B308, 6, 0x0C11A2u) < 0) /* 0x0C1196-0x0C11A2 */
        return -1;
    wr8(m, enemy + 0xEu, 0x66);                       /* 0x0C11A6 */
    wr32(m, r->a[4], 0x0C11B8u);                      /* 0x0C11AC */
    r->d[0] = d0;
    r->a[6] = enemy;                                 /* 0x0C11B2 */
    r->a[7] = sp + 4u;                               /* 0x0C11B6 */
    return 0;
}
