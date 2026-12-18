/* ROM 0x054F88: offset A1 by signed word at ROM 0x054FAA (table base, D0 cleared before index) and advance A0 by 2 if A0+0x60 >= 0. */
#include "kk_auto.h"

int Kk_054F88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int16_t off;

    push_long(m, r, r->d[0]);                                      /* 0x054F88 movem.l d0,-(a7) */
    (void)rd16(m, a0 + 0x56u);                                     /* 0x054F8C..0x054F92 move.w $56(a0),d0 ; add.w d0,d0 x2 */
    if ((int16_t)rd16(m, a0 + 0x60u) >= 0) {                       /* 0x054F94..0x054F98 tst.w $60(a0) ; bmi.w $54f9e */
        a0 += 2u;                                                  /* 0x054F9C addq.w #$2,a0 */
        r->a[0] = a0;
    }
    off = (int16_t)rd16(m, 0x00054FAAu);                           /* 0x054F9E..0x054FA0 moveq #$0,d0 ; adda.w $54faa(pc,d0.w),a1 */
    r->a[1] += (uint32_t)(int32_t)off;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x054FA4 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x054FA8 rts */
    return 0;
}
