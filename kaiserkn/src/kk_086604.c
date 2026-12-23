/* ROM 0x086604: mask D7+1 rows of 22 longs backward from A0 with D0 and arm coroutine A2-0x0C. */
#include "kk_auto.h"

int Kk_086604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d6w;

    if (r->pc == 0x0008661Eu) {                                    /* stored in -$c(a2) by 0x086616 */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                   /* 0x08661E rts */
        return 0;
    }

    for (;;) {
        a1 = a0;                                                   /* 0x086604 movea.l a0,a1 */
        a0 -= 0x80u;                                               /* 0x086606 suba.w #$80,a0 */
        d6w = 0x0015u;                                             /* 0x08660A moveq #$15,d6 */
        do {
            wr32(m, a1, rd32(m, a1) & d0);                         /* 0x08660C and.l d0,(a1)+ */
            a1 += 4u;
        } while (d6w-- != 0u);                                     /* 0x08660E dbra d6,$8660c */

        if (d7w-- == 0u) {                                         /* 0x086612 dbra d7,$86604 */
            break;
        }
    }

    wr32(m, r->a[2] - 0x0Cu, 0x0008661Eu);                         /* 0x086616 move.l #$8661e,-$c(a2) */

    r->d[6] = 0x0000FFFFu;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x08661E rts */
    return 0;
}
