/* ROM 0x0C1D98: store the sign-extended low byte of D0 at A4+0x96 and set the
 * mode word at A4+0x98 to 2, or to 4 when bit 6 of D2 is set:
 *
 *   0C1D98  ext.w    D0              ; low word = signed byte D0.b
 *   0C1D9A  move.w   D0,$96(A4)
 *   0C1D9E  move.w   #$2,$98(A4)
 *   0C1DA4  andi.w   #$40,D2         ; Z set when bit 6 clear
 *   0C1DA8  beq.b    0C1DB0
 *   0C1DAA  move.w   #$4,$98(A4)
 *   0C1DB0  rts
 *
 * Only D0 (low word), D2 (low word) and those two RAM words change. The rts
 * pops the caller's return address. */
#include "ea_auto.h"

int Ea_0C1D98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;

    w = (uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu);   /* 0x0C1D98 ext.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
    wr16(m, a4 + 0x0096u, w);                           /* 0x0C1D9A */

    wr16(m, a4 + 0x0098u, 2u);                          /* 0x0C1D9E */

    w = (uint16_t)(r->d[2] & 0x0040u);                  /* 0x0C1DA4 andi.w #$40 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)w;
    if (w != 0u)                                        /* 0x0C1DA8 beq.b */
        wr16(m, a4 + 0x0098u, 4u);                      /* 0x0C1DAA */

    r->a[7] = sp + 4u;                                  /* 0x0C1DB0 rts */
    return 0;
}
