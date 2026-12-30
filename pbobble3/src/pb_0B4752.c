/* ROM 0x0B4752: add 4-byte big-endian BCD value at (A2) into player score at A0+0x78, saturating at 0x99999999. */
#include "pb_auto.h"

int Pb_0B4752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[0] + 0x7Cu;                      /* 0x0B4752..0x0B4754 */
    uint32_t a2 = r->a[2] + 4u;                         /* 0x0B475A */
    uint8_t x = (uint8_t)((r->sr >> 4) & 1u);
    int i;

    for (i = 0; i < 4; i++) {                           /* 0x0B4760..0x0B4766 abcd.b -(a2),-(a1) */
        uint8_t src, dst;
        uint16_t lo, res;

        a2 -= 1u;
        a1 -= 1u;
        src = rd8(m, a2);
        dst = rd8(m, a1);
        lo = (uint16_t)((dst & 0x0Fu) + (src & 0x0Fu) + x);
        res = (uint16_t)dst + (uint16_t)src + x;
        if (lo > 9u) {
            res += 6u;
        }
        if (res > 0x99u) {
            res += 0x60u;
            x = 1u;
        } else {
            x = 0u;
        }
        wr8(m, a1, (uint8_t)res);
    }
    r->a[1] = a1;
    r->a[2] = a2;
    if (x != 0u) {                                      /* 0x0B4768 bcc.b $b4772 */
        wr32(m, r->a[0] + 0x78u, 0x99999999u);          /* 0x0B476A (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                      /* 0x0B4772 rts */
    return 0;
}
