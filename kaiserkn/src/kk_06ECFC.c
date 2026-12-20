/* ROM 0x06ECFC: draw 3-digit score/time HUD sprites using player 1 ranking state at A5+0x6A72/0x6A82/0x6A7E. */
#include "kk_auto.h"

int Kk_06ECFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->a[0] = a5 + 0x6A72u;                                        /* 0x06ECFC lea.l $6a72(a5), a0 */
    r->a[1] = a5 + 0x6A82u;                                        /* 0x06ED00 lea.l $6a82(a5), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A7Eu));            /* 0x06ED04 move.w $6a7e(a5), d0 */
    push_long(m, r, 0x0006ED0Cu);                                  /* 0x06ED08 jsr $6f00c(pc) */
    rc = Kk_06F00C(m, r);
    if (rc < 0) return rc;

    r->a[7] += 4u;                                                 /* 0x06ED0C rts */
    return 0;
}
