/* ROM 0x0B4774: compute bonus score/time via Pb_0B478A and add bonus at 0x41F6C4 to player score (A0+0x78) via Pb_0B4752. */
#include "pb_auto.h"

int Pb_0B4774(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    int rc;

    r->a[7] = save_sp;                              /* 0x0B4774 movem.l a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    push_long(m, r, 0x000B477Cu);                   /* 0x0B4778 bsr.w $b478a */
    if ((rc = Pb_0B478A(m, r)) < 0) {
        return rc;
    }

    r->a[2] = 0x0041F6C4u;                          /* 0x0B477C lea.l $41f6c4.l, a2 */
    push_long(m, r, 0x000B4784u);                   /* 0x0B4782 bsr.b $b4752 */
    if ((rc = Pb_0B4752(m, r)) < 0) {
        return rc;
    }

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0B4784 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u + 4u;                   /* 0x0B4788 rts */
    return 0;
}
