/* ROM 0x06F964: queue a palette rotation at 0x443104 every two frames. */
#include "kk_auto.h"

int Kk_06F964(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x06F964u: goto L_06F964;
    case 0x06F96Cu: goto L_06F96C;
    default: return -1;
    }

L_06F96C:
    r->a[7] += 2u;                                               /* 0x06F96C */
    r->a[1] = 0x443104u;                                         /* 0x06F96E */
    r->d[0] = 13u;                                               /* 0x06F974 */
    push_long(m, r, 0x06F97Au);                                  /* 0x06F976 */
    if (Kk_002D2C(m, r) < 0) return -1;
    /* 0x06F97A bra.b $6f964 */
L_06F964:
    push_word(m, r, 2u);                                         /* 0x06F964 */
    push_long(m, r, 0x06F96Cu);                                  /* 0x06F968 */
    r->pc = 0x000A86u;
    return 0;
}
