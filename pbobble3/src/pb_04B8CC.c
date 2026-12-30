/* ROM 0x04B8CC: select two tilemap/attribute plane pointers A0 and A1 for plane (D0 & 3) and offset both by (A5-0x626) + 2*D1.w. */
#include "pb_auto.h"

int Pb_04B8CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x04B8CC andi.w #$3, d0 */
    uint32_t idx = d0 & 3u;
    uint32_t a0 = rd32(m, 0x0004B8F2u + idx * 4u);       /* 0x04B8D0 movea.l $4b8f2(pc, d0.w*4), a0 */
    uint32_t a1 = rd32(m, 0x0004B902u + idx * 4u);       /* 0x04B8D8 movea.l $4b902(pc, d0.w*4), a1 */
    uint32_t off = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u);
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += off;                                           /* 0x04B8E0 adda.w -$626(a5), a0 */
    a1 += off;                                           /* 0x04B8E4 adda.w -$626(a5), a1 */
    a0 += d1_ext;                                        /* 0x04B8E8 adda.w d1, a0 */
    a0 += d1_ext;                                        /* 0x04B8EA adda.w d1, a0 */
    a1 += d1_ext;                                        /* 0x04B8EC adda.w d1, a1 */
    a1 += d1_ext;                                        /* 0x04B8EE adda.w d1, a1 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                       /* 0x04B8F0 rts */
    return 0;
}
