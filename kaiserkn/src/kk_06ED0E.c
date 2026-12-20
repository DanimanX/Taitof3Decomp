/* ROM 0x06ED0E: draw 4-character name entry/ranking string using player 1 state at A5+0x6A82/0x6A96/0x6A8E. */
#include "kk_auto.h"

int Kk_06ED0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x6A82u);      /* 0x06ED0E move.b $6a82(a5), d0 */
    r->a[1] = a5 + 0x6A96u;                                        /* 0x06ED12 lea.l $6a96(a5), a1 */
    r->a[2] = a5 + 0x6A8Eu;                                        /* 0x06ED16 lea.l $6a8e(a5), a2 */
    push_long(m, r, 0x0006ED1Eu);                                  /* 0x06ED1A jsr $6eede(pc) */
    rc = Kk_06EEDE(m, r);
    if (rc < 0) return rc;

    r->a[7] += 4u;                                                 /* 0x06ED1E rts */
    return 0;
}
