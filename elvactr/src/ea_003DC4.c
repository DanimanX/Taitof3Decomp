/* ROM 0x003DC4: check if D0 is 0x3B96, and if so, set word at A4+0x44 to 1 */
#include "ea_auto.h"

int Ea_003DC4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x003DC4 cmpi.l #$3b96, d0 */
    /* 0x003DCA bne.b $3dd2 */
    if (r->d[0] == 0x3B96u) {
        /* 0x003DCC move.w #$1, $44(a4) */
        wr16(m, r->a[4] + 0x44u, 1u);
    }
    /* 0x003DD2 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
