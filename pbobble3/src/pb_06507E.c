/* ROM 0x06507E: initialize both sprite RAM banks (0x600000 and 0x608000, 2048 entries each) and reset sprite manager state at A5+0x1DDA..0x1DEE. */
#include "pb_auto.h"

int Pb_06507E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = 0x00600000u;                      /* 0x065082 lea.l $600000.l, a0 */
    uint32_t a1 = a0 + 0x00008000u;                 /* 0x065088 lea.l $8000(a0), a1 */
    uint16_t d0w = 0x07FFu;                         /* 0x065090 move.w #$7ff, d0 */

    r->a[7] = save_sp;                              /* 0x06507E movem.l d0/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);
    wr32(m, save_sp + 8u, r->a[1]);

    do {                                            /* 0x065094..0x0650E4 */
        wr16(m, a0 + 0x00u, 0u);                    /* 0x065094 clr.w (a0) */
        wr16(m, a1 + 0x00u, 0u);                    /* 0x065096 clr.w (a1) */
        wr16(m, a0 + 0x02u, 0xFFFFu);               /* 0x065098 move.w #$ffff, $2(a0) */
        wr16(m, a1 + 0x02u, 0xFFFFu);               /* 0x06509E move.w #$ffff, $2(a1) */
        wr16(m, a0 + 0x04u, 0x0FF0u);               /* 0x0650A4 move.w #$ff0, $4(a0) */
        wr16(m, a1 + 0x04u, 0x0FF0u);               /* 0x0650AA move.w #$ff0, $4(a1) */
        wr16(m, a0 + 0x06u, 0x0FF0u);               /* 0x0650B0 move.w #$ff0, $6(a0) */
        wr16(m, a1 + 0x06u, 0x0FF0u);               /* 0x0650B6 move.w #$ff0, $6(a1) */
        wr16(m, a0 + 0x08u, 0u);                    /* 0x0650BC clr.w $8(a0) */
        wr16(m, a1 + 0x08u, 0u);                    /* 0x0650C0 clr.w $8(a1) */
        wr16(m, a0 + 0x0Au, 0u);                    /* 0x0650C4 clr.w $a(a0) */
        wr16(m, a1 + 0x0Au, 0u);                    /* 0x0650C8 clr.w $a(a1) */
        wr16(m, a0 + 0x0Cu, 0u);                    /* 0x0650CC clr.w $c(a0) */
        wr16(m, a1 + 0x0Cu, 0u);                    /* 0x0650D0 clr.w $c(a1) */
        wr16(m, a0 + 0x0Eu, 0u);                    /* 0x0650D4 clr.w $e(a0) */
        wr16(m, a1 + 0x0Eu, 0u);                    /* 0x0650D8 clr.w $e(a1) */
        a0 += 0x10u;                                /* 0x0650DC lea.l $10(a0), a0 */
        a1 += 0x10u;                                /* 0x0650E0 lea.l $10(a1), a1 */
    } while (d0w-- != 0u);                          /* 0x0650E4 dbra d0, $65094 */

    wr32(m, a5 + 0x1DE6u, 0x00600310u);             /* 0x0650E8 move.l #$600310, $1de6(a5) */
    wr32(m, a5 + 0x1DEAu, 0x00600310u);             /* 0x0650F0 move.l #$600310, $1dea(a5) */
    wr32(m, a5 + 0x1DEEu, 0x00608310u);             /* 0x0650F8 move.l #$608310, $1dee(a5) */
    wr32(m, a5 + 0x1DDAu, 0u);                      /* 0x065100 clr.l $1dda(a5) */
    wr32(m, a5 + 0x1DDEu, 0u);                      /* 0x065104 clr.l $1dde(a5) */
    wr16(m, a5 + 0x1DE2u, rd16(m, a5 + 0x1DE2u) & 0xFFEDu); /* 0x065108 andi.w #$ffed, $1de2(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x06510E movem.l (a7)+, d0/a0-a1 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x065112 rts */
    return 0;
}
