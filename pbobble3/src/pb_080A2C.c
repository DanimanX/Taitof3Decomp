/* ROM 0x080A2C: per-frame Game Over / fade / sprite buffer swap task loop yielding via trap #5. */
#include "pb_auto.h"

int Pb_080A2C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x00080A2Cu: {
        uint32_t sp = r->a[7];                      /* 0x080A2C trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00080A2Eu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }
    case 0x00080A2Eu:
        push_long(m, r, 0x00080A32u);               /* 0x080A2E bsr.w $80a4c */
        if ((rc = Pb_080A4C(m, r)) < 0) {
            return rc;
        }
        push_long(m, r, 0x00080A36u);               /* 0x080A32 bsr.w $80a3c */
        if ((rc = Pb_080A3C(m, r)) < 0) {
            return rc;
        }
        push_long(m, r, 0x00080A3Au);               /* 0x080A36 bsr.w $80a44 */
        if ((rc = Pb_080A44(m, r)) < 0) {
            return rc;
        }
        r->pc = 0x00080A2Cu;                        /* 0x080A3A bra.b $80a2c */
        return 0;
    default:
        return -1;
    }
}
