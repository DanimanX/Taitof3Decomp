/* ROM 0x002956: byte-swap D0 and sum its two 16-bit halves into D1 */
#include "kk_auto.h"

int Kk_002956(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x002956  andi.l #$1fff1fff, d0 */
    r->d[0] &= 0x1FFF1FFFu;

    /* 0x00295C  move.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0xFFFFu);

    /* 0x00295E  swap d0 */
    r->d[0] = ((r->d[0] << 16) | (r->d[0] >> 16)) & 0xFFFFFFFFu;

    /* 0x002960  add.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              ((uint16_t)(r->d[1] & 0xFFFFu) + (uint16_t)(r->d[0] & 0xFFFFu));

    /* 0x002962  rts */
    r->a[7] += 4u;
    return 0;
}
