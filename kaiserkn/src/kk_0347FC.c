/* ROM 0x0347FC: return 0 if neither projectile A3+0x2C nor A3+0x30 is active, else compute facing-signed projectile delta via 0x02ACB4 and negate D0.w. */
#include "kk_auto.h"

int Kk_0347FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    r->d[0] = 0u;                                                  /* 0x0347FC moveq #$0,d0 */
    a0 = rd32(m, a3 + 0x2Cu);                                      /* 0x0347FE movea.l $2c(a3),a0 */
    if ((int8_t)rd8(m, a0 + 1u) >= 0) {                            /* 0x034802..0x034806 tst.b $1(a0) ; bmi.b $34812 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x034808 movea.l $30(a3),a0 */
        if ((int8_t)rd8(m, a0 + 1u) >= 0) {                        /* 0x03480C..0x034810 tst.b $1(a0) ; bpl.b $3481a */
            r->a[0] = a0;
            r->sr = (uint16_t)((r->sr & 0xFFF0u) | (rd8(m, a0 + 1u) == 0u ? 4u : 0u)); /* its flags: a beq / bmi after the rts reads them */
            r->a[7] += 4u;                                         /* 0x03481A rts */
            return 0;
        }
    }

    r->a[0] = a0;
    push_long(m, r, 0x00034818u);                                  /* 0x034812 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(uint16_t)r->d[0])); /* 0x034818 neg.w d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | ((r->d[0] & 0x8000u) != 0u ? 8u : (uint16_t)r->d[0] == 0u ? 4u : 0u)); /* its flags: a beq / bmi after the rts reads them */
    r->a[7] += 4u;                                                 /* 0x03481A rts */
    return 0;
}
