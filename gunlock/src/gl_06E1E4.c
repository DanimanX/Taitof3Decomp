/* ROM 0x06E1E4: initialize the encounter object and wait for the stage scroll threshold. */
#include "gl_auto.h"

/* ROM 0x047DEA: initialize an animation descriptor from two ROM tables. */
static void init_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t desc = r->a[3];
    /* 0x047DEA move.w; 0x047DEE move.l; 0x047DF6 movea.l */
    wr16(m, desc, 0xFFFFu);
    wr32(m, desc + 0xCu, rd32(m, 0x047ECCu + 4u * (uint32_t)(int16_t)r->d[1]));
    uint32_t record = rd32(m, 0x047EECu + 4u * (uint32_t)(int16_t)r->d[0]);
    /* 0x047DFC move.l; 0x047E00 move.w; 0x047E04 move.l */
    wr32(m, desc + 8u, rd32(m, record));
    wr16(m, desc + 2u, rd16(m, record + 4u));
    r->a[0] = record + 6u;
    wr32(m, desc + 4u, r->a[0]);
    r->a[7] += 4u; /* 0x047E08 rts */
}

int Gl_06E1E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    /* 0x06E1E4–0x06E20A: initialize health, palette, size, and direction words. */
    wr16(m, obj + 0x36u, 0x53Fu);
    wr16(m, obj + 0x46u, 0x66u);
    wr32(m, obj + 0x28u, 0x1400u);
    wr32(m, obj + 0x2Cu, 0x1400u);
    wr16(m, obj + 0x38u, 0xC000u);
    wr16(m, obj + 0x70u, 0xC000u);
    wr16(m, obj + 0x90u, 0xC000u);
    /* 0x06E20E / 0x06E214: snapshot the initial position. */
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[i] = rd32(m, obj + 8u + 4u * i);
        wr32(m, obj + 0x94u + 4u * i, r->d[i]);
    }
    /* 0x06E21A–0x06E22C: initialize the three velocity components. */
    wr32(m, obj + 0x18u, (uint32_t)(int32_t)(int8_t)rd8(m, a5 - 0x7F0Au));
    wr32(m, obj + 0x1Cu, 0xFFFFFB40u);
    wr32(m, obj + 0x20u, 0u);
    /* 0x06E230–0x06E23C: convert the signed placement byte to fixed point. */
    wr32(m, obj + 0x80u, (uint32_t)((int32_t)(int8_t)rd8(m, obj + 0x41u) * 0x1000));
    /* 0x06E240–0x06E264: initialize the three animation descriptors. */
    const uint32_t returns[] = {0x06E24Eu, 0x06E25Cu, 0x06E26Au};
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[0] = i == 0u ? 2u : 3u;
        r->d[1] = i == 0u ? 6u : 7u;
        r->a[3] = obj + 0xB0u + 0x10u * i;
        push_long(m, r, returns[i]);
        init_animation(m, r);
    }
    /* 0x06E26A–0x06E274: switch to the scroll-wait state. */
    wr8(m, obj + 0x66u, 0u);
    wr16(m, obj + 0x6Au, 1u);
    wr32(m, obj + 4u, 0x06E27Cu);
    /* 0x06E27C–0x06E28C: read the encounter-specific threshold and compare scroll. */
    r->d[0] = rd32(m, 0x06E290u + 4u * rd8(m, obj + 0x43u));
    /* 0x06E29C (no capture reaches it yet, not counted): advance into the encounter. */
    if (r->d[0] <= rd32(m, a5 - 0x2964u))
        return -1;
    r->a[7] += 4u; /* 0x06E28E rts */
    return 0;
}
