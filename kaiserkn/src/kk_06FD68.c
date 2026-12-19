/* ROM 0x06FD68: negate D0 byte, subtract D1 byte, return 0/-1/1 based on result */
#include "kk_auto.h"

int Kk_06FD68(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x06FD68  negx.b d0 — negate low byte of D0 (two's complement) */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint8_t neg = (uint8_t)(-(int8_t)(d0 & 0xFF));

    /* 0x06FD6A  sub.b d1, d0 — subtract low byte of D1 from negated D0 */
    uint8_t result = (uint8_t)(neg - (uint8_t)(d1 & 0xFF));

    /* 0x06FD6C  bne.b $6fd72 — branch if result != 0 */
    if (result != 0) {
        /* 0x06FD72  andi.b #$7, d0 — mask low 3 bits */
        uint8_t masked = result & 0x07;

        /* 0x06FD76  cmpi.b #$4, d0 — compare masked with 4 (unsigned) */
        if (masked < 4) {
            /* 0x06FD7C  move.w #$ffff, d0 */
            r->d[0] = 0x0000FFFFu;
        } else {
            /* 0x06FD82  moveq #$1, d0 */
            r->d[0] = 1u;
        }
    } else {
        /* 0x06FD6E  moveq #$0, d0 */
        r->d[0] = 0u;
    }

    /* rts */
    r->a[7] += 4u;
    return 0;
}
