/* ROM 0x025596: write 2x2 tilemap block (0x95CC..0x95DD) at A0 and row above. */
#include "kk_auto.h"

int Kk_025596(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, a0, 0x95CCu);                                          /* 0x025596 move.w #$95cc,(a0) */
    wr16(m, a0 - 2u, 0x95CDu);                                     /* 0x02559A move.w #$95cd,-$2(a0) */
    wr16(m, a0 - 0x80u, 0x95DCu);                                  /* 0x0255A0 move.w #$95dc,-$80(a0) */
    wr16(m, a0 - 0x82u, 0x95DDu);                                  /* 0x0255A6 move.w #$95dd,-$82(a0) */
    r->a[7] += 4u;                                                 /* 0x0255AC rts */
    return 0;
}
