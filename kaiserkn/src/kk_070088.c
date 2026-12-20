/* ROM 0x070088: read a map byte pair at (A0): D0.b = first + 0x80, D1 = second << 5 */
#include "kk_auto.h"

int Kk_070088(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b = rd8(m, r->a[0]);                                   /* 0x070088 move.b (a0)+, d0 */
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(b + 0x80u);      /* 0x07008A addi.b #$80, d0 */
    r->d[1] = 0u;                                                  /* 0x07008E moveq #0, d1 */
    r->d[1] = rd8(m, r->a[0]);                                     /* 0x070090 move.b (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 5));         /* 0x070092 lsl.w #5, d1 */
    r->a[7] += 4u;                                                 /* 0x070094 rts */
    return 0;
}
