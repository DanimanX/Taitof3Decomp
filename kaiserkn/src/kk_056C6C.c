/* ROM 0x056C6C: if A5+0x6364 is non-zero, trigger sound command via 0x096ED4 and clear A5+0x6364. */
#include "kk_auto.h"

int Kk_056C6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cmd = rd16(m, a5 + 0x6364u);                          /* 0x056C6C tst.w $6364(a5) */

    if (cmd != 0u) {                                               /* 0x056C70 beq.b $56c84 */
        push_word(m, r, cmd);                                      /* 0x056C72 move.w $6364(a5),-(a7) */
        push_long(m, r, 0x00056C7Cu);                              /* 0x056C76 jsr $96ed4.l */
        if (Kk_096ED4(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x056C7C addq.l #2,a7 */
        wr16(m, a5 + 0x6364u, 0u);                                 /* 0x056C7E move.w #0,$6364(a5) */
    }

    r->a[7] += 4u;                                                 /* 0x056C84 rts */
    return 0;
}
