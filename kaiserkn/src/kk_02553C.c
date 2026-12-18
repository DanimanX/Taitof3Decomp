/* ROM 0x02553C: draw P1 round-win 2x2 tilemap icons at 0x61CDCE and 0x61CDCA if A3+0xE4 / A3+0xE5 are non-zero. */
#include "kk_auto.h"

int Kk_02553C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint8_t b;
    int rc;

    r->a[0] = 0x0061CDCEu;                                         /* 0x02553C lea.l $61cdce.l,a0 */
    b = rd8(m, a3 + 0xE4u);                                        /* 0x025542 move.b $e4(a3),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                                 /* 0x025546 bne.b $2554a */
        r->a[7] += 4u;                                             /* 0x025548 rts */
        return 0;
    }

    push_long(m, r, 0x0002554Eu);                                  /* 0x02554A jsr $25596(pc) */
    rc = Kk_025596(m, r);
    if (rc < 0) {
        return rc;
    }

    b = rd8(m, a3 + 0xE5u);                                        /* 0x02554E move.b $e5(a3),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                                 /* 0x025552 bne.b $25556 */
        r->a[7] += 4u;                                             /* 0x025554 rts */
        return 0;
    }

    r->a[0] = 0x0061CDCAu;                                         /* 0x025556 lea.l $61cdca.l,a0 */
    return Kk_025596(m, r);                                        /* 0x02555C bra.b $25596 */
}
