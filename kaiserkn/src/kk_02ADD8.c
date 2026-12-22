/* ROM 0x02ADD8: compute a scaled value from a field at offset 0x34 of the first
 * non-zero-flagged object pointer (from A3+0x2C or A3+0x30); returns 0x7FFF if
 * both are zero-flagged, otherwise abs(field) << 4 + 0x10 in D0 low word. */
#include "kk_auto.h"

int Kk_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0, flag, val;

    /* 0x02ADD8: movea.l $2c(a3), a0 */
    a0 = rd32(m, a3 + 0x2Cu);
    r->a[0] = a0;

    /* 0x02ADDC: tst.b $1(a0) */
    flag = rd8(m, a0 + 1u);

    /* 0x02ADE0: bne.b $2ADF2 */
    if (flag != 0) goto l_adf2;

    /* 0x02ADE2: movea.l $30(a3), a0 */
    a0 = rd32(m, a3 + 0x30u);
    r->a[0] = a0;

    /* 0x02ADE6: tst.b $1(a0) */
    flag = rd8(m, a0 + 1u);

    /* 0x02ADEA: bne.b $2ADF2 */
    if (flag != 0) goto l_adf2;

    /* 0x02ADEC: move.w #$7FFF, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;

    /* 0x02ADF0: rts */
    r->a[7] += 4u;
    return 0;

l_adf2:
    /* 0x02ADF2: move.l $34(a0), d0 */
    val = rd32(m, a0 + 0x34u);
    r->d[0] = val;

    /* 0x02ADF6: bpl.b $2ADFA */
    if ((int32_t)val >= 0) goto l_adfa;

    /* 0x02ADF8: neg.l d0 */
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);

l_adfa:
    /* 0x02ADFA: lsl.l #$4, d0 */
    r->d[0] <<= 4;

    /* 0x02ADFC: swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);

    /* 0x02ADFE: addi.w #$10, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0x10u);

    /* 0x02AE02: rts */
    r->a[7] += 4u;
    return 0;
}
