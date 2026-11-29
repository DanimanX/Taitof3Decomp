/* ROM 0x0AED80: gate an object's "moving" flag byte A4+0xAD bit 0 against the
 * player state returned by 0x00471A: set it when D0.w (the followed player's
 * floor) is above A4+0x46 and the A4+0x5E bit 7 is clear, otherwise set it
 * only when A4+0x5E bit 6 is set, else clear it. */
#include "ea_auto.h"

int Ea_0AED80(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint8_t b;

    push_long(m, r, 0x000AED84u);                   /* 0x0AED80 jsr $471a.w */
    Ea_00471A(m, r);

    /* 0x0AED84 cmp.w $46(a4),d0 ; 0x0AED88 ble */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x46u)) {
        /* 0x0AED8A bftst $5e(a4){7:1} ; 0x0AED90 bne */
        if ((rd8(m, a4 + 0x5Eu) & 0x01u) == 0u) {
            b = (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u); /* 0x0AED92 bset.b #0 */
            wr8(m, a4 + 0xADu, b);
            r->a[7] += 4u;                          /* 0x0AEDA8 rts */
            return 0;
        }
    }

    /* 0x0AED9A bftst $5e(a4){6:1} ; 0x0AEDA0 bne */
    if ((rd8(m, a4 + 0x5Eu) & 0x02u) != 0u) {
        b = (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u);  /* 0x0AED92 bset.b #0 */
    } else {
        b = (uint8_t)(rd8(m, a4 + 0xADu) & 0xFEu);  /* 0x0AEDA2 bclr.b #0 */
    }
    wr8(m, a4 + 0xADu, b);

    r->a[7] += 4u;                                  /* 0x0AEDA8 rts */
    return 0;
}
