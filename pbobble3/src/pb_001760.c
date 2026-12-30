/* ROM 0x001760: initialize the 10-word scroll/tile control block at $407978 based on A5-0x628. */
#include "pb_auto.h"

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
    const uint16_t *src = (rd16(m, a5 - 0x0628u) == 0u) ? tbl_zero : tbl_nz; /* 0x001766..0x00176A */
    uint32_t i;

    for (i = 0u; i < 10u; i++) {                    /* 0x00176E..0x0017BE */
        wr16(m, a0, src[i]);
        a0 += 2u;
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0017C2 rts */
    return 0;
}
