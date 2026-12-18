/* ROM 0x05FD72: zero 0x201 words starting at 0x61C180. */
#include "kk_auto.h"

int Kk_05FD72(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    r->a[0] = 0x0061C000u;                                         /* 0x05FD72 lea.l $61c000.l,a0 */
    r->a[0] += 0x0180u;                                            /* 0x05FD78 adda.w #$180,a0 */
    r->d[0] = set_word(r->d[0], 0x0200u);                          /* 0x05FD7C move.w #$200,d0 */
    for (;;) {
        wr16(m, r->a[0], 0u);                                      /* 0x05FD80 move.w #$0,(a0)+ */
        r->a[0] += 2u;
        cnt = (uint16_t)((uint16_t)r->d[0] - 1u);                  /* 0x05FD84 dbra d0,$5fd80 */
        r->d[0] = set_word(r->d[0], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x05FD88 rts */
    return 0;
}
