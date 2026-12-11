/* ROM 0x018ECE: start the companion task and initialize the scanline-effect layer. */
#include "gl_auto.h"

int Gl_018ECE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x01902Au);                         /* 0x018ECE */
    push_word(m, r, 1u);                                /* 0x018ED4 */
    push_long(m, r, 0x018EDEu);                         /* 0x018ED8 */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x018EDE */

    wr8(m, a5 - 0x5CCCu, 0x4Bu);                       /* 0x018EE0 */
    wr8(m, a5 - 0x5CCAu, 0x4Bu);                       /* 0x018EE6 */
    wr8(m, layer + 0x40u, 0u);                         /* 0x018EEC */
    wr8(m, layer + 0x41u, 0u);                         /* 0x018EF0 */
    push_long(m, r, 0x018EFAu);                         /* 0x018EF4 */
    if (Gl_013048(m, r) < 0)
        return -1;

    wr16(m, layer + 0x16u, 0x0102u);                    /* 0x018EFA */
    r->d[0] = 0x00010000u;                              /* 0x018F00 */
    r->d[1] = set_word(r->d[1], 0x8000u);               /* 0x018F06 */
    r->a[0] = 0x019094u;                               /* 0x018F0A */
    push_long(m, r, 0x018F12u);                         /* 0x018F0E */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr8(m, layer + 0x30u, 0xFFu);                      /* 0x018F12 */
    wr32(m, layer, 0x018F1Cu);                          /* 0x018F16 */
    return Gl_018F1C(m, r);                             /* 0x018F1C fallthrough */
}
