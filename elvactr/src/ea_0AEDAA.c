/* ROM 0x0AEDAA: elevator/object "at floor?" flag. Ea_00471A picks the
 * player the object follows and returns that player's floor word in D0; the
 * object's +0x46 holds its own floor. Bit 0 of the flag byte A4+0xAD is set
 * when the object's floor is above the player's (D0 > word A4+0x46, signed),
 * cleared otherwise:
 *
 *   0AEDAA  jsr 0x00471A
 *   0AEDAE  cmp.w A4+0x46,D0
 *   0AEDB2  ble.b 0x0AEDBC          (D0 <= floor: clear)
 *   0AEDB4  bset.b #0,A4+0xAD
 *   0AEDBA  bra.b 0x0AEDC2
 *   0AEDBC  bclr.b #0,A4+0xAD
 *   0AEDC2  rts
 *
 * Capture: A4 = 0x41A000, two runs (flag byte 0xFF with floor 0x7FFF ->
 * clear to 0xFE; flag 0x00 with floor 0x8000 -> set to 0x01), merged. */
#include "ea_auto.h"

int Ea_0AEDAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t floor_w;
    uint8_t flag;

    push_long(m, r, 0x0AEDAEu);                    /* 0x0AEDAA jsr $471a.w */
    Ea_00471A(m, r);                               /* pops the return address */
    d0 = r->d[0];
    floor_w = rd16(m, a4 + 0x0046u);               /* 0x0AEDAE cmp.w $46(a4),d0 */
    flag = rd8(m, a4 + 0x00ADu);
    if ((int16_t)(uint16_t)d0 <= (int16_t)floor_w) /* 0x0AEDB2 ble */
        flag = (uint8_t)(flag & 0xFEu);            /* 0x0AEDBC bclr.b #0 */
    else
        flag = (uint8_t)(flag | 0x01u);            /* 0x0AEDB4 bset.b #0 */
    wr8(m, a4 + 0x00ADu, flag);
    r->a[7] += 4u;                                 /* 0x0AEDC2 rts */
    return 0;
}
