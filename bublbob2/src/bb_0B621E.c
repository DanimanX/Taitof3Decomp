/* ROM 0x0B621E: roll RNG via 0x00657A and copy a random 8-byte replacement
 * name from the 64-entry table at 0x0B5A3C into A5+0x6DCC+8*D4. */
#include "bb_auto.h"

int Bb_0B621E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, off;

    push_long(m, r, 0x000B6224u);              /* 0x0B621E jsr 0x00657A */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d0 = rd32(m, a5 - 0x0AFAu) & 0x3Fu;        /* 0x0B6224-0x0B6228 */
    r->d[0] = d0;
    off = (uint32_t)((int32_t)(int16_t)r->d[4] * 8);
    wr32(m, a5 + 0x6DCCu + off, rd32(m, 0x000B5A3Cu + d0 * 8u)); /* 0x0B622E */
    wr32(m, a5 + 0x6DD0u + off, rd32(m, 0x000B5A40u + d0 * 8u)); /* 0x0B6238 */
    r->a[7] += 4u;                             /* 0x0B6242 rts */
    return 0;
}
