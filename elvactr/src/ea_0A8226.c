/* ROM 0x0A8226: set a4+0x52 to 4 or -4 depending on whether a4+0xAC is zero */
#include "ea_auto.h"

int Ea_0A8226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t val;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 4u; /* 0x0A8226 move.w #$4, d0 */
    val = rd16(m, a4 + 0xACu);               /* 0x0A822A tst.w $ac(a4) */
    if (val != 0) {                          /* 0x0A822E beq.b $a8232 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFCu; /* 0x0A8230 neg.w d0 */
    }
    wr16(m, a4 + 0x52u, (uint16_t)r->d[0]); /* 0x0A8232 move.w d0, $52(a4) */
    r->a[7] = r->a[7] + 4u;                 /* 0x0A8236 rts */
    return 0;
}
