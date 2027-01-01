/* ROM 0x001760: initialize the 10-word scroll/tile control block at $407978 based on A5-0x628. */
#include "pb_auto.h"

static uint32_t write_words10(const f3mem_t *m, uint32_t a0, const uint16_t *src)
{
    for (uint32_t i = 0u; i < 10u; i++) {
        wr16(m, a0, src[i]);
        a0 += 2u;
    }
    return a0;
}

int Pb_001760(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t tbl_zero[10] = {
        0xF640u, 0xF400u, 0xF740u, 0xF400u, 0xF840u,
        0xF400u, 0xF940u, 0xF400u, 0x0029u, 0x0018u
    };
    static const uint16_t tbl_nz[10] = {
        0x2640u, 0x8000u, 0x2740u, 0x8000u, 0x2840u,
        0x8000u, 0x2940u, 0x8000u, 0x009Eu, 0x0100u
    };
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00407978u;                      /* 0x001760 lea.l $407978.l, a0 */

    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x001766 tst.w -$628(a5) ; 0x00176A bne.w $179a */
        a0 = write_words10(m, a0, tbl_zero);        /* 0x00176E, 0x001772, 0x001776, 0x00177A, 0x00177E, 0x001782, 0x001786, 0x00178A, 0x00178E, 0x001792 */
        r->a[0] = a0;                               /* 0x001796 bra.w $17c2 */
    } else {
        a0 = write_words10(m, a0, tbl_nz);          /* 0x00179A, 0x00179E, 0x0017A2, 0x0017A6, 0x0017AA, 0x0017AE, 0x0017B2, 0x0017B6, 0x0017BA, 0x0017BE */
        r->a[0] = a0;
    }

    r->a[7] += 4u;                                  /* 0x0017C2 rts */
    return 0;
}
