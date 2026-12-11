/* ROM 0x0A60E2: advance step counter at A2-0x12, latch start/end coords, and commit active coords to A2-0x32/-0x36. */
#include "gl_auto.h"

int Gl_0A60E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)(rd16(m, a2 - 0x12u) + 1u); /* 0x0A60E2..0x0A60E6 */
    uint16_t w14 = rd16(m, a2 - 0x14u);
    uint16_t w16 = rd16(m, a2 - 0x16u);

    wr16(m, a2 - 0x12u, d0w);
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w == w14) {                                      /* 0x0A60EA..0x0A60EE */
        wr16(m, a2 - 0x18u, rd16(m, a2 - 0x2Cu));          /* 0x0A60F0 */
        wr16(m, a2 - 0x1Au, rd16(m, a2 - 0x2Eu));          /* 0x0A60F6 */
    }
    if (d0w == w16) {                                      /* 0x0A60FC..0x0A6100 */
        wr16(m, a2 - 0x1Cu, rd16(m, a2 - 0x2Cu));          /* 0x0A6102 */
        wr16(m, a2 - 0x1Eu, rd16(m, a2 - 0x2Eu));          /* 0x0A6108 */
    }

    if (d0w >= w14 && d0w >= w16) {                        /* 0x0A610E..0x0A6118 */
        uint16_t src_x, src_y;
        uint32_t x32, y32;

        wr16(m, a2 - 0x12u, 0xFFFFu);                      /* 0x0A611A */
        r->d[0] = set_word(r->d[0], w14);                  /* 0x0A6120 */
        if (w14 < w16) {                                   /* 0x0A6124..0x0A6128 */
            src_x = rd16(m, a2 - 0x1Cu);                   /* 0x0A612A */
            src_y = rd16(m, a2 - 0x1Eu);                   /* 0x0A6136 */
        } else {
            src_x = rd16(m, a2 - 0x18u);                   /* 0x0A6144 */
            src_y = rd16(m, a2 - 0x1Au);                   /* 0x0A6150 */
        }
        x32 = (uint32_t)((int32_t)(int16_t)src_x << 8);    /* 0x0A612E..0x0A6130 / 0x0A6148..0x0A614A */
        wr32(m, a2 - 0x32u, x32);                          /* 0x0A6132 / 0x0A614C */
        y32 = (uint32_t)((int32_t)(int16_t)src_y << 8);    /* 0x0A613A..0x0A613C / 0x0A6154..0x0A6156 */
        wr32(m, a2 - 0x36u, y32);                          /* 0x0A613E / 0x0A6158 */
        r->d[0] = y32;
    }

    r->a[7] += 4u;                                         /* 0x0A615C rts */
    return 0;
}
