/* ROM 0x00747E: check bits 1-2 of high nibbles at A2+0x66/0x67; if both zero,
 * D0 = D0 ^ D1 (always 0), else D0 unchanged; return. */
#include "kk_auto.h"

int Kk_00747E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x00747E  move.b $66(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 0x66u);

    /* 0x007482  move.b $67(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 0x67u);

    /* 0x007486  lsr.b #$4, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] & 0xFFu) >> 4);

    /* 0x007488  lsr.b #$4, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((r->d[1] & 0xFFu) >> 4);

    /* 0x00748A  andi.w #$6, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0x0006u));

    /* 0x00748E  cmpi.w #$6, d0 */
    /* 0x007492  bne.b $74BA */
    if ((r->d[0] & 0xFFFFu) != 0x0006u) {
        r->d[0] = 0u;                               /* 0x0074BA moveq #$0, d0 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    /* 0x007494  andi.w #$6, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0x0006u));

    /* 0x007498  bne.b $74BA */
    if ((r->d[1] & 0xFFFFu) != 0u) {
        r->d[0] = 0u;                               /* 0x0074BA moveq #$0, d0 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    /* 0x00749A  eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] ^ r->d[1]) & 0xFFFFu);

    /* 0x00749C  rts */
    r->pc = rd32(m, r->a[7]);
    r->a[7] = r->a[7] + 4u;
    return 0;
}
