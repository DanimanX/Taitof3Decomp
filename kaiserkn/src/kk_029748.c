/* ROM 0x029748: draw "@ 1994 TAITO CORPORATION JAPAN" and "ALL RIGHTS RESERVED" strings backwards via 0x0022B2. */
#include "kk_auto.h"

/* ROM 0x0022B2: write null-terminated inline string at (SP) backwards as words to -(A0), align return address. */
static int sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint8_t b;
    uint32_t tmp;

    for (;;) {
        b = rd8(m, a1++);                                          /* 0x0022B4 move.b (a1)+, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }                                                              /* 0x0022BA bra.b $22b4 */

    tmp = r->d[6];                                                 /* 0x0022BC exg.l d6, a1 */
    r->d[6] = a1;
    a1 = tmp;
    r->d[6] += 1u;                                                 /* 0x0022BE addq.l #$1, d6 */
    r->d[6] &= ~1u;                                                /* 0x0022C0 bclr.b #$0, d6 */
    wr32(m, r->a[7], r->d[6]);                                     /* 0x0022C4 move.l d6, (a7) */
    tmp = r->d[6];                                                 /* 0x0022C6 exg.l d6, a1 */
    r->d[6] = a1;
    r->a[1] = tmp;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

int Kk_029748(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C346u;                                         /* 0x029748 lea.l $61c346.l, a0 */
    push_long(m, r, 0x00029752u);                                  /* 0x02974E jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) {
        return -1;
    }

    r->a[0] = 0x0061C238u;                                         /* 0x029772 lea.l $61c238.l, a0 */
    push_long(m, r, 0x0002977Cu);                                  /* 0x029778 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x029790 rts */
    return 0;
}
