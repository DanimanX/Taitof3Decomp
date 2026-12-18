/* ROM 0x0380E2: update fighter AI guard/facing via Kk_02A770 unless A2+0x67 is 0xFF/0xF7/0xFB, decrement A2+0x11E if non-zero, and return unless A2+0 >= 0 and A5+0x139A != 0 (yield loop via 0x000A86). */
#include "kk_auto.h"

int Kk_0380E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint8_t st = rd8(m, a2 + 0x67u);
    uint16_t timer;

    if (st != 0xFFu && st != 0xF7u && st != 0xFBu) {               /* 0x0380E2..0x0380F8 */
        push_long(m, r, 0x00038100u);                              /* 0x0380FA jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    timer = rd16(m, a2 + 0x011Eu);                                 /* 0x038100..0x038104 tst.w $11e(a2) ; beq.b $3810a */
    if (timer != 0u) {
        wr16(m, a2 + 0x011Eu, (uint16_t)(timer - 1u));             /* 0x038106 subq.w #$1,$11e(a2) */
    }

    if ((int8_t)rd8(m, a2) < 0 || rd8(m, a5 + 0x139Au) == 0u) {    /* 0x03810A..0x038114 tst.b (a2) ; bmi.b $38126 ; tst.b $139a(a5) ; beq.b $38126 */
        r->a[7] += 4u;                                             /* 0x038126 rts */
        return 0;
    }

    /* 0x038116..0x038124 (no capture reaches it yet, not counted) -> 0x000A86 (task yield loop) */
    return -1;
}
