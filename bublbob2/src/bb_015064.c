/* ROM 0x015064: the second half of 0x015048 (entered by fall-through from its
 * `cmp.l $1E(A6),D0 ; beq` and by the `bpl` at 0x015064, so the entry tests the
 * N flag the caller left).  When the object's y velocity (A6+0xA long) ran past
 * the top of the wrap range, add 0x01000000 to +0xA and to the previous-y long
 * +0x1E and flag bit 5 of +3; when it ran past the bottom, subtract instead.
 * For a player object (D4 = 0x404948 or 0x4049C8) the running sound counter at
 * A5+0x6A77 is bumped via 0x005FC6.  Ends by popping D0 (pushed by 0x015048). */
#include "bb_auto.h"

int Bb_015064(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t d0 = r->d[0], d4 = r->d[4];
    uint32_t ret;

    if ((r->sr & 0x0008u) == 0u) {              /* 0x015064 bpl.b 0x150A4 */
        goto bottom;
    }
    if ((int32_t)d0 >= -0x00100000) {           /* 0x015066 cmpi.l #$FFF00000 ; 0x01506C bpl */
        goto bottom;
    }
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x01000000u);   /* 0x01506E */
    wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x1Eu) + 0x01000000u);   /* 0x015076 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x20u));      /* 0x01507E bset #5 */
    if (d4 != 0x00404948u && d4 != 0x004049C8u)               /* 0x015084-0x015092 */
        goto done;
    ret = 0x0001509Eu;                          /* 0x015098 jsr -> 0x01509E */
    goto bump;                                  /* 0x015094 */

bottom:
    if ((int32_t)d0 < 0x00F00000)               /* 0x0150A4 cmpi.l #$F00000 ; 0x0150AA bmi */
        goto done;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - 0x01000000u);   /* 0x0150AC */
    wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x1Eu) - 0x01000000u);   /* 0x0150B4 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x20u));      /* 0x0150BC bset #5 */
    if (d4 != 0x00404948u && d4 != 0x004049C8u)               /* 0x0150C2-0x0150D0 */
        goto done;
    ret = 0x000150DCu;                          /* 0x0150D6 jsr -> 0x0150DC */
bump:
    push_long(m, r, a5 + 0x6A77u);              /* 0x015094/0x0150D2 pea.l $6a77(a5) */
    push_long(m, r, ret);                       /* 0x015098 / 0x0150D6 jsr $5fc6.l */
    if (Bb_005FC6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x01509E adda.w #4,a7 */
done:
    r->d[0] = rd32(m, sp);                      /* 0x0150E0 move.l (a7)+,d0 */
    r->a[7] = sp + 8u;                          /* 0x0150E2 rts */
    return 0;
}
