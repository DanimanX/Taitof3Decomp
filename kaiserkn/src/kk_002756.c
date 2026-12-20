/* ROM 0x002756: clear 8 structs via 0x00276A, then zero 0x100 words at A5-0x48C */
#include "kk_auto.h"

int Kk_002756(const f3mem_t *m, f3regs_t *r)
{
    int16_t cnt;

    /* 0x002756 bsr.b $276a */
    push_long(m, r, 0x002758u);
    if (Kk_00276A(m, r) != 0)
        return -1;

    /* 0x002758 lea.l -$48c(a5), a0 */
    r->a[0] = r->a[5] - 0x48Cu;
    /* 0x00275C moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x00275E move.w #$ff, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00FFu;

    do {
        /* 0x002762 move.w d0, (a0)+ */
        wr16(m, r->a[0], (uint16_t)r->d[0]);
        r->a[0] += 2u;
        /* 0x002764 dbra d1, $2762 */
        cnt = (int16_t)((uint16_t)r->d[1] - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)cnt;
    } while (cnt != -1);

    /* 0x002768 rts */
    r->a[7] += 4u;
    return 0;
}
