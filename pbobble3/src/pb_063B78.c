/* ROM 0x063B78: step object script cursor A3=A4+0x1C via Pb_063C98 while delay A4+0x44 <= 0, decrement A4+0x44, and tail-jump to A4+0x0C. */
#include "pb_auto.h"

int Pb_063B78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t target;
    int16_t delay;
    int rc;

    r->a[3] = rd32(m, a4 + 0x1Cu);                  /* 0x063B78 movea.l $1c(a4), a3 */
    delay = (int16_t)rd16(m, a4 + 0x44u);           /* 0x063B7C tst.w $44(a4) */
    if (delay == 0) {                               /* 0x063B80 bne.b $63b8e */
        while ((int16_t)rd16(m, a4 + 0x44u) <= 0) { /* 0x063B82..0x063B86 tst.w $44(a4) ; bgt.b $63b8e */
            push_long(m, r, 0x00063B8Cu);           /* 0x063B88 bsr.w $63c98 */
            if ((rc = Pb_063C98(m, r)) < 0) {
                return rc;
            }
        }                                           /* 0x063B8C bra.b $63b82 */
    }

    wr16(m, a4 + 0x44u, (uint16_t)(rd16(m, a4 + 0x44u) - 1u)); /* 0x063B8E subq.w #$1, $44(a4) */
    target = rd32(m, a4 + 0x0Cu);                   /* 0x063B92 movea.l $c(a4), a0 */
    r->a[0] = target;
    if (target == 0x00063BAAu) {                    /* 0x063B96 jmp (a0) */
        return Pb_063BAA(m, r);
    }
    return -1;
}
