/* ROM 0x0295A8: project (D0,D1,D2) by arithmetic >> 8 and queue a 32x32-style entry (0x3247C) */
#include "gl_auto.h"

static void set_clamp_regs(f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x07FFu);
    r->d[1] = set_word(r->d[1], 0x07FFu);
    r->d[2] = set_word(r->d[2], 0xFFFFu);
}

static int try_emit_entry(const f3mem_t *m, f3regs_t *r, int do_asr_d2, int do_xy_shift,
                          uint32_t d4_table, uint32_t handler)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);
    uint16_t d2w;
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x7F) {
        return 0;
    }

    if (do_asr_d2) {
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);
        d2w = (uint16_t)((uint16_t)r->d[2] + 0x0100u);
        r->d[2] = set_word(r->d[2], d2w);
        if ((int16_t)d2w <= 0) {
            return 0;
        }
    } else {
        d2w = (uint16_t)r->d[2];
    }

    if (do_xy_shift) {
        r->d[0] -= rd32(m, a5 - 0x2968u);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    }

    d6w = (uint16_t)(d6w + 1u);
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);

    a1 = rd32(m, a5 - 0x2918u);
    wr16(m, a1, d6w);
    a1 += 2u;
    wr16(m, a1, d2w);
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);

    a1 = rd32(m, a5 - 0x2914u);
    wr16(m, a1, 0u);
    a1 += 2u;
    if (d4_table != 0u) {
        uint8_t b = rd8(m, d4_table + (uint32_t)(int32_t)(int16_t)d2w);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    }
    wr16(m, a1, (uint16_t)r->d[4]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);
    a1 += 2u;
    wr32(m, a1, r->a[0]);
    a1 += 4u;
    wr32(m, a1, handler);
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);
    return 1;
}

int Gl_0295A8(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint8_t do_asr_d2;
        uint8_t do_xy_shift;
        uint32_t d4_table;
        uint32_t handler;
    } fallbacks[] = {
        { 1u, 1u, 0x02EE74u, 0x0003257Eu }, /* 0x029606 (no capture reaches it yet, not counted) */
        { 1u, 1u, 0u,        0x00032686u }, /* 0x029664 (no capture reaches it yet, not counted) */
        { 1u, 1u, 0u,        0x00032404u }, /* 0x0296BC (no capture reaches it yet, not counted) */
        { 1u, 1u, 0u,        0x0003247Cu }, /* 0x029714 (no capture reaches it yet, not counted) */
        { 1u, 1u, 0u,        0x0003257Eu }, /* 0x02976C (no capture reaches it yet, not counted) */
        { 0u, 0u, 0u,        0x0003257Eu }, /* 0x0297C4 (no capture reaches it yet, not counted) */
        { 1u, 0u, 0x02EE74u, 0x00032686u }, /* 0x02980A (no capture reaches it yet, not counted) */
    };
    unsigned i;

    /* 0x0295A8..0x0295F8 primary path */
    if (try_emit_entry(m, r, 1, 1, 0x02EE74u, 0x0003247Cu)) {
        r->a[7] += 4u;                                  /* 0x0295F8 rts */
        return 0;
    }

    /* 0x0295FA..0x029860 fallthrough path on queue full or Z <= 0 */
    set_clamp_regs(r);
    for (i = 0u; i < (unsigned)(sizeof(fallbacks) / sizeof(fallbacks[0])); i++) {
        if (try_emit_entry(m, r, fallbacks[i].do_asr_d2, fallbacks[i].do_xy_shift,
                           fallbacks[i].d4_table, fallbacks[i].handler)) {
            r->a[7] += 4u;
            return 0;
        }
        set_clamp_regs(r);
    }

    r->a[7] += 4u;                                      /* 0x029860 rts */
    return 0;
}
