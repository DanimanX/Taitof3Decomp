/* ROM 0x0A2D66: clear +0x3A/+0x3C words on player 1 (0x413410) and/or player 2 (0x413510) objects when input bit 3 is clear. */
#include "pb_auto.h"

int Pb_0A2D66(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, 0x0041F836u) & 0x08u) == 0u) {      /* 0x0A2D66..0x0A2D6E btst.b #$3,$41f836.l ; bne.b $a2d7e */
        r->a[0] = 0x00413410u;                      /* 0x0A2D70 lea.l $413410.l,a0 */
        wr16(m, r->a[0] + 0x3Au, 0u);               /* 0x0A2D76 clr.w $3a(a0) */
        wr16(m, r->a[0] + 0x3Cu, 0u);               /* 0x0A2D7A clr.w $3c(a0) */
    }
    if ((rd8(m, 0x0041F837u) & 0x08u) == 0u) {      /* 0x0A2D7E..0x0A2D86 btst.b #$3,$41f837.l ; bne.b $a2d96 */
        r->a[0] = 0x00413510u;                      /* 0x0A2D88 lea.l $413510.l,a0 */
        wr16(m, r->a[0] + 0x3Au, 0u);               /* 0x0A2D8E clr.w $3a(a0) */
        wr16(m, r->a[0] + 0x3Cu, 0u);               /* 0x0A2D92 clr.w $3c(a0) */
    }
    r->a[7] += 4u;                                  /* 0x0A2D96 rts */
    return 0;
}
