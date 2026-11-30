/* ROM 0x045B5C: music service entry: outside the game modes >= 2 or when
 * nothing is fading (A5+0x20CC) or pending (A5+0x21DC), run the request
 * service 0x045B74 (bmi / fall-through); otherwise just flag A5+0x21DD = 1
 * (0x045C74). */
#include "bb_auto.h"

int Bb_045B5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (!((uint8_t)(rd8(m, a5 - 0x326Bu) - 2u) & 0x80u)) { /* 0x045B5C cmpi.b #2 ; bmi 0x045B74 */
        if (rd16(m, a5 + 0x20CCu) != 0u || rd8(m, a5 + 0x21DCu) != 0u) { /* 0x045B64 / 0x045B6C bne 0x045C74 */
            wr8(m, a5 + 0x21DDu, 1u);           /* 0x045C74 */
            r->a[7] += 4u;                      /* 0x045C7A rts */
            return 0;
        }
    }
    return Bb_045B74(m, r);                     /* 0x045B74 (same frame) */
}
