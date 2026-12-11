/* ROM 0x082FAA: Spawn and initialize the boss's falling effect. */
#include "gl_auto.h"

/* ROM 0x03A3B8: Allocate and initialize a 0x180-byte object slot. */
static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t direction_addr = r->a[5] + 0x6209u;
    uint32_t slot, stride;

    push_long(m, r, r->d[7]);                                       /* 0x03A3B8 */
    uint8_t direction = (uint8_t)~rd8(m, direction_addr);             /* 0x03A3BA */
    wr8(m, direction_addr, direction);
    if ((direction & 0x80u) != 0u) {                                /* 0x03A3BE */
        slot = 0x418A08u - 0x180u;                                  /* 0x03A3DE..03A3E8 */
        stride = 0u - 0x180u;
    } else {
        slot = 0x414208u;                                            /* 0x03A3C0..03A3C6 */
        stride = 0x180u;                                            /* 0x03A3CE */
    }

    unsigned count = 48;
    while (count != 0u && rd16(m, slot) != 0u) {                     /* 0x03A3CA..03A3D2 / 0x03A3EC..03A3F0 */
        slot += stride;
        --count;
    }

    if (count != 0u) {
        wr16(m, slot, (uint16_t)r->d[3]);                            /* 0x03A3FC */
        uint32_t index = (uint32_t)((int32_t)(int16_t)r->d[3] * 4);
        wr32(m, slot + 4u, rd32(m, 0x03904Cu + index));              /* 0x03A3FE */
        wr32(m, slot + 8u, r->d[0]);                                 /* 0x03A406 */
        wr32(m, slot + 0xCu, r->d[1]);
        wr32(m, slot + 0x10u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);                              /* 0x03A40C */
        wr32(m, slot + 0x3Cu, 0u);                                   /* 0x03A410 */
        wr16(m, slot + 0x34u, 0u);                                   /* 0x03A414 */
        wr16(m, slot + 0x3Au, 0u);                                   /* 0x03A418 */
        wr16(m, slot + 0x24u, 0x7FFu);                               /* 0x03A41C */
        wr16(m, slot + 0x26u, 0x7FFu);                               /* 0x03A422 */
    } else {
        slot = 0;                                                   /* 0x03A3D8 / 0x03A3F6 */
    }

    r->d[7] = rd32(m, r->a[7]);                                      /* 0x03A3D6 / 0x03A3F4 / 0x03A428 */
    r->a[1] = slot;                                                  /* 0x03A3DA / 0x03A3F8 / 0x03A42A */
    r->a[7] += 8u;                                                   /* 0x03A3DC / 0x03A3FA / 0x03A42C */
    return slot;
}

int Gl_082FAA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t boss = r->a[4];

    r->d[0] = rd32(m, boss + 8u);                                    /* 0x082FAA */
    r->d[1] = rd32(m, boss + 0xCu);                                   /* 0x082FAE */
    const uint16_t extend = r->d[1] < 0x800u ? 0x10u : 0u;
    r->d[1] -= 0x800u;                                                /* 0x082FB2 */
    r->d[2] = 0x2000u;                                                /* 0x082FB8 */
    r->d[3] = 0xFu;                                                   /* 0x082FBE */
    /* 0x082FC0..082FCA: move.w #$1c; swap; load and mask the new low word. */
    r->d[4] = 0x001C0000u | (rd16(m, r->a[5] - 0x7F08u) & 3u);

    push_long(m, r, 0x082FD4u);                                      /* 0x082FCE */
    uint32_t effect = allocate_effect(m, r);
    if (effect != 0u) {                                               /* 0x082FD4 */
        wr32(m, effect + 0x28u, 0x082FF0u);                          /* 0x082FD6 */
        wr32(m, effect + 0x18u, 0u);                                 /* 0x082FDE */
        wr32(m, effect + 0x1Cu, 0u);                                 /* 0x082FE2 */
        wr32(m, effect + 0x20u, 0xFFFFFF80u);                        /* 0x082FE6 */
    }

    r->sr = (uint16_t)((r->sr & ~0x1Fu) | extend | (effect == 0u ? 4u : 8u));
    r->a[7] += 4u;                                                   /* 0x082FEE */
    return 0;
}
