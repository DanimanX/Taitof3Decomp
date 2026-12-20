/* ROM 0x06ECEA: load pointers A0=A5+0x6A72, A1=A5+0x6A82 and offset D0.w=A5+0x6A7E, then call Kk_06F2A6. */
#include "kk_auto.h"

int Kk_06ECEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = a5 + 0x6A72u;                                        /* 0x06ECEA lea.l $6a72(a5), a0 */
    r->a[1] = a5 + 0x6A82u;                                        /* 0x06ECEE lea.l $6a82(a5), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A7Eu));            /* 0x06ECF2 move.w $6a7e(a5), d0 */

    push_long(m, r, 0x0006ECFAu);                                  /* 0x06ECF6 jsr $6f2a6(pc) */
    if (Kk_06F2A6(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x06ECFA rts */
    return 0;
}
