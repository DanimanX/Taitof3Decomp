/* ROM 0x0074CC: check conditions via A3 and return -1 if all pass, else 0 */
#include "kk_auto.h"

int Kk_0074CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    /* 0x0074CC  ori.b #$0, d4 — no-op, sets Z from D4 */
    /* 0x0074D0  beq.b $74D8 — branch if D4 == 0 */
    if (r->d[4] == 0) goto check_bit2;

    /* 0x0074D2  tst.w $1A(A3) */
    if (rd16(m, a3 + 0x001A) != 0) {
        /* 0x0074D6  bne.b $74EA — not taken, fall through to rts with D0 unchanged */
        r->d[0] = 0u;
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

check_bit2:
    /* 0x0074D8  btst.b #$2, (A3) — test bit 2 of byte at A3 */
    if ((rd8(m, a3) >> 2) & 1) {
        /* 0x0074DE  bne.b $74EA — not taken, fall through to rts with D0 unchanged */
        r->d[0] = 0u;
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    /* 0x0074E0  tst.w $A6(A3) */
    if (rd16(m, a3 + 0x00A6) != 0) {
        /* 0x0074E4  bne.b $74EA — not taken, fall through to rts with D0 unchanged */
        r->d[0] = 0u;
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    /* 0x0074E6  moveq #$FF, D0 */
    r->d[0] = 0xFFFFFFFFu;

    /* 0x0074E8  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
