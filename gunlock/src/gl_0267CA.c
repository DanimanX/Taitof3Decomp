/* ROM 0x0267CA: print one hex digit of (byte at A4+0x82) + 1 into the tilemap
 * cursor A0 through 0x0024E6, then return. */
#include "gl_auto.h"

int Gl_0267CA(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] += 2u;                                  /* 0x0267CA addq.l #$2,a0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x82u); /* 0x0267CC move.b $82(a4),d2 */
    {
        uint8_t b = (uint8_t)((uint8_t)r->d[2] + 1u); /* 0x0267D0 addq.b #$1,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;      /* 0x0267D2 move.b d2,d0 */
    }
    push_long(m, r, 0x0267DAu);                     /* 0x0267D4 jsr $24e6.l */
    if (Gl_0024E6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x0267DA rts */
    return 0;
}
