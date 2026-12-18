/* ROM 0x036A18: AI branch on A3+0x1A: if non-zero and D2.w < 0x80 with (A2+1 & 3) != 0 exit to 0x0367D6, else yield via 0x02AAB8/0x02A902 -> 0x000A86. */
#include "kk_auto.h"

int Kk_036A18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if (rd16(m, a3 + 0x1Au) != 0u) {                               /* 0x036A18..0x036A1C tst.w $1a(a3) ; bne.w $36aa4 */
        uint8_t d0b;
        if ((uint16_t)r->d[2] >= 0x0080u) {                        /* 0x036AA4..0x036AA8 cmpi.w #$80, d2 ; bcc.w $3697a */
            /* 0x03697A (no capture reaches it yet, not counted) -> 0x02A770 / 0x02AB1E -> 0x000A86 */
            return -1;
        }
        d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);                  /* 0x036AAC..0x036AB0 move.b $1(a2), d0 ; andi.b #$3, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x036AB4 bne.w $367d6 */
            return 0;                                              /* exits to 0x0367D6 (stack untouched) */
        }
        /* 0x036AB8 (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    /* 0x036A20..0x036A62 (no capture reaches it yet, not counted) -> 0x001FFA -> Kk_02AC2E -> 0x02A902 / 0x02AA3C -> 0x000A86 */
    return -1;
}
