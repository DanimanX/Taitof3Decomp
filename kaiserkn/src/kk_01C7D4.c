/* ROM 0x01C7D4: clear A2+0x54, face opponent via Kk_0076F0, tick animation via Kk_0066DE until A2+0x5E is non-zero, clear A2+0x5E, and branch to 0x01B8B8. */
#include "kk_auto.h"

int Kk_01C7D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01C7D4 clr.w $54(a2) */

    push_long(m, r, 0x0001C7DCu);                                  /* 0x01C7D8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x01C7DC..0x01C7E0 tst.w $5e(a2) ; bne.b $1c7e8 */
        push_long(m, r, 0x0001C7E6u);                              /* 0x01C7E2 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x01C7E8 clr.w $5e(a2) */
    return 0;                                                      /* 0x01C7EC bra.w $1b8b8 (dispatcher, stack untouched) */
}
