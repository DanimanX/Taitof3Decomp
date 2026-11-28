/* ROM 0x0BCB22: cycle the palette and enqueue the object sprite pieces. */
#include "ea_auto.h"

/* 0x0BCB68, 0x0BCB96, 0x0BCBC8: append a descriptor to sprite queue 1. */
static void enqueue_sprite(const f3mem_t *m, f3regs_t *r, uint32_t sprite)
{
    const uint32_t a5 = r->a[5];
    const uint16_t slots = rd16(m, a5 + 0x1CF2u);
    if (slots == 0u)
        return;

    const uint32_t end = rd32(m, a5 + 0x1D04u);
    wr16(m, end - 2u, 0u);
    wr16(m, end - 4u, 0u);
    wr16(m, end - 6u, rd16(m, r->a[4] + 0x96u));
    wr16(m, end - 8u, (uint16_t)r->d[1]);
    wr16(m, end - 10u, (uint16_t)r->d[0]);
    wr16(m, end - 12u, 0u);
    wr16(m, end - 14u, 0u);
    r->a[0] = end - 18u;
    wr32(m, r->a[0], sprite);
    wr16(m, a5 + 0x1CF2u, (uint16_t)(slots - 1u));
    wr32(m, a5 + 0x1D04u, r->a[0]);
}

int Ea_0BCB22(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];

    /* 0x0BCB22: advance the eight-tick cycle and select the palette word. */
    const uint16_t next = (uint16_t)(rd16(m, a4 + 0x58u) + 1u);
    wr16(m, a4 + 0x58u, next);
    wr16(m, a4 + 0x58u, next & 7u);
    r->d[0] = set_word(r->d[0], (next & 7u) >> 1);
    wr16(m, a4 + 0x96u, rd16(m, 0x0BCB1Au + (uint16_t)r->d[0] * 2u));

    /* 0x0BCB38: compute screen coordinates and fetch the optional piece ID. */
    r->a[2] = a4 + 0x90u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u) - 8u - rd16(m, a5 + 0x1BC4u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au) - 0x11u - rd16(m, a5 + 0x1BC6u));
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x64u));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + rd16(m, a4 + 0x68u));
    const uint16_t piece = rd16(m, r->a[2]);
    r->d[3] = set_word(r->d[3], piece);
    r->a[2] += 2u;

    /* 0x0BCB5C: a nonnegative ID adds the leading sprite piece. */
    if ((int16_t)piece >= 0) {
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[2]);
        r->a[1] = rd32(m, 0x0BCBFCu + (uint32_t)piece * 4u);
        enqueue_sprite(m, r, r->a[1]);
    }

    /* 0x0BCB94 and 0x0BCBC6: the two remaining pieces. */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[2]);
    enqueue_sprite(m, r, 0x0221CAu);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[2]);
    enqueue_sprite(m, r, 0x0221CAu);

    /* 0x0BCBF8 / 0x003AA0: follow the script's display and tail slots. */
    r->a[0] = rd32(m, a4 + 0x14u);
    if (r->a[0] == 0x003AA6u)                       /* 0x003AA6 */
        r->a[0] = rd32(m, a4 + 0x18u);
    if (r->a[0] == 0x003AACu)
        return Ea_003AAC(m, r);
    return -1;
}
