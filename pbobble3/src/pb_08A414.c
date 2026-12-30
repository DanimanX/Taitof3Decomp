/* ROM 0x08A414: initialize an animation cursor struct (SP+8 = cursor, SP+4 = script)
 * setting cursor->script = script, cursor->timer = *(uint16_t *)script, cursor->loop = 0. */
#include "pb_auto.h"

int Pb_08A414(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a0, a1;

    wr32(m, a6, r->a[6]);                       /* 0x08A414 link.w a6,#0 */
    wr32(m, sp - 12u, r->a[0]);                 /* 0x08A418 movem.l a0-a1,-(a7) */
    wr32(m, sp - 8u, r->a[1]);
    a0 = rd32(m, a6 + 12u);                     /* 0x08A41C movea.l $c(a6),a0 */
    a1 = rd32(m, a6 + 8u);                      /* 0x08A420 movea.l $8(a6),a1 */
    wr32(m, a0 + 4u, a1);                       /* 0x08A424 move.l a1,$4(a0) */
    wr16(m, a0, rd16(m, a1));                   /* 0x08A428 move.w (a1),(a0) */
    wr16(m, a0 + 2u, 0u);                       /* 0x08A42A clr.w $2(a0) */
    /* 0x08A42E..0x08A434 movem.l (a7)+,a0-a1 ; unlk a6 ; rts */
    r->a[7] = sp + 4u;
    return 0;
}
