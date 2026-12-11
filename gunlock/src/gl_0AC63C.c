/* ROM 0x0AC63C: set up scroll offsets and layer tilemaps for the next scene state. */
#include "gl_auto.h"

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

/* ROM 0x0B0DF0: upload the tilemap stripes for the second scene phase. */
static int sub_0B0DF0(const f3mem_t *m, f3regs_t *r)
{
    if (call_2c50(m, r, 0x2404u, 0x1Eu, 0x000B1A44u, 0x000B0E02u) < 0) /* 0x0B0DF0..0x0B0DFC */
        return -1;
    if (call_2c50(m, r, 0x2484u, 0x1Eu, 0x000B1D6Au, 0x000B0E14u) < 0) /* 0x0B0E02..0x0B0E0E */
        return -1;
    if (call_2c50(m, r, 0x2504u, 0x1Eu, 0x000B1B7Au, 0x000B0E26u) < 0) /* 0x0B0E14..0x0B0E20 */
        return -1;
    if (call_2c50(m, r, 0x2584u, 0x1Eu, 0x000B1C34u, 0x000B0E38u) < 0) /* 0x0B0E26..0x0B0E32 */
        return -1;
    if (call_2c50(m, r, 0x2604u, 0x1Eu, 0x000B1D6Au, 0x000B0E4Au) < 0) /* 0x0B0E38..0x0B0E44 */
        return -1;
    if (call_2c50(m, r, 0x2684u, 0x1Eu, 0x000B1BF6u, 0x000B0E5Cu) < 0) /* 0x0B0E4A..0x0B0E56 */
        return -1;
    if (call_2c50(m, r, 0x2704u, 0x1Eu, 0x000B1DA8u, 0x000B0E6Eu) < 0) /* 0x0B0E5C..0x0B0E68 */
        return -1;
    if (call_2c50(m, r, 0x2784u, 0x1Eu, 0x000B1D6Au, 0x000B0E80u) < 0) /* 0x0B0E6E..0x0B0E7A */
        return -1;
    if (call_2c50(m, r, 0x2804u, 0x1Eu, 0x000B1D2Cu, 0x000B0E92u) < 0) /* 0x0B0E80..0x0B0E8C */
        return -1;
    if (call_2c50(m, r, 0x2904u, 0x1Eu, 0x000B1CB0u, 0x000B0EA4u) < 0) /* 0x0B0E92..0x0B0E9E */
        return -1;
    if (call_2c50(m, r, 0x2984u, 0x1Eu, 0x000B1CEEu, 0x000B0EB6u) < 0) /* 0x0B0EA4..0x0B0EB0 */
        return -1;

    r->a[7] += 4u;                                     /* 0x0B0EB6 */
    return 0;
}

int Gl_0AC63C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 4u, 0x000AC67Eu);                     /* 0x0AC63C */
    push_long(m, r, 0x000AC648u);                      /* 0x0AC644 */
    if (sub_0B0DF0(m, r) < 0)
        return -1;

    wr32(m, 0x4000BCu, 0xFEC00000u);                   /* 0x0AC648 */
    wr32(m, 0x4000C4u, rd32(m, 0x4000C4u) - 0xFFFD0000u); /* 0x0AC652 */
    wr32(m, a4 + 0x60u, 0u);                           /* 0x0AC65C */
    wr32(m, a4 + 0x64u, 0x00D00000u);                  /* 0x0AC664 */
    wr32(m, a4 + 0x68u, 0u);                           /* 0x0AC66C */
    wr32(m, a4 + 0x6Cu, 0x01500000u);                  /* 0x0AC674 */
    r->a[7] += 4u;                                     /* 0x0AC67C */
    return 0;
}
