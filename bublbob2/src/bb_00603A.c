/* ROM 0x00603A: when A5-0x326B == 2, add the byte SP+5 to the counter at
 * A5+0x272+(int16_t)SP[6] and cap at 0x63 (via signed-bit test on val-0x63).
 * d0-d1 are saved and restored. */
#include "bb_auto.h"

int Bb_00603A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];

    wr32(m, sp - 8u, sv_d0);                   /* 0x00603A movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, sv_d1);
    r->a[7] = sp - 8u;

    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x00603E-0x006044 */
        uint16_t idx = rd16(m, sp + 6u);       /* 0x006046 move.w $e(a7),d0 */
        uint32_t addr = a5 + 0x0272u + (uint32_t)(int32_t)(int16_t)idx;
        uint8_t d1 = rd8(m, addr);             /* 0x00604A */

        d1 = (uint8_t)(d1 + rd8(m, sp + 5u));  /* 0x006050 add.b $d(a7),d1 */
        if (((uint8_t)(d1 - 0x63u) & 0x80u) == 0u) /* 0x006054-0x006058 cmpi.b #$63,d1 ; bmi */
            d1 = 0x63u;                        /* 0x00605A */
        wr8(m, addr, d1);                      /* 0x00605E */
    }

    r->d[0] = sv_d0;                           /* 0x006064 movem.l (a7)+,d0-d1 */
    r->d[1] = sv_d1;
    r->a[7] = sp + 4u;                         /* 0x006068 rts */
    return 0;
}
