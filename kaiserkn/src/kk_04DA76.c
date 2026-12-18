/* ROM 0x04DA76: spawn task 0x4B with handler pointer from A2-0x08 via Kk_000CDC and set object tick to 0x047AE0. */
#include "kk_auto.h"

int Kk_04DA76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int rc;

    push_long(m, r, rd32(m, a2 - 8u));                             /* 0x04DA76 move.l -$8(a2),-(a7) */
    push_word(m, r, 0x004Bu);                                      /* 0x04DA7A move.w #$4b,-(a7) */
    push_long(m, r, 0x0004DA82u);                                  /* 0x04DA7E jsr $cdc.w */
    rc = Kk_000CDC(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 6u;                                                 /* 0x04DA82 addq.l #$6,a7 */
    wr32(m, a2 - 0x0Cu, 0x00047AE0u);                              /* 0x04DA84 move.l #$47ae0,-$c(a2) */
    r->a[7] += 4u;                                                 /* 0x04DA8C rts */
    return 0;
}
