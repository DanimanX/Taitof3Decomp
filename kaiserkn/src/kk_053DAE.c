/* ROM 0x053DAE: load low byte of D7 from A5+0x139F when A0 == 0x41138A, else from A5+0x13A1. */
#include "kk_auto.h"

int Kk_053DAE(const f3mem_t *m, f3regs_t *r)
{
    uint8_t val;

    if (r->a[0] == 0x0041138Au) {                                  /* 0x053DB2..0x053DBA cmpa.l #$41138a,a0 ; beq.b $53dbc ; bra.b $53dc2 */
        val = rd8(m, r->a[5] + 0x139Fu);                           /* 0x053DBC move.b $139f(a5),d7 ; 0x053DC0 bra.b $53dc6 */
    } else {
        val = rd8(m, r->a[5] + 0x13A1u);                           /* 0x053DC2 move.b $13a1(a5),d7 */
    }
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | val;
    r->a[7] += 4u;                                                 /* 0x053DC6 rts */
    return 0;
}
