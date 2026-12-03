/* ROM 0x0CE9F2: integrate parabolic vertical motion: take signed word
 * A6+0x72 << 8, add it to 32-bit A6+0x68 and A6+0x72, then add A6+0x68
 * to Y position A6+0xA (leaving D0 = A6+0x68). */
#include "bb_auto.h"

int Bb_0CE9F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int32_t s = (int32_t)(int16_t)rd16(m, a6 + 0x72u); /* 0x0CE9F2..0x0CE9F8 */
    uint32_t step = (uint32_t)(s << 8);         /* 0x0CE9FA asl.l #$8,d0 */
    uint32_t vy = rd32(m, a6 + 0x68u) + step;   /* 0x0CE9FC add.l d0,$68(a6) */

    wr32(m, a6 + 0x68u, vy);
    wr32(m, a6 + 0x72u, rd32(m, a6 + 0x72u) + step); /* 0x0CEA00 add.l d0,$72(a6) */
    r->d[0] = vy;                               /* 0x0CEA04 move.l $68(a6),d0 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0CEA08 add.l d0,$a(a6) */
    r->a[7] += 4u;                              /* 0x0CEA0C rts */
    return 0;
}
