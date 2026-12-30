/* ROM 0x096A20: map state bytes 0x41F85E and 0x41F77E through ROM tables 0x096A40 and 0x096A45 to A5+0x308A and A5+0x3070. */
#include "pb_auto.h"

int Pb_096A20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t idx0 = rd8(m, 0x0041F85Eu);             /* 0x096A20..0x096A22 moveq #0,d0 ; move.b $41f85e,d0 */
    uint16_t d0w;
    uint8_t val1;

    wr8(m, a5 + 0x308Au, rd8(m, 0x00096A40u + (uint32_t)idx0)); /* 0x096A28 move.b $96a40(pc,d0.w),$308a(a5) */

    d0w = rd16(m, 0x0041F77Eu);                     /* 0x096A2E move.w $41f77e,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    val1 = rd8(m, (uint32_t)((int32_t)0x00096A45 + (int32_t)(int16_t)d0w)); /* 0x096A34..0x096A36 */
    r->d[1] = (uint32_t)val1;
    wr16(m, a5 + 0x3070u, (uint16_t)val1);          /* 0x096A3A move.w d1,$3070(a5) */

    r->a[7] += 4u;                                  /* 0x096A3E rts */
    return 0;
}
