/* ROM 0x08C8C4: clear the 4-slot callback table at A5+0x2E1C via 0x08C950. */
#include "pb_auto.h"

/* ROM 0x08C950: clear the callback longword at +0 of each of the 4 slots (stride 0x30) at A5+0x2E1C. */
static int sub_08C950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[5] + 0x2E1Cu;                /* 0x08C950 lea.l $2e1c(a5), a4 */
    uint16_t d7 = 3u;                               /* 0x08C954 move.w #$3, d7 */

    do {
        wr32(m, a4, 0u);                            /* 0x08C958 clr.l (a4) */
        a4 += 0x30u;                                /* 0x08C95A lea.l $30(a4), a4 */
        d7 = (uint16_t)(d7 - 1u);                   /* 0x08C95E dbra d7, $8c958 */
    } while (d7 != 0xFFFFu);

    r->a[4] = a4;
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                  /* 0x08C962 rts */
    return 0;
}

int Pb_08C8C4(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0008C8C8u);                   /* 0x08C8C4 jsr $8c950(pc) */
    if ((rc = sub_08C950(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x08C8C8 rts */
    return 0;
}
