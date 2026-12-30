/* ROM 0x00294C: clear 897 sprite slots in both sprite RAM banks (0x600030 and 0x608030), reset bank toggle and cursors via Pb_002A14. */
#include "pb_auto.h"

int Pb_00294C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a0 = 0x00600030u;                      /* 0x002950 lea.l $600030.l, a0 */
    uint32_t a1 = 0x00608030u;                      /* 0x002956 lea.l ($8000, a0), a1 */
    uint16_t d1 = 0x0380u;                          /* 0x002960 move.w #$380, d1 */
    uint32_t d0;
    int rc;

    r->a[7] = save_sp;                              /* 0x00294C movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    do {                                            /* 0x002964..0x002978 */
        wr16(m, a0, 0u);                            /* 0x002964 move.w d0, (a0) */
        wr16(m, a1, 0u);                            /* 0x002966 move.w d0, (a1) */
        wr8(m, a0 + 0x0Cu, 0u);                     /* 0x002968 move.b d0, $c(a0) */
        wr8(m, a1 + 0x0Cu, 0u);                     /* 0x00296C move.b d0, $c(a1) */
        a0 += 0x10u;                                /* 0x002970 lea.l $10(a0), a0 */
        a1 += 0x10u;                                /* 0x002974 lea.l $10(a1), a1 */
    } while (d1-- != 0u);                           /* 0x002978 dbra d1, $2964 */

    r->d[0] = 0u;
    r->d[1] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;

    wr16(m, a5 - 0x23F6u, 0x0004u);                 /* 0x00297C move.w #$4, -$23f6(a5) */
    push_long(m, r, 0x00002986u);                   /* 0x002982 bsr.w $2a14 */
    if ((rc = Pb_002A14(m, r)) < 0)
        return rc;

    d0 = rd32(m, a5 - 0x23F4u);                     /* 0x00298A move.l -$23f4(a5), d0 */
    wr32(m, a5 - 0x23F0u, d0);                      /* 0x002986..0x00298E lea -$23f0(a5), a0 ; move.l d0, (a0) */
    wr32(m, a5 - 0x23ECu, d0 + 0x00008000u);        /* 0x002990..0x002996 addi.l #$8000, d0 ; move.l d0, $4(a0) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x00299A movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x00299E rts */
    return 0;
}
