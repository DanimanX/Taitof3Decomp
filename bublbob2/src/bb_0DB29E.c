/* ROM 0x0DB29E: when the enemy's per-slot flag is clear, restart
 * its animation and advance the attack state. */
#include "bb_auto.h"

int Bb_0DB29E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    wr32(m, r->a[7] - 4u, r->d[0]); /* 0x0DB29E */
    uint16_t slot_offset = (uint16_t)(obj - 0x404148u); /* 0x0DB2A2-0x0DB2A4 */
    uint32_t flag = r->a[5] + 0x2E8u + (slot_offset >> 7) * 4u; /* 0x0DB2AA-0x0DB2AC */

    if (rd8(m, flag) == 0u) { /* 0x0DB2AC-0x0DB2B6 */
        wr32(m, obj + 0x26u, 0x0DAECCu); /* 0x0DB2B8 */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DB2C0 */
        wr16(m, obj + 0x2Eu, 0u); /* 0x0DB2C6 */
        wr8(m, obj + 0x65u, (uint8_t)(rd8(m, obj + 0x65u) + 1u)); /* 0x0DB2CA */
    }
    r->a[7] += 4u; /* 0x0DB2CE */
    return 0;
}
