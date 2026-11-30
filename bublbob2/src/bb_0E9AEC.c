/* ROM 0x0E9AEC: step the two Lehmer-style random seeds: A5-0x7EE4 =
 * (s*154 mod 12749) + 5 (seed 21 when 0) and A5-0x7EE2 = (s*196 mod 13719)
 * + 7 (seed 77 when 0), signed word arithmetic. */
#include "bb_auto.h"

int Bb_0E9AEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t s;
    int32_t p;

    s = rd16(m, a5 - 0x7EE4u);                 /* 0x0E9AEC */
    p = (int32_t)(int16_t)(s ? s : 0x15u) * 0x9A; /* 0x0E9AF0-0x0E9AF4 */
    wr16(m, a5 - 0x7EE4u, (uint16_t)(p % 0x31CD + 5)); /* 0x0E9AF8-0x0E9B00 */
    s = rd16(m, a5 - 0x7EE2u);                 /* 0x0E9B04 */
    p = (int32_t)(int16_t)(s ? s : 0x4Du) * 0xC4; /* 0x0E9B08-0x0E9B0C */
    wr16(m, a5 - 0x7EE2u, (uint16_t)(p % 0x3597 + 7)); /* 0x0E9B10-0x0E9B18 */
    r->d[0] = ((uint32_t)(uint16_t)(p / 0x3597) << 16) | (uint16_t)(p % 0x3597 + 7); /* swap ; addq.w #7 */
    r->a[7] += 4u;                             /* 0x0E9B1C rts */
    return 0;
}
