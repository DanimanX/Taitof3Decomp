/* ROM 0x0C96E2: clear +0x30(A2), transfer +0x3C(A2) to another active slot matching A1 if different from A1, and increment D2.
 * Stack: the entry movem.l d0/a0-a3,-(a7) save is written too. */
#include "bb_auto.h"

int Bb_0C96E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1 = r->a[1], a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint32_t a3;

    push_movem(m, r, 0x0F01u);                 /* 0x0C96E2 movem.l d0/a0-a3,-(a7) */
    wr8(m, a2 + 0x30u, 0u);                    /* 0x0C96E6 */
    a3 = rd32(m, a2 + 0x3Cu);                  /* 0x0C96EA */
    if (a3 != a1) {                            /* 0x0C96EE-0x0C96F0 */
        uint32_t a0 = a5 - 0x43B8u;            /* 0x0C96F6 */
        uint16_t d0 = 3u;                      /* 0x0C96FA */

        wr32(m, a2 + 0x3Cu, 0u);               /* 0x0C96F2 */
        do {
            if (rd8(m, a0) & 0x80u) {          /* 0x0C96FC-0x0C9700 */
                if (rd32(m, a0 + 0x3Cu) == a1) { /* 0x0C9702-0x0C9708 */
                    wr32(m, a0 + 0x3Cu, a3);   /* 0x0C970A */
                    break;                     /* 0x0C970E */
                }
            }
            a0 += 0x40u;                       /* 0x0C9710 */
            d0 = (uint16_t)(d0 - 1u);          /* 0x0C9714 */
        } while (d0 != 0xFFFFu);
    }
    /* 0x0C9718 movem.l (a7)+, d0/a0-a3 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u)); /* 0x0C971C addq.w #1, d2 */
    r->a[7] = sp + 4u;                         /* 0x0C971E rts (after the 20-byte movem pop) */
    return 0;
}
