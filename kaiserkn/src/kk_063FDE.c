/* ROM 0x063FDE: allocate palette fade task via Kk_0028AA with table 0x0A2C40, D0=0x8620001F, D1=0x10FF0010. */
#include "kk_auto.h"

int Kk_063FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;                                   /* 0x063FDE movem.l d0-d1/a0,-(a7) */
    int rc;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->a[0]);

    r->d[0] = 0x8620001Fu;                                         /* 0x063FE2 move.l #$8620001f,d0 */
    r->d[1] = 0x10FF0010u;                                         /* 0x063FE8 move.l #$10ff0010,d1 */
    r->a[0] = 0x000A2000u + 0x0C40u;                               /* 0x063FEE..0x063FF4 lea.l $a2000.l,a0 ; adda.w #$c40,a0 */
    push_long(m, r, 0x00063FFEu);                                  /* 0x063FF8 jsr $28aa.l */
    rc = Kk_0028AA(m, r);
    if (rc < 0) {
        return rc;
    }

    sp = r->a[7];                                                  /* 0x063FFE movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                                 /* 0x064002 rts */
    return 0;
}
