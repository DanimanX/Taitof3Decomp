/* ROM 0x0BF320: conditionally negate D0 based on bit 0 of D1, then store to A5+0x1C12 */
#include "ea_auto.h"

int Ea_0BF320(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_val = (uint16_t)rd16(m, a5 + 0x1BB0u); /* 0x0BF320 move.w $1bb0(a5), d0 */
    uint16_t d1_val = (uint16_t)rd16(m, a5 + 0x1BD4u); /* 0x0BF324 move.w $1bd4(a5), d1 */

    /* Update D0 low word, preserve high word */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_val;

    /* Update D1 low word, preserve high word */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_val;

    if ((d1_val & 1) == 0) { /* 0x0BF328 btst.b #$0, d1 ; 0x0BF32C bne.b $bf330 */
        d0_val = (uint16_t)(-(int16_t)d0_val); /* 0x0BF32E neg.w d0 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_val; /* the negated word stays in D0 */
    wr16(m, a5 + 0x1C12u, d0_val); /* 0x0BF330 move.w d0, $1c12(a5) */

    /* 0x0BF334 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
