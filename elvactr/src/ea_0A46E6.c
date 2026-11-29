/* ROM 0x0A46E6: initialize the text display and its timer. */
#include "ea_auto.h"

static void draw_text(const f3mem_t *m, f3regs_t *r, uint32_t src,
                      uint32_t dst, uint16_t attr, uint32_t ret)
{
    uint32_t sp = r->a[7];

    push_word(m, r, attr);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    Ea_0069F4(m, r);
    /* The shared callee mis-restores A7. Account for its RTS and the argument pop. */
    r->a[7] = sp;
}

static void init_text(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A4A1C */
    draw_text(m, r, 0x0A4E3Au, r->d[2], 5u, 0x0A4A2Eu);

    /* 0x0A4A32 */
    wr16(m, r->a[5] - 0x6100u, 0x3Cu);
    wr16(m, r->a[5] - 0x60FEu, 0u);
    r->a[7] += 4u;
}

int Ea_0A46E6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A46E6 */
    push_movem(m, r, 0x000Fu);
    r->d[2] = 0x61C086u;
    push_long(m, r, 0x0A46F4u);
    init_text(m, r);

    /* 0x0A46F4 */
    if ((int16_t)rd16(m, r->a[5] - 0x6104u) >= 0) {
        wr16(m, 0x61C082u, 0x6FCu);
        wr16(m, 0x61C084u, 0x6FDu);
        wr16(m, 0x61C086u, 0x6FEu);
        wr16(m, 0x61C088u, 0x6FFu);
        draw_text(m, r, 0x0A4ED8u, 0x61C100u, 3u, 0x0A4730u);
    }

    /* 0x0A4734 */
    for (unsigned i = 0; i < 4; ++i) {
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->a[7] += 4u;
    return 0;
}
