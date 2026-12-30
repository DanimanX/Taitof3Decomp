/* ROM 0x099E66: enqueue a null-terminated list of palette transfers (A0) starting at palette slot A4+0x22 via Pb_002E0E. */
#include "pb_auto.h"

int Pb_099E66(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = rd16(m, r->a[4] + 0x22u);        /* 0x099E66 move.w $22(a4),d1 */
    int rc;

    r->d[1] = set_word(r->d[1], d1w);
    for (;;) {
        uint32_t d2 = rd32(m, r->a[0]);             /* 0x099E6A move.l (a0)+,d2 */
        r->a[0] += 4u;
        r->d[2] = d2;
        if (d2 == 0u) {                             /* 0x099E6C beq.b $99e84 */
            break;
        }
        push_word(m, r, 0x0010u);                   /* 0x099E6E move.w #$10,-(a7) */
        push_word(m, r, d1w);                       /* 0x099E72 move.w d1,-(a7) */
        push_long(m, r, d2);                        /* 0x099E74 move.l d2,-(a7) */
        push_long(m, r, 0x00099E7Cu);               /* 0x099E76 jsr $2e0e.l */
        if ((rc = Pb_002E0E(m, r)) < 0) return rc;
        r->a[7] += 8u;                             /* 0x099E7C lea.l $8(a7),a7 */
        d1w = (uint16_t)(d1w + 1u);                 /* 0x099E80 addq.w #$1,d1 */
        r->d[1] = set_word(r->d[1], d1w);
    }
    r->a[7] += 4u;                                  /* 0x099E84 rts */
    return 0;
}
