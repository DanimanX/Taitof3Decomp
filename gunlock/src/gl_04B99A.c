/* ROM 0x04B99A: steer an object's speed and heading, then advance its position and timer. */
#include "gl_auto.h"

int Gl_04B99A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x04B99A through 0x04B9AE: derive one eighth of the speed error. */
    uint16_t target = rd16(m, obj + 0x14Au);
    uint16_t speed = rd16(m, obj + 0x146u);
    int16_t step = (int16_t)(target - speed) >> 3;
    /* 0x04B9B0 / 0x04B9B8: snap to target for small steps, otherwise ease. */
    wr16(m, obj + 0x146u, step >= -1 && step <= 1 ? target : (uint16_t)(speed + step));

    /* 0x04B9BC through 0x04B9C8: steer the heading toward its target. */
    r->d[0] = set_word(r->d[0], rd16(m, obj + 0x158u));
    r->d[1] = set_word(r->d[1], rd16(m, obj + 0x154u));
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, obj + 0x152u);
    push_long(m, r, 0x04B9CCu);
    if (Gl_04B6EA(m, r) != 0)
        return -1;
    /* 0x04B9CC through 0x04B9D8: turn the new heading and speed into a vector. */
    wr16(m, obj + 0x158u, (uint16_t)r->d[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, obj + 0x158u);
    r->d[1] = set_word(r->d[1], rd16(m, obj + 0x146u));
    uint32_t d2_upper = r->d[2] & 0xFFFFFF00u;
    uint32_t d3_upper = r->d[3] & 0xFFFF0000u;
    push_long(m, r, 0x04B9DCu);
    if (Gl_04B638(m, r) != 0)
        return -1;
    /* 0x04B638 move.b and 0x04B63A move.w preserve the upper register bits. */
    r->d[2] = d2_upper | (uint8_t)r->d[2];
    r->d[3] = d3_upper | (uint16_t)r->d[3];

    /* 0x04B9DC through 0x04B9F0: ease the current velocity toward the new vector. */
    for (unsigned i = 0; i < 2u; ++i) {
        uint32_t addr = obj + 0x18u + 4u * i;
        uint32_t old = rd32(m, addr);
        r->d[i] = old + (uint32_t)((int32_t)(r->d[i] - old) >> 4);
        wr32(m, addr, r->d[i]);
    }
    /* 0x04B9F6 / 0x04B9FA add.l */
    wr32(m, obj + 8u, rd32(m, obj + 8u) + r->d[0]);
    wr32(m, obj + 0x14u, rd32(m, obj + 0x14u) + r->d[1]);
    /* 0x04B9FE subq.w; 0x04BA02 bmi; 0x04BA06 clr.w */
    uint16_t timer = (uint16_t)(rd16(m, obj + 0x150u) - 1u);
    wr16(m, obj + 0x150u, timer);
    if ((int16_t)timer < 0)
        wr16(m, obj + 0x140u, 0u);
    /* 0x04BA04 / 0x04BA0A rts */
    r->a[7] += 4u;
    return 0;
}
