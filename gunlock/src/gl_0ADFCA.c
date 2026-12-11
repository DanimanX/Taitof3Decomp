/* ROM 0x0ADFCA: Queue projected ending sprites from 0x413008 arrays via 0x02DAC4 (indices < 0x80) and 0x02DDC4 (indices >= 0x80), advance active count A4+0x60, fade palette at >= 0x3E7, and clear at > 0x44F. */
#include "gl_auto.h"

/* ROM 0x02DAC4: queue a 20-byte sprite record (handler 0x03247C) into 0x407F7C..0x408982. */
static void sGl_02DAC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0084u);

    if (a1 >= 0x00408982u) {
        /* 0x02DAF6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return;
    }

    wr16(m, a5 - 0x0080u, (uint16_t)(rd16(m, a5 - 0x0080u) + 1u));
    r->d[0] -= rd32(m, a5 - 0x2968u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);

    wr16(m, a1 + 0x00u, 0u);
    wr16(m, a1 + 0x02u, (uint16_t)r->d[4]);
    wr16(m, a1 + 0x04u, (uint16_t)r->d[3]);
    wr16(m, a1 + 0x06u, (uint16_t)r->d[0]);
    wr16(m, a1 + 0x08u, (uint16_t)r->d[1]);
    wr16(m, a1 + 0x0Au, (uint16_t)r->d[5]);
    wr32(m, a1 + 0x0Cu, r->a[0]);
    wr32(m, a1 + 0x10u, 0x0003247Cu);
    a1 += 0x14u;
    r->a[1] = a1;
    wr32(m, a5 - 0x0084u, a1);
    r->a[7] += 4u;
}

/* ROM 0x02DDC4: queue a 20-byte sprite record (handler 0x03247C) into 0x408982..0x408E88. */
static void sGl_02DDC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x0982u);

    if (a1 >= 0x00408E88u) {
        /* 0x02DDF6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return;
    }

    wr16(m, a5 + 0x0986u, (uint16_t)(rd16(m, a5 + 0x0986u) + 1u));
    r->d[0] -= rd32(m, a5 - 0x2968u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);

    wr16(m, a1 + 0x00u, 0u);
    wr16(m, a1 + 0x02u, (uint16_t)r->d[4]);
    wr16(m, a1 + 0x04u, (uint16_t)r->d[3]);
    wr16(m, a1 + 0x06u, (uint16_t)r->d[0]);
    wr16(m, a1 + 0x08u, (uint16_t)r->d[1]);
    wr16(m, a1 + 0x0Au, (uint16_t)r->d[5]);
    wr32(m, a1 + 0x0Cu, r->a[0]);
    wr32(m, a1 + 0x10u, 0x0003247Cu);
    a1 += 0x14u;
    r->a[1] = a1;
    wr32(m, a5 + 0x0982u, a1);
    r->a[7] += 4u;
}

int Gl_0ADFCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    uint32_t a2;
    uint16_t d6w, d7w;

    /* 0x0ADFCA..0ADFD6 */
    if (timer > 0x044Fu) {
        wr16(m, a4, 0u);                                /* 0x0AE0C2 clr.w (a4) */
        r->a[7] = sp + 4u;                              /* 0x0AE0C4 rts */
        return 0;
    }

    /* 0x0ADFDA..0ADFF0 */
    r->d[2] = set_word(r->d[2], 0x0114u);
    d7w = 0x007Fu;
    a2 = 0x00413008u;
    r->a[2] = a2;
    r->a[0] = 0x000C66DCu;
    r->d[3] = set_word(r->d[3], 0x01C4u);
    d6w = 0u;
    r->d[6] = 0u;

    /* 0x0ADFF2..0AE040  first 128 entries via 0x02DAC4 */
    for (;;) {
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d6w * 4u;
        uint16_t d4w = rd16(m, a2 + 0x0910u + idx);
        uint32_t d0;

        r->d[0] = rd32(m, a2 + 0x0310u + idx);
        r->d[1] = rd32(m, a2 + 0x0610u + idx);
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w != 0u)
            wr16(m, a2 + 0x0910u + idx, (uint16_t)(d4w - 2u));
        r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x0912u + idx));
        push_long(m, r, 0x000AE018u);
        sGl_02DAC4(m, r);

        r->d[1] = 8u;
        d0 = rd32(m, a2 + 0x0310u + idx);
        d0 = (uint32_t)((int32_t)d0 >> 8);
        wr32(m, a2 + 0x0310u + idx, rd32(m, a2 + 0x0310u + idx) - d0);
        d0 = rd32(m, a2 + 0x0610u + idx);
        d0 = (uint32_t)((int32_t)d0 >> 8);
        wr32(m, a2 + 0x0610u + idx, rd32(m, a2 + 0x0610u + idx) - d0);
        r->d[0] = d0;

        d6w = (uint16_t)(d6w + 1u);
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w >= rd16(m, a4 + 0x60u)) {
            r->d[7] = set_word(r->d[7], d7w);
            goto after_loops;
        }
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = (uint32_t)d7w;
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x0AE044..0AE090  entries >= 0x80 via 0x02DDC4 */
    for (;;) {
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d6w * 4u;
        uint16_t d4w = rd16(m, a2 + 0x0910u + idx);
        uint32_t d0;

        r->d[0] = rd32(m, a2 + 0x0310u + idx);
        r->d[1] = rd32(m, a2 + 0x0610u + idx);
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w != 0u)
            wr16(m, a2 + 0x0910u + idx, (uint16_t)(d4w - 2u));
        r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x0912u + idx));
        push_long(m, r, 0x000AE06Au);
        sGl_02DDC4(m, r);

        r->d[1] = 8u;
        d0 = rd32(m, a2 + 0x0310u + idx);
        d0 = (uint32_t)((int32_t)d0 >> 8);
        wr32(m, a2 + 0x0310u + idx, rd32(m, a2 + 0x0310u + idx) - d0);
        d0 = rd32(m, a2 + 0x0610u + idx);
        d0 = (uint32_t)((int32_t)d0 >> 8);
        wr32(m, a2 + 0x0610u + idx, rd32(m, a2 + 0x0610u + idx) - d0);
        r->d[0] = d0;

        d6w = (uint16_t)(d6w + 1u);
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w >= rd16(m, a4 + 0x60u))
            break;
    }

after_loops:
    /* 0x0AE092..0AE09E */
    if (rd16(m, a4 + 0x60u) < 0x00B7u)
        wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 2u));

    /* 0x0AE09E..0AE0C0 */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer >= 0x03E7u) {
        r->d[0] = set_word(r->d[0], 0x7104u);
        r->d[1] = 0x1Eu;
        r->d[2] = 2u;
        r->a[0] = 0x000B1D2Cu;
        push_long(m, r, 0x000AE0C0u);
        if (Gl_002CCA(m, r) < 0)
            return -1;
    }

    r->a[7] = sp + 4u;                                  /* 0x0AE0C0 rts */
    return 0;
}
