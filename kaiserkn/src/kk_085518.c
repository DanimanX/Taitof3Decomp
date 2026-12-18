/* ROM 0x085518: allocate palette fade task via Kk_0028AA (table 0x085978, D0=0x12700002, D1=0x20080010); decrement A2+0x0C if full. */
#include "kk_auto.h"

int Kk_085518(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] - 0x1E30u;
    int found = 0;
    int i, rc;

    r->a[0] = 0x00085978u;                                         /* 0x085518 lea.l $85978.l,a0 */
    r->d[0] = 0x12700002u;                                         /* 0x08551E move.l #$12700002,d0 */
    r->d[1] = 0x20080010u;                                         /* 0x085524 move.l #$20080010,d1 */

    for (i = 0; i < 8; i++) {
        if (rd32(m, slot) == 0u) {
            found = 1;
            break;
        }
        slot += 0x19Au;
    }

    push_long(m, r, 0x00085530u);                                  /* 0x08552A jsr $28aa.l */
    rc = Kk_0028AA(m, r);
    if (rc < 0) {
        return rc;
    }

    if (!found) {                                                  /* 0x085530 beq.b $85536 */
        wr16(m, r->a[2] + 0x0Cu, (uint16_t)(rd16(m, r->a[2] + 0x0Cu) - 1u)); /* 0x085532 subq.w #$1,$c(a2) */
    }
    r->a[7] += 4u;                                                 /* 0x085536 bra.b $85576 ; 0x085576 rts */
    return 0;
}
