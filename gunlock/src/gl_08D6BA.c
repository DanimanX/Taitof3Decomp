/* ROM 0x08D6BA: derive the two "percent" fields of the object at A4:
 *   t   = ((int32)*$10(A4)) >> 8) + 0x100          -> stored at $238(A4)
 *   q,r = 0x14000 / t   (divs.w, 32/16)            -> q at $236(A4), r in D5 high word
 *   $234(A4) = 0x100 - q
 * Only D4/D5 and those three Work RAM words change; the rts pops the caller's PC. */
#include "gl_auto.h"

int Gl_08D6BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    int32_t dividend, quotient, remainder;
    int16_t divisor;

    /* 0x08D6BA  move.l $10(a4),d4 */
    d4 = rd32(m, a4 + 0x0010u);
    /* 0x08D6BE  asr.l #$8,d4  (arithmetic, whole 32-bit register) */
    d4 = (uint32_t)(((int32_t)d4) >> 8);
    /* 0x08D6C6  addi.l #$100,d4 */
    d4 = d4 + 0x00000100u;
    /* 0x08D6CA  move.w d4,$238(a4) */
    wr16(m, a4 + 0x0238u, (uint16_t)d4);

    /* 0x08D6D0  move.l #$14000,d5 */
    d5 = 0x00014000u;
    /* 0x08D6D2  divs.w d4,d5 : 32-bit dividend D5 / signed 16-bit divisor (low word of D4)
     * quotient -> low word of D5, remainder -> high word; on overflow D5 is unchanged. */
    dividend = (int32_t)d5;
    divisor  = (int16_t)(uint16_t)d4;
    if (divisor != 0) {
        quotient  = dividend / divisor;
        remainder = dividend % divisor;
        if (quotient >= -32768 && quotient <= 32767)
            d5 = ((uint32_t)(uint16_t)remainder << 16) | (uint32_t)(uint16_t)quotient;
    }

    /* 0x08D6D6  move.w #$100,d4  (only the low word changes) */
    d4 = (d4 & 0xFFFF0000u) | 0x0100u;
    /* 0x08D6DA  sub.w d5,d4 */
    d4 = (d4 & 0xFFFF0000u) | (uint32_t)((uint16_t)0x0100u - (uint16_t)d5);
    /* 0x08D6DC  move.w d4,$234(a4) */
    wr16(m, a4 + 0x0234u, (uint16_t)d4);
    /* 0x08D6E0  move.w d5,$236(a4) */
    wr16(m, a4 + 0x0236u, (uint16_t)d5);

    r->d[4] = d4;
    r->d[5] = d5;

    /* 0x08D6E4  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
