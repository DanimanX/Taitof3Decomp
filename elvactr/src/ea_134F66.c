/* ROM 0x134F66: mix the two longs at A5+0x36E0 / A5+0x36E4 into the checksum
 * at A5+0x36DC:
 *
 *   134F66  d1 = (A5+0x36E0) ; d2 = (A5+0x36E4) ; d3 = d1 ; d4 = d2
 *   134F72  swap d1 ; swap d2 ; rol.l #8,d1 ; rol.l #8,d3
 *   134F7A  d3 ^= d4 ; d2 ^= d3 ; d1 ^= d2
 *   134F80  (A5+0x36DC) = d1 ; rts
 *
 * D0 is untouched; D1-D4 are left with the intermediate values. */
#include "ea_auto.h"

int Ea_134F66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[1] = rd32(m, a5 + 0x36E0u);                 /* 0x134F66 */
    r->d[2] = rd32(m, a5 + 0x36E4u);                 /* 0x134F6A */
    r->d[3] = r->d[1];                               /* 0x134F6E */
    r->d[4] = r->d[2];                               /* 0x134F70 */

    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);     /* 0x134F72 swap d1 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);     /* 0x134F74 swap d2 */
    r->d[1] = (r->d[1] << 8) | (r->d[1] >> 24);      /* 0x134F76 rol.l #8,d1 */
    r->d[3] = (r->d[3] << 8) | (r->d[3] >> 24);      /* 0x134F78 rol.l #8,d3 */

    r->d[3] ^= r->d[4];                              /* 0x134F7A eor.l d4,d3 */
    r->d[2] ^= r->d[3];                              /* 0x134F7C eor.l d3,d2 */
    r->d[1] ^= r->d[2];                              /* 0x134F7E eor.l d2,d1 */

    wr32(m, a5 + 0x36DCu, r->d[1]);                  /* 0x134F80 */

    r->a[7] += 4u;                                   /* 0x134F84 rts */
    return 0;
}
