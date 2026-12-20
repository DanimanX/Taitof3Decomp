/* ROM 0x06ED44: draw 4-character name entry/ranking string using state at A5+0x6A84/0x6A9E/0x6A92. */
#include "kk_auto.h"

int Kk_06ED44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x6A84u);      /* 0x06ED44 move.b $6a84(a5), d0 */
    r->a[1] = a5 + 0x6A9Eu;                                        /* 0x06ED48 lea.l $6a9e(a5), a1 */
    r->a[2] = a5 + 0x6A92u;                                        /* 0x06ED4C lea.l $6a92(a5), a2 */
    push_long(m, r, 0x0006ED54u);                                  /* 0x06ED50 jsr $6eede(pc) */
    rc = Kk_06EEDE(m, r);
    if (rc < 0) return rc;

    r->a[7] += 4u;                                                 /* 0x06ED54 rts */
    return 0;
}
