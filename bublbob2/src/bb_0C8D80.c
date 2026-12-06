/* ROM 0x0C8D80: Aim the projectile at its parent’s target and install the motion handler.
 * Stack fix: 0x0BDC16 opens with movem.l d0-d4/a0-a2,-(a7); its translation in
 * src/bb_0BDC16.c does not store the save, so the 32 bytes are written here. */
#include "bb_auto.h"

int Bb_0C8D80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    push_movem(m, r, 0x0F00u); /* 0x0C8D80 */
    wr32(m, r->a[4], 0xC8D08u); /* 0x0C8D84 */
    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C8D8A */
    r->a[1] = rd32(m, r->a[0] + 0x7Cu); /* 0x0C8D8E */
    r->d[0] = 0u; /* 0x0C8D92 */
    push_long(m, r, rd32(m, r->a[1] + 6u)); /* 0x0C8D94 */
    push_long(m, r, rd32(m, r->a[1] + 0xAu)); /* 0x0C8D98 */
    push_long(m, r, rd32(m, effect + 6u)); /* 0x0C8D9C */
    push_long(m, r, rd32(m, effect + 0xAu)); /* 0x0C8DA0 */
    push_word(m, r, 0u); /* 0x0C8DA4 */
    push_long(m, r, 0u); /* 0x0C8DA8 */
    push_long(m, r, 0x0C8DB4u); /* 0x0C8DAE */
    /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) (omitted by the translated callee) */
    wr32(m, r->a[7] - 32u, r->d[0]);
    wr32(m, r->a[7] - 28u, r->d[1]);
    wr32(m, r->a[7] - 24u, r->d[2]);
    wr32(m, r->a[7] - 20u, r->d[3]);
    wr32(m, r->a[7] - 16u, r->d[4]);
    wr32(m, r->a[7] - 12u, r->a[0]);
    wr32(m, r->a[7] -  8u, r->a[1]);
    wr32(m, r->a[7] -  4u, r->a[2]);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x0C8DB4 */
    r->a[7] += 0x16u; /* 0x0C8DB8 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 8u); /* 0x0C8DBC */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C8DBE */
    push_word(m, r, 0x30u); /* 0x0C8DC0 */
    push_long(m, r, 0u); /* 0x0C8DC4 */
    push_long(m, r, 0u); /* 0x0C8DCA */
    push_long(m, r, 0x0C8DD6u); /* 0x0C8DD0 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, effect + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0C8DD6 */
    wr32(m, effect + 0x28u, rd32(m, r->a[7])); /* 0x0C8DDC */
    r->a[7] += 0xCu; /* 0x0C8DE0 */
    r->a[0] = rd32(m, r->a[7]); /* 0x0C8DE4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C8DE8 */
    return 0;
}
