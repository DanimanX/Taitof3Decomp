/* ROM 0x02A770: set fighter status byte A2+0x67 (0xF3/0xEF/0xF1/0xED) from D6 bits 31..30 and A5+0x3161 bit 5. */
#include "kk_auto.h"

int Kk_02A770(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d6 = r->d[6];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint8_t flag = (uint8_t)(rd8(m, a5 + 0x3161u) & 0x20u);

    if ((d6 & 0x80000000u) == 0u && (d6 & 0x40000000u) != 0u) {    /* 0x02A770..0x02A77A btst #$1f,d6 ; bne ; btst #$1e,d6 ; bne */
        /* 0x02A794 (no capture reaches it yet, not counted) */
        wr8(m, a2 + 0x67u, flag ? 0xEDu : 0xF1u);                  /* 0x02A794..0x02A7A4 */
    } else {
        wr8(m, a2 + 0x67u, flag ? 0xEFu : 0xF3u);                  /* 0x02A77C..0x02A784 (0x02A78C no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                                 /* 0x02A78A/0x02A792/0x02A7A2/0x02A7AA rts */
    return 0;
}
