/* ROM 0x08D226: query P1 start/credit state via 0x0027E2 and select prompt string in A0 via 0x08D24A. */
#include "pb_auto.h"

int Pb_08D226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D22Cu);                   /* 0x08D226 jsr $27e2.l */
    if (Pb_0027E2(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]); /* 0x08D22C ext.w d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x240Cu)); /* 0x08D22E move.w -$240c(a5), d1 */

    push_long(m, r, 0x0008D236u);                   /* 0x08D232 bsr.w $8d24a */
    if (Pb_08D24A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x08D236 rts */
    return 0;
}
