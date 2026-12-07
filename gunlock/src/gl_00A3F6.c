/* ROM 0x00A3F6: compute 10-bit fixed-point sine of angle D0 (0..0x3FF -> signed long in D0, A0 = table base). */
#include "gl_auto.h"

int Gl_00A3F6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(r->d[0] & 0x03FFu); /* 0x00A3F6 andi.w #$3ff, d0 */
    uint32_t a0;
    int16_t val;

    if (d0 >= 0x0300u) {                        /* 0x00A3FA..0x00A3FE cmpi/bcc */
        d0 &= 0x00FFu;                          /* 0x00A440 */
        a0 = 0x0000A66Cu;                       /* 0x00A444 lea $a66c(pc), a0 */
        d0 = (uint16_t)(-(int16_t)d0);          /* 0x00A448 neg.w d0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x00A44A */
        val = (int16_t)(-val);                  /* 0x00A44E neg.w d0 */
    } else if (d0 >= 0x0200u) {                 /* 0x00A400..0x00A404 cmpi/bcc */
        d0 &= 0x00FFu;                          /* 0x00A42E */
        a0 = 0x0000A46Cu;                       /* 0x00A432 lea $a46c(pc), a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x00A436 */
        val = (int16_t)(-val);                  /* 0x00A43A neg.w d0 */
    } else if (d0 >= 0x0100u) {                 /* 0x00A406..0x00A40A cmpi/bcc */
        d0 &= 0x00FFu;                          /* 0x00A41C */
        a0 = 0x0000A66Cu;                       /* 0x00A420 lea $a66c(pc), a0 */
        d0 = (uint16_t)(-(int16_t)d0);          /* 0x00A424 neg.w d0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x00A426 */
    } else {
        d0 &= 0x00FFu;                          /* 0x00A40C */
        a0 = 0x0000A46Cu;                       /* 0x00A410 lea $a46c(pc), a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x00A414 */
    }

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;           /* ext.l d0 */
    r->a[7] += 4u;                              /* rts */
    return 0;
}
