/* ROM 0x092892: Test a chain of points built from signed component offsets. */
#include "gl_auto.h"

int Gl_092892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 0x28u, rd32(m, object + 8u));      /* 0x092892 */
    wr32(m, object + 0x2Cu, rd32(m, object + 0xCu));    /* 0x092898 */
    r->a[3] = object + 0x80u;                          /* 0x09289E */
    r->d[7] = set_word(r->d[7], 15u);                  /* 0x0928A2 */
    do {
        uint32_t component = r->a[3];
        if (rd8(m, component + 6u) != 0u)             /* 0x0928A6..0x0928AA */
            break;
        uint32_t dx = (uint32_t)(int16_t)rd16(m, component); /* 0x0928AC, 0x0928B2 */
        uint32_t dy = (uint32_t)(int16_t)rd16(m, component + 2u); /* 0x0928AE, 0x0928B4 */
        wr32(m, object + 0x28u, rd32(m, object + 0x28u) + dx); /* 0x0928B6 */
        wr32(m, object + 0x2Cu, rd32(m, object + 0x2Cu) + dy); /* 0x0928BA */
        r->d[0] = rd32(m, object + 0x28u);             /* 0x0928BE */
        r->d[1] = rd32(m, object + 0x2Cu);             /* 0x0928C2 */
        push_long(m, r, 0x0928CCu);                    /* 0x0928C6 */
        if (Gl_0258D8(m, r) != 0)
            return -1;
        r->a[3] += 8u;                                /* 0x0928CC */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x0928CE */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                                    /* 0x0928D2 */
    return 0;
}
