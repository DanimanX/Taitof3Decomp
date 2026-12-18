/* ROM 0x02D740: AI mid-range attack decision handler; when A3+0x1A != 0 checks (A2+1)&3 and exits to 0x02D4D8, else enters PRNG/approach/attack (0x02AC2E / 0x02A902). */
#include "kk_auto.h"

int Kk_02D740(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if (rd16(m, a3 + 0x1Au) != 0u) {                               /* 0x02D740..0x02D744 tst.w $1a(a3) ; bne.w $2d7d4 */
        uint8_t d0b = rd8(m, a2 + 1u) & 0x03u;                     /* 0x02D7D4..0x02D7D8 move.b $1(a2),d0 ; andi.b #$3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x02D7DC bne.w $2d4d8 */
            return 0;                                              /* exits to 0x02D4D8 (stack untouched) */
        }
        /* 0x02D7E0..0x02D82E (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    /* 0x02D748..0x02D780 (no capture reaches it yet, not counted) -> 0x001FFA -> 0x02AC2E -> 0x02A902 -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
