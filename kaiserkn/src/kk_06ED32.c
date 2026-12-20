/* ROM 0x06ED32: draw 3-digit score/time HUD sprites using player rank state at A5+0x6A77/0x6A84/0x6A80. */
#include "kk_auto.h"

int Kk_06ED32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->a[0] = a5 + 0x6A77u;                                        /* 0x06ED32 lea.l $6a77(a5), a0 */
    r->a[1] = a5 + 0x6A84u;                                        /* 0x06ED36 lea.l $6a84(a5), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A80u));            /* 0x06ED3A move.w $6a80(a5), d0 */
    push_long(m, r, 0x0006ED42u);                                  /* 0x06ED3E jsr $6f00c(pc) */
    rc = Kk_06F00C(m, r);
    if (rc < 0) return rc;

    r->a[7] += 4u;                                                 /* 0x06ED42 rts */
    return 0;
}
