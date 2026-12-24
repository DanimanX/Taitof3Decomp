/* ROM 0x002CC2: shared routine (was private in 13 files) */
#include "kk_auto.h"

/* ROM 0x002CC2: allocate a DMA slot at A5-0x28C and queue copy routine 0x002DB2 via Kk_002C70; returns 1 if queued (Z=1), 0 if full (Z=0). */
int Kk_002CC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002CC2 bsr.b $2c92 */
    (void)ret;
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x00002CC4u);                                  /* 0x002C98 move.l d1, -(a7) */
    {
        uint32_t a0 = r->a[5] - 0x028Cu;                           /* 0x002C9A lea.l -$28c(a5), a0 */
        uint16_t d1w = 0x000Fu;                                    /* 0x002C9E moveq #$f, d1 */
        int found = 0;
        for (;;) {
            if (rd32(m, a0) == 0u) {                               /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
                found = 1;
                break;
            }
            a0 += 0x12u;                                           /* 0x002CA4 lea.l $12(a0), a0 */
            d1w = (uint16_t)(d1w - 1u);                            /* 0x002CA8 dbra d1, $2ca0 */
            if (d1w == 0xFFFFu)
                break;
        }
        r->a[0] = a0;
        r->d[1] = d1w;
        r->a[7] += 4u;                                             /* 0x002CAC rts */
        if (!found) {                                              /* 0x002CC4 bne.b $2c8c */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x002C8C movem.l (a7)+, a0-a1 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 12u;                                        /* pop a0/a1 + rts */
            return 0;
        }
    }
    r->a[1] = 0x00002DB2u;                                         /* 0x002CC6 lea.l $2db2(pc), a1 */
    if (Kk_002C70(m, r) < 0)                                       /* 0x002CCA bra.w $2c70 */
        return -1;
    return 1;
}
