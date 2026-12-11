/* ROM 0x0A4C5E: Draw next char from (A2)+ via Gl_00252A using tilemap cursor +0x4(A1) and store updated cursor. */
#include "gl_auto.h"

int Gl_0A4C5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint8_t ch = rd8(m, a2);                        /* 0x0A4C5E move.b (a2)+, d1 */

    r->a[2] = a2 + 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
    r->a[0] = rd32(m, a1 + 4u);                     /* 0x0A4C60 movea.l $4(a1), a0 */
    push_long(m, r, 0x000A4C6Au);                   /* 0x0A4C64 jsr $252a.l */
    if (Gl_00252A(m, r) < 0)
        return -1;

    wr32(m, a1 + 4u, r->a[0]);                      /* 0x0A4C6A move.l a0, $4(a1) */
    r->a[7] += 4u;                                  /* 0x0A4C6E rts */
    return 0;
}
