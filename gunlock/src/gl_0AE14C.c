/* ROM 0x0AE14C: Tick 182 particle sprites at 0x41BA08 (128 via 0x02DB84, 54 via 0x02DE84), advance fade threshold A4+0x60, fade palette at 0x4EF, and clear at > 0x590. */
#include "gl_auto.h"

/* ROM 0x02DB84: queue a 20-byte sprite record (handler 0x03257E) into 0x407F7C..0x408982. */
static void sGl_02DB84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0084u);

    if (a1 >= 0x00408982u) {
        /* 0x02DBB6 (no capture reaches it yet, not counted) */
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
    wr32(m, a1 + 0x10u, 0x0003257Eu);
    a1 += 0x14u;
    r->a[1] = a1;
    wr32(m, a5 - 0x0084u, a1);
    r->a[7] += 4u;
}

int Gl_0AE14C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    uint32_t a2;
    uint16_t d6w, d7w;

    /* 0x0AE14C..0AE158 */
    if (timer > 0x0590u) {
        push_word(m, r, 0x0034u);
        push_long(m, r, 0x000AE242u);
        if (Gl_0B57D2(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        wr16(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0AE15C..0AE16C */
    r->d[2] = set_word(r->d[2], 0x0114u);
    d7w = 0x007Fu;
    a2 = 0x0041BA08u;
    r->a[2] = a2;
    r->d[3] = set_word(r->d[3], 0x01CAu);
    d6w = 0u;

    /* 0x0AE16E..0AE1AC  first 128 entries via 0x02DB84 */
    for (;;) {
        uint32_t rec = a2 + (uint32_t)(int32_t)(int16_t)d6w;
        uint16_t d4w = 0x00FFu & rd16(m, rec + 0x1Au);
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w != 0u) {
            uint32_t vx, vy;
            r->d[0] = rd32(m, rec + 0x08u);
            r->d[1] = rd32(m, rec + 0x0Cu);
            r->d[5] = set_word(r->d[5], rd16(m, rec + 0x18u));
            r->a[0] = rd32(m, rec + 0x1Cu);
            push_long(m, r, 0x000AE18Eu);
            sGl_02DB84(m, r);

            vx = rd32(m, rec + 0x10u);
            vy = rd32(m, rec + 0x14u);
            r->d[0] = vx;
            r->d[1] = vy;
            wr32(m, rec + 0x08u, rd32(m, rec + 0x08u) + vx);
            wr32(m, rec + 0x0Cu, rd32(m, rec + 0x0Cu) + vy);
            if (d6w < rd16(m, a4 + 0x60u))
                wr16(m, rec + 0x1Au, (uint16_t)(rd16(m, rec + 0x1Au) + 8u));
        }
        d6w = (uint16_t)(d6w + 0x0020u);
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x0AE1B0..0AE1F4  remaining 54 entries via 0x02DE84 */
    d7w = 0x0035u;
    for (;;) {
        uint32_t rec = a2 + (uint32_t)(int32_t)(int16_t)d6w;
        uint16_t d4w = 0x00FFu & rd16(m, rec + 0x1Au);
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w != 0u) {
            uint32_t vx, vy;
            r->d[0] = rd32(m, rec + 0x08u);
            r->d[1] = rd32(m, rec + 0x0Cu);
            r->d[5] = set_word(r->d[5], rd16(m, rec + 0x18u));
            r->a[0] = rd32(m, rec + 0x1Cu);
            push_long(m, r, 0x000AE1D6u);
            if (Gl_02DE84(m, r) < 0)
                return -1;

            vx = rd32(m, rec + 0x10u);
            vy = rd32(m, rec + 0x14u);
            r->d[0] = vx;
            r->d[1] = vy;
            wr32(m, rec + 0x08u, rd32(m, rec + 0x08u) + vx);
            wr32(m, rec + 0x0Cu, rd32(m, rec + 0x0Cu) + vy);
            if (d6w < rd16(m, a4 + 0x60u))
                wr16(m, rec + 0x1Au, (uint16_t)(rd16(m, rec + 0x1Au) + 4u));
        }
        d6w = (uint16_t)(d6w + 0x0020u);
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[6] = (uint32_t)d6w;
    r->d[7] = (uint32_t)d7w;

    /* 0x0AE1F8..0AE236 */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 0x0080u));
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer < 0x04EFu) {
        r->d[0] = set_word(r->d[0], 0x7284u);
        r->d[1] = 0x1Eu;
        r->d[2] = 2u;
        r->a[0] = 0x000B1D6Au;
        push_long(m, r, 0x000AE220u);
        if (Gl_002CCA(m, r) < 0)
            return -1;
    } else {
        r->d[0] = set_word(r->d[0], 0x7284u);
        r->d[1] = 0x1Eu;
        r->d[2] = 2u;
        r->a[0] = 0x000B1D2Cu;
        push_long(m, r, 0x000AE236u);
        if (Gl_002CCA(m, r) < 0)
            return -1;
    }

    r->a[7] = sp + 4u;
    return 0;
}
