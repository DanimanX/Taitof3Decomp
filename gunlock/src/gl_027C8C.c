/* ROM 0x027C8C: mark all 16 entries in the A5-0x2FBC table (stride 0x40) as free (-1) */
#include "gl_auto.h"

int Gl_027C8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x2FBCu;                  /* 0x027C8C lea.l -$2fbc(a5), a0 */
    uint16_t d7w = 0x000Fu;                             /* 0x027C92 moveq #$f, d7 */

    r->d[0] = 0xFFFFFFFFu;                              /* 0x027C90 moveq #$ff, d0 */
    for (;;) {
        wr16(m, a0, 0xFFFFu);                           /* 0x027C94 move.w d0, (a0) */
        a0 += 0x40u;                                    /* 0x027C96 lea.l $40(a0), a0 */
        d7w = (uint16_t)(d7w - 1u);                     /* 0x027C9A dbra d7, $27c94 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[7] = 0x0000FFFFu;
    r->a[7] += 4u;                                      /* 0x027C9E rts */
    return 0;
}
