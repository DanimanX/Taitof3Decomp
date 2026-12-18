/* ROM 0x0076F6: update object facing bit (a2+0x0C bit 0) toward target (a2+0x6C) and clear a2+0 bit 3. */
#include "kk_auto.h"

int Kk_0076F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1 = rd32(m, a2 + 0x6Cu);                             /* 0x0076F6 movea.l $6c(a2),a1 */
    uint16_t d0_w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a1 + 4u)); /* 0x0076FA..0x0076FE move.w $4(a2),d0 ; sub.w $4(a1),d0 */

    if (d0_w != 0u) {                                              /* 0x007702 beq.b $7720 */
        if ((d0_w & 0x8000u) == 0u)                                /* 0x007704 bmi.b $7714 */
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));  /* 0x007706 bset.b #$0,$c(a2) */
        else
            wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u)); /* 0x007714 bclr.b #$0,$c(a2) */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x08u));                /* 0x00770C / 0x00771A bclr.b #$3,$0(a2) */
    }

    r->a[1] = a1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    r->a[7] += 4u;                                                 /* 0x007712 / 0x007720 rts */
    return 0;
}
