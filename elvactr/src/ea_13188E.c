/* ROM 0x13188E: fill one GFX word from the doubled 0x1318C8 byte table with
 * the entry picked by D0.w. The branch at the entry is the tail of the
 * 0x131878 code that precedes it - `tst.w A5-0x7EC2` (the screen-flip flag,
 * 0x40013E) - so the fill goes to 0x626230 forward when the flag is clear and
 * to 0x6263CE backward when it is set. One word either way (D1 starts at 0).
 *
 *   13188A  tst.w -$7ec2(a5) ; 13188E bne.w $1318AE
 *   131892  a0 = 0x626230 ; d1 = 0 ; d2 = w(0x1318C8 + d0.w)
 *   1318A4  (a0)+ = d2 ; 1318A6 dbra d1,$1318A4 ; bra $1318C6
 *   1318AE  a0 = 0x6263D0 ; d1 = 0 ; d2 = w(0x1318C8 + d0.w)
 *   1318C0  -(a0) = d2 ; 1318C2 dbra d1,$1318C0 ; 1318C6 rts */
#include "ea_auto.h"

int Ea_13188E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1, d2, a0;
    int16_t idx;

    idx = (int16_t)(uint16_t)r->d[0];                  /* d0.w indexes the table */
    d2 = set_word(r->d[2], rd16(m, 0x001318C8u + (uint32_t)(int32_t)idx * 2u));
    d1 = set_word(r->d[1], 0u);                        /* 0x131898 move.w #$0,d1 */

    if (rd16(m, a5 - 0x7EC2u) != 0u) {                 /* 0x13188A tst.w ; bne.w */
        a0 = 0x006263D0u;                              /* 0x1318AE lea.l $6263d0.l,a0 */
        d2 = set_word(r->d[2], rd16(m, 0x001318C8u + (uint32_t)(int32_t)idx * 2u));
        /* 0x1318C0 move.w d2,-(a0) ; 0x1318C2 dbra d1,$1318C0 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d2);
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
    } else {
        a0 = 0x00626230u;                              /* 0x131892 lea.l $626230.l,a0 */
        /* 0x1318A4 move.w d2,(a0)+ ; 0x1318A6 dbra d1,$1318A4 */
        wr16(m, a0, (uint16_t)d2);
        a0 += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
    }

    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x1318C6 rts */
    return 0;
}
