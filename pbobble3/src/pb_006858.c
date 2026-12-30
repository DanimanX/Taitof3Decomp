/* ROM 0x006858: write D1.w into A1-relative table slot indexed by A5-0x586 (<=15 at +0x80, >15 masked &0xF at +0x200). */
#include "pb_auto.h"

int Pb_006858(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint16_t d0w = rd16(m, a5 - 0x0586u);           /* 0x006858 move.w -$586(a5),d0 */
    uint16_t d1w = (uint16_t)r->d[1];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if ((int16_t)d0w <= 15) {                       /* 0x00685C..0x006860 cmpi.w #$f,d0 ; bgt.w $686e */
        /* 0x006864 move.w d1,$80(a1,d0.w*2) */
        wr16(m, a1 + 0x0080u + (uint32_t)((int32_t)(int16_t)d0w * 2), d1w);
    } else {
        d0w &= 0x000Fu;                             /* 0x00686E andi.w #$f,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        /* 0x006872 move.w d1,$200(a1,d0.w*2) */
        wr16(m, a1 + 0x0200u + (uint32_t)((int32_t)(int16_t)d0w * 2), d1w);
    }

    r->a[7] += 4u;                                  /* 0x006878 rts */
    return 0;
}
