/* ROM 0x0C997E: while the stage-segment index (A5+0x1C02) is still below 4 and
 * the BG scroll accumulator (A5+0x1BAC, word) has passed 0x380, park the X
 * offset of both background layer scroll shadows at -1160 (0xFB78):
 *
 *   0C997E  cmpi.w #$4, $1c02(a5)   ; segment index
 *   0C9984  bge.b  $c999a           ; index >= 4 -> nothing
 *   0C9986  cmpi.w #$380, $1bac(a5)
 *   0C998C  ble.b  $c999a           ; scroll <= 0x380 -> nothing
 *   0C998E  move.w #$fb78, -$774(a5) ; layer A X = -1160
 *   0C9994  move.w #$fb78, $168(a5)  ; layer B X = -1160
 *   0C999A  rts
 *
 * No register is touched; only those two Work RAM words change. Both compares
 * are signed 16-bit (cmpi.w + bge/ble). Called from the stage script at
 * 0C981C (bsr.w), i.e. once per frame while that stage's script is active. */
#include "ea_auto.h"

int Ea_0C997E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 + 0x1C02u) < 4) {              /* 0x0C997E..0x0C9984 */
        if ((int16_t)rd16(m, a5 + 0x1BACu) > 0x380) {      /* 0x0C9986..0x0C998C */
            wr16(m, a5 - 0x774u, 0xFB78u);                 /* 0x0C998E */
            wr16(m, a5 + 0x168u, 0xFB78u);                 /* 0x0C9994 */
        }
    }
    r->a[7] += 4u;                                         /* 0x0C999A rts */
    return 0;
}
