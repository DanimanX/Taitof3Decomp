/* ROM 0x0D3A54: enter the turn handler when requested, otherwise save Y. */
#include "bb_auto.h"

/* ROM 0x0D36EA: save the current integer Y for the next update. */
static int save_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr16(m, a6 + 0x66u, rd16(m, a6 + 0xAu));             /* 0x0D36EA */
    r->a[7] += 4u;                                      /* 0x0D36F0 */
    return 0;
}

int Bb_0D3A54(const f3mem_t *m, f3regs_t *r)
{
    if (!(rd8(m, r->a[6] + 0x6Eu) & 4u))               /* 0x0D3A54-0x0D3A5A */
        return save_y(m, r);                            /* 0x0D3A7A */
    wr32(m, r->a[4], 0x0D3A86u);                         /* 0x0D3A5C, 0x0D3A7E */
    r->a[7] += 4u;                                      /* 0x0D3A84 */
    return 0;
}
