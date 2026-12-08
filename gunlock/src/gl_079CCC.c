/* ROM 0x079CCC: D4 = $100 - ($14000 / (word@$11(A1)+$100)) (clamped to 0 when the
 * result is negative), then D0-D2 <- ($8,A4)..($10,A4), D3 = 0, A0 <- $0C2762. */
#include "gl_auto.h"

int Gl_079CCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d4, d1;
    int64_t num, den, q, rem;

    d4 = 0x00014000u;                                          /* 0x079CCC move.l #$14000,d4 */

    d1 = (r->d[1] & 0xFFFF0000u)                                /* 0x079CD2 move.w $11(a1),d1 */
       | (uint32_t)rd16(m, a1 + 0x11u);
    d1 = (d1 & 0xFFFF0000u)                                     /* 0x079CD6 addi.w #$100,d1  */
       | (uint32_t)(uint16_t)((uint16_t)(d1 & 0xFFFFu) + 0x0100u);

    /* 0x079CDA divs.w d1,d4 : whole D4 / signed 16-bit divisor ->
     * quotient in the LOW word, remainder in the HIGH word (D4 is fully rewritten);
     * on overflow the dividend is left alone. */
    num = (int32_t)d4;
    den = (int16_t)(uint16_t)d1;
    if (den != 0) {
        q = num / den;
        if (q <= 32767 && q >= -32768) {
            rem = num - q * den;
            d4 = ((uint32_t)(uint16_t)(uint32_t)rem << 16) | ((uint32_t)q & 0xFFFFu);
        }
    }

    d4 = (d4 & 0xFFFF0000u)                                     /* 0x079CDC neg.w d4 */
       | (uint32_t)(uint16_t)(0 - (int)(uint16_t)(d4 & 0xFFFFu));
    d4 = (d4 & 0xFFFF0000u)                                     /* 0x079CDE addi.w #$100,d4 */
       | (uint32_t)(uint16_t)((uint16_t)(d4 & 0xFFFFu) + 0x0100u);

    if (d4 & 0x00008000u)                                       /* 0x079CE2 bpl.b $79CE6 */
        d4 = 0u;                                                /* 0x079CE4 moveq #$0,d4   */

    r->d[4] = d4;

    r->d[0] = rd32(m, a4 + 0x08u);                              /* 0x079CE6 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);

    r->d[3] = 0u;                                               /* 0x079CEC moveq #$0,d3   */
    r->a[0] = 0x000C2762u;                                      /* 0x079CEE lea.l $c2762.l,a0 */

    r->a[7] = sp + 4u;                                          /* 0x079CF4 rts */
    return 0;
}
