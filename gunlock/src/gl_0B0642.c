/* ROM 0x0B0642: Initialize ending credits object state and upload 3 blank palette rows via 0x002C50. */
#include "gl_auto.h"

int Gl_0B0642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x000B06A4u);                       /* 0x0B0642 */
    wr16(m, a4 + 0x68u, 0u);                                /* 0x0B064A */
    wr16(m, a4 + 0x70u, 0u);                                /* 0x0B064E */
    wr32(m, a4 + 0x60u, 0x000B07ECu);                       /* 0x0B0652 */

    r->a[0] = 0x000B07B0u;                                  /* 0x0B065A */
    wr16(m, a4 + 0x6Au, rd16(m, r->a[0]));                  /* 0x0B0660 */
    r->a[0] += 2u;
    wr32(m, a4 + 0x6Cu, rd32(m, r->a[0]));                  /* 0x0B0664 */
    r->a[0] += 4u;
    wr32(m, a4 + 0x64u, r->a[0]);                           /* 0x0B0668 */

    static const struct {
        uint16_t dst;
        uint32_t ret;
    } rows[3] = {
        { 0x0404u, 0x000B067Eu }, /* 0x0B066C */
        { 0x0444u, 0x000B0690u }, /* 0x0B067E */
        { 0x0484u, 0x000B06A2u }, /* 0x0B0690 */
    };
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[0] = set_word(r->d[0], rows[i].dst);
        r->d[1] = 0x0Eu;
        r->a[0] = 0x000B1D6Au;
        push_long(m, r, rows[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                          /* 0x0B06A2 rts */
    return 0;
}
