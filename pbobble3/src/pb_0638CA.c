/* ROM 0x0638CA: return pointer from legacy table at 0x00799A (bounds-checked against 0x00810E.w) plus 1 in A0, or 0 if out of range. */
#include "pb_auto.h"

int Pb_0638CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    push_long(m, r, r->d[0]);                       /* 0x0638CA move.l d0, -(a7) */
    r->a[0] = 0x0000799Au;                          /* 0x0638CC lea.l $799a.l, a0 */
    d0w = rd16(m, r->a[7] + 8u);                    /* 0x0638D2 move.w $8(a7), d0 */
    d0w = (uint16_t)(d0w - 1u);                     /* 0x0638D6 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w < rd16(m, 0x0000810Eu)) {               /* 0x0638D8..0x0638DE cmp.w $810e.l, d0 ; bcc.b $638e8 */
        int32_t idx = (int32_t)(int16_t)d0w;
        r->a[0] = rd32(m, (uint32_t)(0x0000799A + idx * 4)); /* 0x0638E0 movea.l (a0, d0.w*4), a0 */
        r->a[0] += 1u;                              /* 0x0638E4 addq.w #$1, a0 */
    } else {                                        /* 0x0638E6 bra.b $638ee */
        r->a[0] = 0u;                               /* 0x0638E8 movea.l #$0, a0 */
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x0638EE move.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0638F0 rts */
    return 0;
}
