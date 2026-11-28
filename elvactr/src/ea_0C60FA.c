/* ROM 0x0C60FA: apply vertical scroll velocity and update the scroll limits. */
#include "ea_auto.h"

int Ea_0C60FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], position = a5 + 0x1BACu;
    uint32_t velocity = a5 + 0x1BB0u;
    uint32_t d0 = r->d[0];
    uint16_t y = rd16(m, position);

    /* 0x0C60FA: latch the old position and reset the two edge flags. */
    wr16(m, a5 + 0x1BFAu, y);
    wr16(m, a5 + 0x1BD8u, 0xFFFFu);
    if (rd16(m, a5 + 0x1BC0u)) {                 /* 0x0C61C2 */
        d0 = rd32(m, velocity);
        uint32_t next = rd32(m, position) + d0;
        wr32(m, position, next);
        if ((int32_t)next < 0)
            wr32(m, position, 0);
    } else {
        int16_t lower = (int16_t)rd16(m, a5 + 0x1C06u);
        if ((int16_t)y >= lower) {                 /* 0x0C6118 */
            d0 = rd32(m, velocity);
            wr32(m, position, rd32(m, position) + d0);
            if ((int16_t)rd16(m, position) <= lower) {
                wr8(m, a5 + 0x1BD9u, 0);
                d0 = (uint32_t)(uint16_t)lower << 16;
                wr32(m, position, d0);
            }
            int16_t upper = (int16_t)rd16(m, a5 + 0x1C08u);
            if ((int16_t)rd16(m, position) >= upper) {
                wr8(m, a5 + 0x1BD8u, 0);
                d0 = (uint32_t)(uint16_t)upper << 16;
                wr32(m, position, d0);
            }
        } else {                                   /* 0x0C6156 */
            wr8(m, a5 + 0x1BD9u, 0);
            d0 = rd32(m, velocity);
            if ((int32_t)d0 < 0 &&
                ((int16_t)rd16(m, a5 + 0x1BD6u) >= 0 ||
                 (int16_t)rd16(m, a5 + 0x1BE6u) >= 0))
                d0 = 0;
            wr32(m, position, rd32(m, position) + d0);
        }
    }

    /* 0x0C6172: apply the final limit and advance the scroll watermark. */
    y = rd16(m, position);
    uint16_t limit = rd16(m, a5 + 0x1C00u);
    uint16_t reached = (int16_t)y >= (int16_t)limit ? 0xFFFFu : 0u;
    if (reached) {
        d0 = (uint32_t)limit << 16;
        wr32(m, position, d0);
    }
    r->d[1] = set_word(r->d[1], reached);
    wr16(m, a5 + 0x1BCEu, reached);
    y = rd16(m, position);
    uint16_t old = rd16(m, a5 + 0x1BFCu);
    d0 = set_word(d0, (int16_t)y <= (int16_t)old ? 0xFFFFu : 0u);
    wr16(m, a5 + 0x1C3Cu, d0);
    if (!(uint16_t)d0) {
        wr16(m, a5 + 0x1BFEu, old);
        wr16(m, a5 + 0x1BFCu, y);
        d0 = set_word(d0, y - old - 1u);
        wr16(m, a5 + 0x1C3Au, d0);
    }
    wr32(m, velocity, 0);
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0C61C0 */
    return 0;
}
