/* ROM 0x01296A: start of an air attack: on the ground (bit 7 of the fighter's first byte clear) it is the handler 0x0126B0;
 * in the air it goes on at 0x012970. */
#include "kk_auto.h"

int Kk_01296A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[2]) >= 0) {                                /* 0x01296A tst.b (a2) */
        r->pc = 0x0126B0u;                                             /* 0x01296C bpl.w $126b0 */
        return 0;
    }
    r->pc = 0x012970u;
    return 0;
}
