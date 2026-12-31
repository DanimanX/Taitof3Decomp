/* ROM 0x063A1C: initialize the 64-entry object slot free-list pointer array at 0x402F94..0x403093 and store its base at A5-0x60EE. */
#include "pb_auto.h"

int Pb_063A1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00403094u;                      /* 0x063A1C lea.l $403094.l, a0 */
    uint32_t a1 = 0x00402F94u;                      /* 0x063A22 lea.l $402f94.l, a1 */
    uint32_t d0 = 0x0000003Fu;                      /* 0x063A2C moveq #$3f, d0 */
    uint16_t cnt;

    wr32(m, a5 - 0x60EEu, a1);                      /* 0x063A28 move.l a1, -$60ee(a5) */
    do {                                            /* 0x063A2E..0x063A34 move.l a0, (a1)+ ; lea.l $e8(a0), a0 ; dbra d0, $63a2e */
        wr32(m, a1, a0);
        a1 += 4u;
        a0 += 0xE8u;
        cnt = (uint16_t)(d0 - 1u);
        d0 = set_word(d0, cnt);
    } while (cnt != 0xFFFFu);

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x063A38 rts */
    return 0;
}
