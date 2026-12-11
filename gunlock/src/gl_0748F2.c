/* ROM 0x0748F2: advance active trail slots and emit their sprite words. */
#include "gl_auto.h"

int Gl_0748F2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0748F2, 0x0748F6: sprite buffer limit */
    r->a[1] = rd32(m, r->a[5] + 0x6204u) + 0x200u;
    /* 0x0748FA, 0x074900, 0x074904, 0x074908: tile and scroll offsets */
    r->d[4] = set_word(r->d[4], rd16(m, 0x0CF920u));
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x46u));
    r->d[6] = (uint32_t)((int32_t)rd32(m, r->a[5] - 0x2968u) >> 8);
    /* 0x07490A, 0x07490E: 32 slots */
    r->a[3] = r->a[4] + 0x60u;
    r->d[7] = 31u;
    do {
        uint32_t slot = r->a[3];
        /* 0x074910, 0x074912, 0x074916, 0x074918: skip inactive or full */
        if (rd8(m, slot) != 0u && r->a[0] > r->a[1]) {
            /* 0x07491C, 0x074920, 0x074924, 0x074928: animation table */
            uint16_t frame = rd16(m, slot + 6u) + 1u;
            wr16(m, slot + 6u, frame);
            r->a[2] = rd32(m, 0x0749DCu + (frame & 3u) * 4u);
            /* 0x07492E, 0x074930, 0x074934, 0x074938, 0x07493A,
             * 0x07493C, 0x07493E, 0x074940: five words per angular sector */
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      ((uint8_t)(rd8(m, slot + 1u) + 8u) >> 4);
            r->a[2] += (uint16_t)r->d[1] * 10u;
            /* 0x074944, 0x074946, 0x074948, 0x07494A: template and age */
            uint16_t attr = rd16(m, r->a[2]);
            r->a[2] += 2u;
            r->d[0] = rd8(m, slot);
            r->d[1] = 0;
            /* 0x07494C, 0x074950, 0x074952, 0x074954: age-dependent palette */
            if (r->d[0] < 15u) {
                wr8(m, slot, (uint8_t)(r->d[0] + 1u));
                attr = (attr & 0xFF00u) | rd8(m, 0x0749CCu + r->d[0]);
            }
            /* 0x074958: add the palette offset to the low byte */
            attr = (attr & 0xFF00u) | (uint8_t)(attr + r->d[5]);
            r->d[2] = set_word(r->d[2], attr);
            /* 0x07495A–0x074998: three tile/attribute pairs and final attribute */
            static const uint16_t control[] = {0x7400, 0xCC00, 0x7C00, 0x0800};
            for (unsigned i = 0; i < 3; ++i) {
                r->a[0] -= 8u;
                wr16(m, r->a[0], (uint16_t)(control[i] + attr));
                r->a[0] -= 8u;
                uint16_t tile = rd16(m, r->a[2]) + (uint16_t)r->d[4];
                wr16(m, r->a[0], tile);
                r->a[2] += 2u;
            }
            r->a[0] -= 8u;
            wr16(m, r->a[0], (uint16_t)(control[3] + attr));
            /* 0x07499A–0x0749B6: coordinates wrapped to 12 bits */
            uint16_t x = (rd16(m, slot + 2u) - (uint16_t)r->d[6] - 16u) & 0xFFFu;
            uint16_t y = (rd16(m, slot + 4u) - 16u) & 0xFFFu;
            r->a[0] -= 2u;
            wr16(m, r->a[0], x);
            r->a[0] -= 2u;
            wr16(m, r->a[0], y);
            /* 0x0749B8, 0x0749BA, 0x0749BC, 0x0749BE, 0x0749C0 */
            r->d[0] = 0;
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0);
            r->d[3] = set_word(r->d[3], rd16(m, r->a[2]) + (uint16_t)r->d[4]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[3]);
        }
        /* 0x0749C2, 0x0749C6 */
        r->a[3] += 8u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    /* 0x0749CA */
    r->a[7] += 4u;
    return 0;
}
