/* ROM 0x0640BC: run object bytecode commands via Pb_06416E while A4+0x44 <= 0, decrement A4+0x44, and jump to [A4+0x0C]. */
#include "pb_auto.h"

int Pb_0640BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t target;

    r->a[3] = rd32(m, a4 + 0x1Cu);                  /* 0x0640BC movea.l $1c(a4), a3 */
    while ((int16_t)rd16(m, a4 + 0x44u) <= 0) {     /* 0x0640C0..0x0640CA tst.w $44(a4) ; bgt.b $640cc ; bsr.w $6416e ; bra.b $640c0 */
        int rc;
        push_long(m, r, 0x000640CAu);               /* 0x0640C6 bsr.w $6416e */
        rc = Pb_06416E(m, r);
        if (rc < 0) {
            return rc;
        }
    }

    wr16(m, a4 + 0x44u, (uint16_t)(rd16(m, a4 + 0x44u) - 1u)); /* 0x0640CC subq.w #$1, $44(a4) */

    target = rd32(m, a4 + 0x0Cu);                   /* 0x0640D0 jmp ([$c, a4]) */
    switch (target) {
    case 0x00064324u:
        return Pb_064324(m, r);
    case 0x000645D4u:
        return Pb_0645D4(m, r);
    default:
        return -1;
    }
}
