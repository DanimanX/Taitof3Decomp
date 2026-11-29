/* ROM 0x0C9302: fill 232 words with D0 into A0 (A0+0x30 when the flag word
 * at A5-0x7EC2 is clear), advancing A0 past the block.
 *
 *   0C9302  move.w #$E7,D1
 *   0C9306  tst.w  -0x7EC2(A5)
 *   0C930A  bne.s  0C9310
 *   0C930C  lea.l  0x30(A0),A0
 *   0C9310  move.w D0,(A0)+
 *   0C9312  dbra   D1,0C9310
 *   0C9316  rts
 *
 * Only D1's low word, A0 and 464 bytes of Work RAM change. */
#include "ea_auto.h"

int Ea_0C9302(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1 = 0x00E7u;                          /* 0x0C9302 move.w #$E7,D1 */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00E7u;

    if (rd16(m, a5 - 0x7EC2u) == 0u)                /* 0x0C9306 tst.w / bne */
        a0 += 0x30u;                                /* 0x0C930C lea.l 0x30(A0),A0 */

    do {                                            /* 0x0C9310..0x0C9312 */
        wr16(m, a0, d0w);                           /* move.w D0,(A0)+ */
        a0 += 2u;
        d1 = (uint16_t)(d1 - 1u);                   /* dbra: loop until -1 */
    } while (d1 != 0xFFFFu);

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0C9316 rts */
    return 0;
}
