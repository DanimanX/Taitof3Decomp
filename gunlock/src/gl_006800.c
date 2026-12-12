/* ROM 0x006800: Advance the configuration option and redraw the menu and cursor. */
#include "gl_auto.h"

int Gl_006800(const f3mem_t *m, f3regs_t *r)
{
    uint8_t next = (uint8_t)(r->d[0] + 1u);             /* 0x006800 */
    r->d[0] = (r->d[0] & ~255u) | next;
    if (next >= rd8(m, r->a[5] - 0x5D4Au))             /* 0x006802, 0x006806 */
        next = 0;                                       /* 0x00682E, 0x006832 */
    wr8(m, r->a[5] - 0x5D48u, next);                   /* 0x006808, 0x00680C */
    push_long(m, r, 0x6878u);                           /* 0x006874 */
    if (Gl_00687C(m, r) < 0) return -1;
    push_long(m, r, 0x644Cu);                           /* 0x006878, 0x006448 */
    if (Gl_006ED0(m, r) < 0) return -1;
    r->pc = 0x644Cu;                                    /* before the frame wait */
    return 0;
}
