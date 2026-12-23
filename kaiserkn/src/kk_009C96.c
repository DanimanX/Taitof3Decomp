/* ROM 0x009CB8: also translated in this file (lines with its addresses) */
/* ROM 0x009C96, 0x009CB8: move the text-layer cursor marker: if A5+0x27F8 != A5+0x27FA, clear the old
   marker tile (index A5+0x27FA) and draw tile 0x462A at the new one (A5+0x27F8), two rows apart
   (0x009CB8 is Ghidra's bogus entry in the middle of the move.w at 0x009CB2, covered here). */
#include "kk_auto.h"

int Kk_009C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0x27FAu);                           /* 0x009C96 move.w $27fa(a5),d0 */
    uint16_t d1 = rd16(m, a5 + 0x27F8u);                           /* 0x009C9A move.w $27f8(a5),d1 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d0 != d1) {                                                /* 0x009C9E cmp.w d0,d1 ; 0x009CA0 beq.b $9ccc */
        uint32_t a0 = 0x0061C24Cu;                                 /* 0x009CA2 lea.l $61c24c.l,a0 */
        r->a[0] = a0;
        d0 = (uint16_t)(-(uint16_t)(d0 + d0));                     /* 0x009CA8 add.w d0,d0 ; 0x009CAA neg.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d0, 0u);          /* 0x009CAC move.w #$0,(a0,d0.w) */
        wr16(m, a0 + 0x280u + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x009CB2 move.w #$0,$280(a0,d0.w) */
        d1 = (uint16_t)(-(uint16_t)(d1 + d1));                     /* 0x009CBA add.w d1,d1 ; 0x009CBC neg.w d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d1, 0x462Au);     /* 0x009CBE move.w #$462a,(a0,d1.w) */
        wr16(m, a0 + 0x280u + (uint32_t)(int32_t)(int16_t)d1, 0x462Au); /* 0x009CC4 move.w #$462a,$280(a0,d1.w) */
    }
    r->a[7] += 4u;                                                 /* 0x009CCC rts */
    return 0;
}
