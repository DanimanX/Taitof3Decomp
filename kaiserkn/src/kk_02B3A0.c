/* ROM 0x02B3A0: update fighter status byte via Kk_02A770 and decrement timer A2+0x11E. */
#include "kk_auto.h"

int Kk_02B3A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint8_t st = rd8(m, a2 + 0x67u);
    uint16_t timer;

    /* 0x02B3A0..0x02B3B6 cmpi.b #$ff/$f7/$fb,$67(a2) ; beq */
    if (st != 0xFFu && st != 0xF7u && st != 0xFBu) {
        push_long(m, r, 0x0002B3BEu);                              /* 0x02B3B8 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    timer = rd16(m, a2 + 0x11Eu);                                  /* 0x02B3BE tst.w $11e(a2) */
    if (timer != 0u) {                                             /* 0x02B3C2 beq.b $2b3c8 */
        wr16(m, a2 + 0x11Eu, (uint16_t)(timer - 1u));              /* 0x02B3C4 subq.w #$1,$11e(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u && rd8(m, a5 + 0x139Au) != 0u) { /* 0x02B3C8..0x02B3D2 */
        /* 0x02B3D4 (no capture reaches it yet, not counted) -> 0x000A86 (task yield) */
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x02B3E4 rts */
    return 0;
}
