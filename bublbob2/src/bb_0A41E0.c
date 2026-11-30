/* ROM 0x0A41E0: move the sprite record A2 by the velocity of its direction
 * byte +0x1C and speed +0x1E (0x0BDD3E): D0 = x step, D1 = y step. */
#include "bb_auto.h"

int Bb_0A41E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd8(m, a2 + 0x1Cu); /* 0x0A41E0-0x0A41E2 */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0A41E6 */
    r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a2 + 0x1Eu)); /* 0x0A41E8 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0A41EC */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0A41F2 */
    push_long(m, r, 0x000A41FEu);              /* 0x0A41F8 jsr 0x0BDD3E */
    Bb_0BDD3E(m, r);
    r->d[0] = rd32(m, r->a[7] + 4u);           /* 0x0A41FE */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0A4202 */
    r->a[7] += 0x0Cu;                          /* 0x0A4204 */
    wr32(m, a2 + 6u, rd32(m, a2 + 6u) + r->d[0]); /* 0x0A4208 */
    wr32(m, a2 + 0x0Au, rd32(m, a2 + 0x0Au) + r->d[1]); /* 0x0A420C */
    r->a[7] += 4u;                             /* 0x0A4210 rts */
    return 0;
}
