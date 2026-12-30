/* ROM 0x0AB20E: draw "CONTINUE <N>" string selected by RAM_41F85B at (8, 0) via Pb_0A9C68. */
#include "pb_auto.h"

int Pb_0AB20E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    r->d[1] = set_word(r->d[1], 0x0008u);           /* 0x0AB20E move.w #$8, d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB212 move.w #$0, d2 */
    d0 = (uint32_t)rd8(m, 0x0041F85Bu);             /* 0x0AB216-0x0AB218 moveq #$0, d0 ; move.b $41f85b.l, d0 */
    r->d[0] = d0;
    /* 0x0AB21E movea.l $ab22a(pc, d0.w*4), a1 ; 0x0AB222-0x0AB224 nop ; nop */
    r->a[1] = rd32(m, 0x000AB22Au + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    return Pb_0A9C68(m, r);                         /* 0x0AB226 bra.w $a9c68 */
}
