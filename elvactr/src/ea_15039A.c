/* ROM 0x15039A: guard on A5+0x3790, then look up the word at
 * A5+0x4A68 + (D0.w - A5+0x1BC6)*2; return 0 when it is 0xBBBB or 0x0B0B,
 * -1 otherwise. */
#include "ea_auto.h"

int Ea_15039A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], d0;

    if (rd16(m, a5 + 0x3790u) != 0u) {              /* 0x15039A tst.w ; bne $1503BE */
        d0 = 0xFFFFFFFFu;                           /* 0x1503BE moveq #$FF,d0 */
    } else {
        a0 = a5 + 0x4A68u;                          /* 0x1503A2 lea.l $4A68(a5),a0 */
        d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u))); /* 0x1503A6 */
        uint32_t ea = a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2); /* 0x1503AA */
        if (rd16(m, ea) == 0xBBBBu || rd16(m, ea) == 0x0B0Bu)
            d0 = 0u;                                /* 0x1503C2 moveq #0,d0 */
        else
            d0 = 0xFFFFFFFFu;                       /* 0x1503BE moveq #$FF,d0 */
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x1503C0 / 0x1503C4 rts */
    return 0;
}
