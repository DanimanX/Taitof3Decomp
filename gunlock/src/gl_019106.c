/* ROM 0x019106: reset layer state and run the first scrolling update. */
#include "gl_auto.h"

int Gl_019106(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];

    push_long(m, r, 0x01910Cu);                         /* 0x019106 */
    if (Gl_01306C(m, r) < 0)
        return -1;
    wr16(m, layer + 0x16u, 0x0102u);                    /* 0x01910C */
    r->d[0] = 0x00010000u;                              /* 0x019112 */
    r->d[1] = set_word(r->d[1], 0x8000u);               /* 0x019118 */
    r->a[0] = 0x019148u;                               /* 0x01911C */
    push_long(m, r, 0x019124u);                         /* 0x019120 */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, layer + 0x30u, 0xFFu);                      /* 0x019124 */
    wr32(m, layer, 0x01912Eu);                          /* 0x019128 */
    return Gl_01912E(m, r);                             /* 0x01912E fallthrough */
}
