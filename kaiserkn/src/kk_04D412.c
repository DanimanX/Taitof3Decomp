/* ROM 0x04D412: store D1 word to A5+0x5E90, compute D0=D1-0x30, D1=D1+0x30 */
#include "kk_auto.h"

int Kk_04D412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x04D412: move.w d1, $5e90(a5) */
    wr16(m, a5 + 0x5E90u, (uint16_t)r->d[1]);

    /* 0x04D416: move.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);

    /* 0x04D418: subi.w #$30, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] - 0x30u) & 0xFFFFu);

    /* 0x04D41C: addi.w #$30, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] + 0x30u) & 0xFFFFu);

    /* 0x04D420: rts */
    r->a[7] = sp + 4u;
    return 0;
}
