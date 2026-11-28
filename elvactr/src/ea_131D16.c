/* ROM 0x131D16: fade the palette/sprite window one step. The index word at
 * A5+0x34EC (bounded to 0xF) picks a mask word from the ROM table at 0x131D64;
 * with the A5-0x7EC2 flag clear it is written twice forward from 0x626230,
 * otherwise twice backward from 0x6263D0. The index then advances. */
#include "ea_auto.h"

int Ea_131D16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 + 0x34ECu)); /* 0x131D16 */
    uint32_t d1, d2;
    uint32_t a0;

    if ((uint16_t)d0 > 0x000Fu) {                   /* 0x131D1A cmpi.w #$f,d0 ; bhi */
        r->d[0] = d0;
        r->a[7] += 4u;                              /* 0x131D62 rts */
        return 0;
    }

    d2 = set_word(r->d[2], rd16(m, 0x00131D64u + (uint32_t)(uint16_t)(d0 * 2u))); /* 0x131D34 */
    d1 = set_word(r->d[1], 0u);                     /* 0x131D30 move.w #$0,d1 */

    if (rd16(m, a5 - 0x7EC2u) == 0u) {              /* 0x131D22 tst.w -$7ec2(a5) */
        a0 = 0x00626230u;                           /* 0x131D2A lea.l $626230.l,a0 */
        for (;;) {                                  /* 0x131D3C move.w d2,(a0)+ */
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            d1 = set_word(d1, (uint16_t)(d1 - 1u));  /* 0x131D3E dbra d1 */
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    } else {
        a0 = 0x006263D0u;                           /* 0x131D46 lea.l $6263d0.l,a0 */
        for (;;) {                                  /* 0x131D58 move.w d2,-(a0) */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d2);
            d1 = set_word(d1, (uint16_t)(d1 - 1u));  /* 0x131D5A dbra d1 */
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }

    wr16(m, a5 + 0x34ECu,                           /* 0x131D5E addq.w #$1,$34ec(a5) */
         (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x131D62 rts */
    return 0;
}
