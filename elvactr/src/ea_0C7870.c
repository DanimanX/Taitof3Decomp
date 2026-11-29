/* ROM 0x0C7870: allocate one of the sixteen 0x100-byte slots in the table at
 * A5+0xADC. It starts at (word A5+0x1CA8 + 0x100) & 0xF00, tests word (A0+D1)
 * for each of fifteen further +0x100 steps, and stores the found offset in
 * A5+0x1CA8. With a free slot it bumps the count at A5+0x1CAA, returns it in
 * D0 and records the slot pointer in the A5+0xA9C table at that index. D0 = 0
 * when all sixteen are taken.
 *
 *   0C7870  moveq #$F,d0 ; lea $ADC(a5),a0
 *   0C7876  d1 = w(A5+0x1CA8)
 *   0C787A  d1 += 0x100 ; d1 &= 0xF00 ; tst.w (a0,d1.w) ; beq $C7890
 *   0C7888  dbra d0,$C787A ; moveq #0,d0 ; rts
 *   0C7890  w(A5+0x1CA8) = d1 ; a0 += d1 ; w(A5+0x1CAA)++
 *   0C789C  d0 = w(A5+0x1CAA) ; a1 = A5+0xA9C ; (a1,d0.w*4) = a0 ; rts */
#include "ea_auto.h"

int Ea_0C7870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 15u;                                /* 0x0C7870 moveq #$f,d0 */
    uint32_t a0 = a5 + 0x0ADCu;                       /* 0x0C7872 lea $adc(a5),a0 */
    uint32_t d1;
    uint32_t a1;
    int16_t idx;

    d1 = set_word(r->d[1], rd16(m, a5 + 0x1CA8u));    /* 0x0C7876 move.w $1ca8(a5),d1 */

    for (;;) {
        /* 0x0C787A addi.w #$100,d1 ; 0x0C787E andi.w #$f00,d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)(d1 + 0x0100u) & 0x0F00u));
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1) == 0u) /* 0x0C7882 tst.w/beq */
            break;
        if ((uint16_t)d0 == 0u) {                     /* 0x0C7888 dbra d0,$c787a */
            r->d[0] = 0u;                             /* 0x0C788C moveq #0,d0 */
            r->a[7] += 4u;                            /* 0x0C788E rts */
            return 0;
        }
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    }

    wr16(m, a5 + 0x1CA8u, (uint16_t)d1);              /* 0x0C7890 move.w d1,$1ca8(a5) */
    a0 += (uint32_t)(int32_t)(int16_t)d1;             /* 0x0C7894 lea (a0,d1.w),a0 */
    wr16(m, a5 + 0x1CAAu, (uint16_t)(rd16(m, a5 + 0x1CAAu) + 1u)); /* 0x0C7898 addq.w */

    d0 = set_word(d0, rd16(m, a5 + 0x1CAAu));         /* 0x0C789C move.w $1caa(a5),d0 */
    a1 = a5 + 0x0A9Cu;                                /* 0x0C78A0 lea $a9c(a5),a1 */
    idx = (int16_t)(uint16_t)d0;
    wr32(m, a1 + (uint32_t)(int32_t)idx * 4u, a0);    /* 0x0C78A4 move.l a0,(a1,d0.w*4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                    /* 0x0C78A8 rts */
    return 0;
}
