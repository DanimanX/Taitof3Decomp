/* ROM 0x0C92A8: fill 232 words of sprite-side buffer at 0x626230
 * (or 0x626200 when the word flag at A5-0x7EC2 = 0x40013E is set) with the
 * low word of D0, post-incrementing A0; D1 counts down to 0xFFFF.
 *
 *   0C92A8  move.w #$e7,D1              D1.w = 0x00E7 -> 232 dbra iterations
 *   0C92AC  lea 0x626230,A0             default base
 *   0C92B2  tst.w A5-0x7EC2             flag word at 0x40013E
 *   0C92B6  beq 0x0C92BE                keep 0x626230 when zero
 *   0C92B8  lea 0x626200,A0             otherwise the other buffer
 *   0C92BE  move.w D0,(A0)+ ; dbra D1   word fill, 232 words
 *   0C92C4  rts
 *
 * Only A0.w changes (A0 ends at base + 0x1D0 = 0x626400 in both cases) and
 * D1.w ends at 0xFFFF; D0 and every other register are untouched. */
#include "ea_auto.h"

int Ea_0C92A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0;
    uint16_t w = (uint16_t)d0;
    int i;

    /* 0x0C92A8 move.w #$e7,D1 -- only the low word is replaced. */
    d1 = (d1 & 0xFFFF0000u) | 0x00E7u;

    /* 0x0C92AC lea.l 0x626230,A0 */
    a0 = 0x00626230u;

    /* 0x0C92B2 tst.w -0x7EC2(A5) ; beq 0x0C92BE */
    if (rd16(m, a5 - 0x7EC2u) != 0u)
        a0 = 0x00626200u;                          /* 0x0C92B8 */

    /* 0x0C92BE move.w D0,(A0)+ ; dbra D1 -> 232 words (D1 0xE7 .. 0x00,
     * then the extra pass that lands D1.w on 0xFFFF and falls through). */
    for (i = 0; i < (int)(0x00E7u + 1u); i++) {
        wr16(m, a0, w);
        a0 += 2u;
    }
    d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* rts pops the caller's PC */
    return 0;
}
