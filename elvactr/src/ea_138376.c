/* ROM 0x138376: decrement A4+0x2A, if >0 return; else increment A4+0x28, use it as index to load from table at 0x138392 into A4+0x2A */
#include "ea_auto.h"

int Ea_138376(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t val;

    val = rd16(m, a4 + 0x2Au);       /* 0x138376 subq.w #$1, $2a(a4) */
    val--;
    wr16(m, a4 + 0x2Au, val);

    if ((int16_t)val > 0) {          /* 0x13837A bgt.w $138390 */
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    val = rd16(m, a4 + 0x28u);      /* 0x13837E addq.w #$1, $28(a4) */
    val++;
    wr16(m, a4 + 0x28u, val);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | val; /* 0x138382 move.w $28(a4), d0 */

    val = rd16(m, 0x138392u + ((uint16_t)r->d[0] & 0xFFFFu) * 2u); /* 0x138386 move.w $138392(pc, d0.w), $2a(a4) */
    wr16(m, a4 + 0x2Au, val);

    r->a[7] = r->a[7] + 4u;         /* 0x138390 rts */
    return 0;
}
