/* ROM 0x0A67EE: if A2-0x64 is zero, queue palette fade-down command (0x4804, 0x1E, 0x10) via 0x002D44. */
#include "gl_auto.h"

int Gl_0A67EE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t flag = rd16(m, r->a[2] - 0x64u);                           /* 0x0A67EE move.w -$64(a2), d0 */

    r->d[0] = set_word(r->d[0], flag);
    if (flag == 0u) {                                                   /* 0x0A67F2 bne.b $a6806 */
        r->d[0] = set_word(r->d[0], 0x4804u);                           /* 0x0A67F4 move.w #$4804, d0 */
        r->d[1] = set_word(r->d[1], 0x001Eu);                           /* 0x0A67F8 move.w #$1e, d1 */
        r->d[2] = set_word(r->d[2], 0x0010u);                           /* 0x0A67FC move.w #$10, d2 */
        push_long(m, r, 0x000A6806u);                                   /* 0x0A6800 jsr $2d44.l */
        if (Gl_002D44(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                                      /* 0x0A6806 rts */
    return 0;
}
