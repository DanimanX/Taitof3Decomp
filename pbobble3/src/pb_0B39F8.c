/* ROM 0x0B39F8: bounce moving object A0 against horizontal/top/bottom playfield bounds and return bounce flags (1=X, 2=Y) in D1.w. */
#include "pb_auto.h"

int Pb_0B39F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = set_word(r->d[1], 0u);            /* 0x0B39F8 clr.w d1 */
    uint16_t d0w;
    int bounce_x = 0;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B39FA..0x0B3A00 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(((uint16_t)rd8(m, 0x0041F828u) << 4) - 0x0018u); /* 0x0B3A04..0x0B3A0E (no capture reaches it yet, not counted) */
        d0 = (uint32_t)d0w;                         /* 0x0B3A04 (no capture reaches it yet, not counted) */
        if ((int16_t)d0w < (int16_t)rd16(m, a0 + 0x0Cu)) { /* 0x0B3A12..0x0B3A16 (no capture reaches it yet, not counted) */
            bounce_x = 1;
        }
    } else {
        d0w = 0x0008u;                              /* 0x0B3A1C move.w #$8, d0 */
        d0 = set_word(d0, d0w);
        if ((int16_t)d0w > (int16_t)rd16(m, a0 + 0x0Cu)) { /* 0x0B3A20..0x0B3A24 cmp.w $c(a0), d0 ; ble.b $b3a34 */
            bounce_x = 1;
        }
    }

    if (bounce_x) {
        wr16(m, a0 + 0x0Cu, d0w);                   /* 0x0B3A26 (no capture reaches it yet, not counted) */
        wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u)); /* 0x0B3A2A (no capture reaches it yet, not counted) */
        d1 = set_word(d1, 1u);                      /* 0x0B3A30 (no capture reaches it yet, not counted) */
    }

    d0w = 0x000Eu;                                  /* 0x0B3A34 move.w #$e, d0 */
    {
        uint16_t mode = rd16(m, 0x0041F76Eu);       /* 0x0B3A38..0x0B3A4A */
        if (mode != 0u && mode != 1u) {
            d0w = (uint16_t)(d0w - 8u);             /* 0x0B3A4C (no capture reaches it yet, not counted) */
        }
    }

    if ((rd8(m, a0 + 0x24u) & 0x80u) != 0u) {       /* 0x0B3A50..0x0B3A56 btst.b #$7, $24(a0) ; beq.w $b3a70 */
        if ((int16_t)d0w > (int16_t)rd16(m, a0 + 0x0Eu)) { /* 0x0B3A5A..0x0B3A5E cmp.w $e(a0), d0 ; ble.b $b3a7e */
            wr16(m, a0 + 0x0Eu, d0w);               /* 0x0B3A60 (no capture reaches it yet, not counted) */
            wr8(m, a0 + 0x24u, (uint8_t)(rd8(m, a0 + 0x24u) ^ 0x80u)); /* 0x0B3A64 (no capture reaches it yet, not counted) */
            d1 = set_word(d1, 2u);                  /* 0x0B3A6A (no capture reaches it yet, not counted) */
        }
    } else {
        d0w = (uint16_t)(d0w + 0x00E0u);            /* 0x0B3A70 (no capture reaches it yet, not counted) */
        if (d0w < rd16(m, a0 + 0x0Eu)) {            /* 0x0B3A74..0x0B3A78 (no capture reaches it yet, not counted) */
            wr8(m, a0, (uint8_t)(rd8(m, a0) & 0x7Fu)); /* 0x0B3A7A (no capture reaches it yet, not counted) */
        }
    }

    r->d[0] = set_word(d0, d0w);
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0B3A7E rts */
    return 0;
}
