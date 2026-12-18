/* ROM 0x0026BA: configure tilemap control at 0x600014 and clear 0x33F sprite/scroll entries at 0x608040 and 0x600040. */
#include "kk_auto.h"

int Kk_0026BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a0 = 0x00600014u;                      /* 0x0026BA lea.l $600014.l, a0 */
    uint16_t cnt;

    wr16(m, a0, 0x5000u);                           /* 0x0026C0 move.w #$5000, (a0)+ */
    a0 += 2u;
    wr16(m, a0, 0u);                                /* 0x0026C4 clr.w (a0) */

    a0 = 0x00608040u;                               /* 0x0026C6 lea.l $608040.l, a0 */
    cnt = 0x033Eu;                                  /* 0x0026CC move.w #$33e, d0 */
    do {
        wr16(m, a0, 0u);                            /* 0x0026D2 move.w d1, (a0) (d1=0) */
        wr32(m, a0 + 8u, 0u);                       /* 0x0026D4 move.l d1, $8(a0) */
        wr16(m, a0 - 0x8000u, 0u);                  /* 0x0026D8 move.w d1, -$8000(a0) */
        wr32(m, a0 - 0x7FF8u, 0u);                  /* 0x0026DC move.l d1, -$7ff8(a0) */
        a0 += 0x10u;                                /* 0x0026E0 lea.l $10(a0), a0 */
        cnt = (uint16_t)(cnt - 1u);                 /* 0x0026E4 dbra d0, $26d2 */
    } while (cnt != 0xFFFFu);

    r->d[0] = set_word(d0, cnt);
    r->d[1] = 0u;                                   /* 0x0026D0 moveq #$0, d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0026E8 rts */
    return 0;
}
