/* ROM 0x007420: XOR the low 3 bits of bytes at A2+0x68 and A2+0x69 into D0 */
#include "kk_auto.h"

int Kk_007420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x007420 move.b $68(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x68u);

    /* 0x007424 move.b $69(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);

    /* 0x007428 andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0x0007u));

    /* 0x00742C andi.w #$7, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0x0007u));

    /* 0x007430 eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] ^ r->d[1]) & 0x0000FFFFu);

    /* 0x007432 rts */
    r->a[7] += 4u;
    return 0;
}
