/* partial 0x063F70: initialize the 16-entry 0x100-byte object slot free-list stack at 0x401F54 (pointing to 0x401F94..0x402E94) and store head pointer at A5-0x60D0. */
#include "pb_auto.h"

int Pb_063F70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00401F94u;                      /* 0x063F70 lea.l $401f94.l, a0 */
    uint32_t a1 = 0x00401F54u;                      /* 0x063F76 lea.l $401f54.l, a1 */
    uint16_t d0w = 0x000Fu;                         /* 0x063F80 moveq #$f, d0 */

    wr32(m, a5 - 0x60D0u, a1);                      /* 0x063F7C move.l a1, -$60d0(a5) */
    for (;;) {
        wr32(m, a1, a0);                            /* 0x063F82 move.l a0, (a1)+ */
        a1 += 4u;
        a0 += 0x0100u;                              /* 0x063F84 lea.l $100(a0), a0 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x063F88 dbra d0, $63f82 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = 0x0000FFFFu;
    r->a[7] += 4u;                                  /* 0x063F8C rts */
    return 0;
}
