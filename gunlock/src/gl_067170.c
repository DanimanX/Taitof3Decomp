/* ROM 0x067170: initialize multi-segment enemy (relative offset, state, trail via 067DF0, palette/anim via 067E84), run initial frame via 067EC8/067CCC. */
#include "gl_auto.h"

/* ROM 0x009E26: D0 = (ext.l(word at 0x9EF6 + (D0 & 0xFF)*2)) << 2, A0 = 0x9EF6. */
static void sGl_009E26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[0] = a0;
    r->d[0] = (uint32_t)(val << 2);
    r->a[7] += 4u;
}

/* ROM 0x009E3A: D0 = (ext.l(word at 0x9F76 + (D0 & 0xFF)*2)) << 2, A0 = 0x9F76. */
static void sGl_009E3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[0] = a0;
    r->d[0] = (uint32_t)(val << 2);
    r->a[7] += 4u;
}

/* ROM 0x067DF0: initialize 15 trail/segment slots at A4+0x90..0x17F and head coordinates. */
static void sGl_067DF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x90u;
    uint16_t d0w = 0x000Eu;
    uint32_t d1 = 0u;
    uint32_t d2 = (uint32_t)rd8(m, a4 + 0x42u) << 8;

    do {
        wr32(m, a3, d2);
        wr32(m, a3 + 4u, d1);
        wr32(m, a3 + 8u, d1);
        wr32(m, a3 + 0xCu, d1);
        a3 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    uint32_t a2 = a4 + 0x90u;
    a3 = a2 + 0xE0u;
    uint32_t d0 = rd32(m, a4 + 8u) << 8;
    d1 = rd32(m, a4 + 0xCu) << 8;
    d2 = rd32(m, a4 + 0x10u) << 8;

    wr16(m, a3, 1u);
    wr32(m, a3 + 4u, d0);
    wr32(m, a3 + 8u, d1);
    wr32(m, a3 + 0xCu, d2);
    wr32(m, a4 + 0x68u, d0);
    wr32(m, a4 + 0x6Cu, d1);
    wr32(m, a2 + 0xCu, d2);
    wr16(m, a2, 1u);

    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);
    r->d[0] = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);
    push_long(m, r, 0x067E52u);
    sGl_009E3A(m, r);
    d0 = r->d[0] << 2;
    d2 = d0 << 1;
    d0 += d2 + rd32(m, a3 + 4u);
    wr32(m, a2 + 4u, d0);
    wr32(m, a4 + 0x70u, d0);

    r->d[0] = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);
    push_long(m, r, 0x067E6Eu);
    sGl_009E26(m, r);
    d0 = r->d[0] << 2;
    d2 = d0 << 1;
    d0 += d2 + rd32(m, a3 + 8u);
    wr32(m, a2 + 8u, d0);
    wr32(m, a4 + 0x74u, d0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;
}

/* ROM 0x067E84: queue palette/color setup via Gl_002C50 and increment A4+0x84. */
static int sGl_067E84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = set_word(r->d[0], 0x4784u);
    r->d[1] = set_word(r->d[1], 6u);
    r->a[0] = (rd8(m, a4 + 0x85u) & 1u) ? 0x00067EBAu : 0x00067EACu;
    push_long(m, r, 0x067EA6u);
    if (Gl_002C50(m, r) < 0) return -1;
    wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) + 1u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x067D3E: update flash/afterimage sprite when A4+0x80 != 0 (no-op when 0). */
static int sGl_067D3E(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x80u) != 0u) {
        /* 0x067D44 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_067170(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = rd32(m, a4 + 0x14u);
    uint32_t d0 = rd32(m, a4 + 8u) - rd32(m, a3);
    uint32_t d1 = rd32(m, a4 + 0xCu) - rd32(m, a3 + 4u);
    uint32_t d2 = rd32(m, a4 + 0x10u) - rd32(m, a3 + 8u);

    /* 0x067170..06718A */
    r->a[3] = a3;
    wr32(m, a4 + 0x28u, d0);
    wr32(m, a4 + 0x2Cu, d1);
    wr32(m, a4 + 0x30u, d2);
    wr16(m, a4 + 0x46u, 0x0018u);
    wr16(m, a4 + 0x36u, 0xFFFFu);

    /* 0x067196..06719C */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) << 8));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    wr16(m, a4 + 0x38u, (uint16_t)d0);

    /* 0x0671A0..0671C0 */
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0u);
    wr32(m, a4 + 0x20u, 0u);
    wr16(m, a4 + 0x60u, 0u);
    wr16(m, a4 + 0x62u, 0u);
    wr16(m, a4 + 0x64u, 0u);
    wr16(m, a4 + 0x80u, 0u);
    wr16(m, a4 + 0x82u, 0u);
    wr16(m, a4 + 0x84u, 0u);

    /* 0x0671C4 jsr $67e84(pc) */
    push_long(m, r, 0x0671C8u);
    if (sGl_067E84(m, r) < 0) return -1;

    /* 0x0671C8 jsr $67df0(pc) */
    push_long(m, r, 0x0671CCu);
    sGl_067DF0(m, r);

    /* 0x0671CC clr.b $43(a4) ; 0x0671D0 move.l #$671d8, $4(a4) */
    wr8(m, a4 + 0x43u, 0u);
    wr32(m, a4 + 4u, 0x000671D8u);

    /* 0x0671D8 tst.b $41(a4) ; 0x0671DC bne.w $675ca */
    if (rd8(m, a4 + 0x41u) != 0u) {
        /* 0x0675CA (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0671E6 jsr $67ec8(pc) */
    push_long(m, r, 0x0671EAu);
    if (Gl_067EC8(m, r) < 0) return -1;

    /* 0x0671EA move.l $10(a4), d0 ; 0x0671EE lsl.l #$8, d0 ; 0x0671F0 move.l d0, $9c(a4) */
    r->d[0] = rd32(m, a4 + 0x10u) << 8;
    wr32(m, a4 + 0x9Cu, r->d[0]);

    /* 0x0671F4 jsr $67ccc(pc) */
    push_long(m, r, 0x0671F8u);
    if (Gl_067CCC(m, r) < 0) return -1;

    /* 0x0671F8 jsr $67d3e(pc) */
    push_long(m, r, 0x0671FCu);
    if (sGl_067D3E(m, r) < 0) return -1;

    /* 0x0671FC jsr $67fd4(pc) -> 0x067FD4 rts */
    push_long(m, r, 0x067200u);
    r->a[7] += 4u;

    /* 0x067200 rts */
    r->a[7] += 4u;
    return 0;
}
