/* ROM 0x0DAD02: start the attack animation and advance its phase. */
#include "bb_auto.h"

int Bb_0DAD02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr32(m, obj + 0x26u, 0x0DA7F0u); /* 0x0DAD02 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DAD0A */
    wr16(m, obj + 0x2Eu, 0u); /* 0x0DAD10 */
    wr8(m, obj + 0x6Eu, (uint8_t)(rd8(m, obj + 0x6Eu) + 1u)); /* 0x0DAD14 */
    r->a[7] += 4u; /* 0x0DAD18 */
    return 0;
}
