/* ROM 0x0A6764: draw "AREA <d6>" vertically into tilemap 0x61C8A8 when A2-0x64 is zero. */
#include "gl_auto.h"

int Gl_0A6764(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[2] - 0x64u);     /* 0x0A6764 move.w -$64(a2), d0 */
    uint16_t d1 = 0x2000u;
    uint32_t a0 = 0x0061C8A8u;
    uint32_t a1 = 0x000A77ECu;
    uint16_t d7;

    r->d[0] = set_word(r->d[0], d0);
    if (d0 != 0u) {                             /* 0x0A6768 bne.b $a6790 */
        /* 0x0A6790 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->d[7] = 4u;                               /* 0x0A677A moveq #$4, d7 */
    d7 = 4u;
    do {                                        /* 0x0A677C..0x0A6784 dbra d7 */
        d1 = (uint16_t)((d1 & 0xFF00u) | rd8(m, a1++)); /* 0x0A677C move.b (a1)+, d1 */
        wr16(m, a0, d1);                        /* 0x0A677E move.w d1, (a0) */
        a0 += 0x80u;                            /* 0x0A6780 adda.w #$80, a0 */
        d7 = (uint16_t)(d7 - 1u);
    } while (d7 != 0xFFFFu);

    d1 = (uint16_t)((d1 & 0xFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u)); /* 0x0A6788..0x0A678A */
    wr16(m, a0, d1);                            /* 0x0A678E move.w d1, (a0) */

    r->d[1] = set_word(r->d[1], d1);
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0A6790 rts */
    return 0;
}
