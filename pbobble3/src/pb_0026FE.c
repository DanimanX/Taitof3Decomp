/* ROM 0x0026FE: debounce coin switch bit D2 of D1 when coin enabled (A5-0x697);
 * increments counter at (A0) up to 0x1D (above 0x1D halts with coin error),
 * or clears (A0) when switch released / disabled. */
#include "pb_auto.h"

int Pb_0026FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t bit = r->d[2] & 31u;

    if (((r->d[1] >> bit) & 1u) != 0u && rd8(m, a5 - 0x0697u) != 0u) { /* 0x0026FE..0x002706 */
        uint8_t cnt = (uint8_t)(rd8(m, a0) + 1u); /* 0x002708 addq.b #1,(a0) */
        wr8(m, a0, cnt);
        if (cnt > 0x1Du) {                        /* 0x00270A cmpi.b #$1d,(a0); bhi $2738 */
            return -1;                            /* 0x2738 coin error halt (no capture reaches it yet, not counted) */
        }
        r->a[7] = sp + 4u;                        /* 0x002710 rts */
        return 0;
    }
    wr8(m, a0, 0u);                               /* 0x002712 clr.b (a0) */
    r->a[7] = sp + 4u;                            /* 0x002714 rts */
    return 0;
}
