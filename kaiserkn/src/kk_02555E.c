/* ROM 0x02555E: draw P2 round-win 2x2 tilemap icons at 0x61CD82 and 0x61CD86 if A4+0xE4 / A4+0xE5 are non-zero. */
#include "kk_auto.h"

int Kk_02555E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;
    int rc;

    r->a[0] = 0x0061CD82u;                                         /* 0x02555E lea.l $61cd82.l,a0 */
    b = rd8(m, a4 + 0xE4u);                                        /* 0x025564 move.b $e4(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                                 /* 0x025568 bne.b $2556c */
        r->a[7] += 4u;                                             /* 0x02556A rts */
        return 0;
    }

    push_long(m, r, 0x00025570u);                                  /* 0x02556C jsr $2557e(pc) */
    rc = Kk_02557E(m, r);
    if (rc < 0) {
        return rc;
    }

    b = rd8(m, a4 + 0xE5u);                                        /* 0x025570 move.b $e5(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                                 /* 0x025574 bne.b $25578 */
        r->a[7] += 4u;                                             /* 0x025576 rts */
        return 0;
    }

    r->a[0] = 0x0061CD86u;                                         /* 0x025578 lea.l $61cd86.l,a0 */
    return Kk_02557E(m, r);                                        /* 0x02557C bra.b $2557e */
}
