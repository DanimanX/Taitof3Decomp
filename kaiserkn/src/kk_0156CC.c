/* ROM 0x0156CC: attack of a fighter: in the air it is the handler 0x0159AE; on the ground it calls 0x006A32 and goes on at
 * 0x0156DA (kk_0156DA.c). */
#include "kk_auto.h"

int Kk_0156CC(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) {                             /* 0x0156CC btst.b #$7, $0(a2) */
        r->pc = 0x0159AEu;                                             /* 0x0156D2 bne.w $159ae */
        return 0;
    }
    push_long(m, r, 0x0156DAu);                                        /* 0x0156D6 jsr $6a32.w */
    r->pc = 0x006A32u;
    return 0;
}
