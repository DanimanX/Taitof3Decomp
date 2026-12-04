/* ROM 0x0DA2B0: classify the target height and step the movement timer. */
#include "bb_auto.h"

int Bb_0DA2B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    r->a[0] = rd32(m, obj + 0x7Cu);             /* 0x0DA2B0 */
    uint16_t target_y = rd16(m, r->a[0] + 0xAu); /* 0x0DA2B4 */
    if (rd8(m, obj + 0x6Du) & 8u)               /* 0x0DA2B8-0x0DA2BE */
        target_y = rd16(m, obj + 0x70u);       /* 0x0DA2C0 */
    uint16_t delta = (uint16_t)(target_y - rd16(m, obj + 0xAu)); /* 0x0DA2C4 */
    r->d[0] = set_word(r->d[0], delta);

    if (delta == 0u) {                          /* 0x0DA2C8 */
        wr8(m, obj + 0x6Cu, 0u);               /* 0x0DA2CA */
        wr8(m, obj + 0x66u, 0u);               /* 0x0DA2CE */
        wr8(m, obj + 0x6Fu, 2u);               /* 0x0DA2D2-0x0DA2D8 */
    } else if (delta & 0x8000u) {               /* 0x0DA2DA-0x0DA2DC */
        wr8(m, obj + 0x6Fu, 0u);               /* 0x0DA2DE-0x0DA2E2 */
    } else {
        wr8(m, obj + 0x66u, 0u);               /* 0x0DA2E4 */
        wr8(m, obj + 0x6Fu, 1u);               /* 0x0DA2E8 */
    }

    uint16_t timer = (uint16_t)(rd16(m, obj + 0x60u) - 1u);
    wr16(m, obj + 0x60u, timer);                /* 0x0DA2EE */
    if (timer & 0x8000u) {                      /* 0x0DA2F2 */
        uint16_t reload = rd16(m, obj + 0x7Au); /* 0x0DA2F4 */
        r->d[1] = set_word(r->d[1], reload);
        wr16(m, obj + 0x60u, reload);           /* 0x0DA2F8 */
        wr8(m, obj + 0x66u, 0u);               /* 0x0DA2FC */
        wr8(m, obj + 0x69u, rd8(m, obj + 0x69u) ^ 1u); /* 0x0DA300 */
    }
    r->a[7] += 4u;                             /* 0x0DA306 */
    return 0;
}
