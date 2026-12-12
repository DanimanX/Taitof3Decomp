/* ROM 0x0043F8: Discard the previous argument and stop tasks 1, 11, 17 and 12. */
#include "gl_auto.h"

int Gl_0043F8(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t tasks[] = {1,11,17,12};
    r->a[7] += 2; /* 0x0043F8 */
    for (unsigned i=0; i<4; ++i) {
        push_word(m,r,tasks[i]); /* 0x0043FA, 0x004406, 0x004412, 0x00441E */
        push_long(m,r,0x004404+12*i); /* 0x0043FE, 0x00440A, 0x004416, 0x004422 */
        if (Gl_001576(m,r)<0) return -1;
        r->a[7] += 2; /* 0x004404, 0x004410, 0x00441C, 0x004428 */
    }
    r->pc = 0x00442A; /* stop at the enclosing routine's RTS */
    return 0;
}
