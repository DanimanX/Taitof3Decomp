/* ROM 0x01E094: fighter code reached from 0x01E7DC. */
#include "kk_auto.h"

int Kk_01E094(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x58u));                  /* 0x01E094 move.w $58(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x01E098 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x01E0A2u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x01E09A move.w $1e0a2(pc, d0.w), d0 */
    r->pc = 0x01E0A2u + (uint32_t)(int32_t)(int16_t)r->d[0];           /* 0x01E09E jmp $1e0a2(pc, d0.w) */
    return 0;
}
