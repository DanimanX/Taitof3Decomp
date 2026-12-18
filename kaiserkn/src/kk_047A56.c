/* ROM 0x047A56: fill or clear 31 longs at palette RAM 0x447F04 based on bit 1 of A5-0x7EF1. */
#include "kk_auto.h"

int Kk_047A56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00447F04u;                                     /* 0x047A56 lea.l $447f04.l, a0 */
    uint16_t cnt = 0x001Eu;                                        /* 0x047A5C moveq #$1e, d1 */
    uint32_t d1 = 0x0000001Eu;

    if ((rd8(m, r->a[5] - 0x7EF1u) & 0x02u) != 0u) {               /* 0x047A5E..0x047A64 btst.b #$1, -$7ef1(a5) ; beq.b $47a74 */
        uint32_t d0 = 0x00880066u;                                 /* 0x047A66 move.l #$880066, d0 */

        r->d[0] = d0;
        for (;;) {
            wr32(m, a0, d0);                                       /* 0x047A6C move.l d0, (a0)+ */
            a0 += 4u;
            cnt = (uint16_t)(cnt - 1u);                            /* 0x047A6E dbra d1, $47a6c */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    } else {
        for (;;) {
            wr32(m, a0, 0u);                                       /* 0x047A74 clr.l (a0)+ */
            a0 += 4u;
            cnt = (uint16_t)(cnt - 1u);                            /* 0x047A76 dbra d1, $47a74 */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(d1, 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x047A72/0x047A7A rts */
    return 0;
}
