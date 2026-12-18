/* ROM 0x032042: return 0 if neither projectile A3+0x2C nor A3+0x30 is active, else compute facing-signed projectile delta via 0x02ACB4 and negate D0.w. */
#include "kk_auto.h"

int Kk_032042(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    r->d[0] = 0u;                                                  /* 0x032042 moveq #$0,d0 */
    a0 = rd32(m, a3 + 0x2Cu);                                      /* 0x032044 movea.l $2c(a3),a0 */
    if ((int8_t)rd8(m, a0 + 1u) >= 0) {                            /* 0x032048..0x03204C tst.b $1(a0) ; bmi.b $32058 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x03204E movea.l $30(a3),a0 */
        if ((int8_t)rd8(m, a0 + 1u) >= 0) {                        /* 0x032052..0x032056 tst.b $1(a0) ; bpl.b $32060 */
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x032060 rts */
            return 0;
        }
    }

    r->a[0] = a0;
    push_long(m, r, 0x0003205Eu);                                  /* 0x032058 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(uint16_t)r->d[0])); /* 0x03205E neg.w d0 */
    r->a[7] += 4u;                                                 /* 0x032060 rts */
    return 0;
}
