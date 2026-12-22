/* ROM 0x009226: test menu: fill a palette row at A0 with the colour of the levels D2, D3, D4 (table 0x0088D0..). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_009226(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x002ED4u + (uint32_t)(int32_t)(int16_t)r->d[2] * 1u))); /* 0x009226 move.b $2ed4(tab, d2.w * 1), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00922C swap d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x002ED4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 1u))); /* 0x00922E move.b $2ed4(tab, d3.w * 1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 8));           /* 0x009234 lsl.w #$8, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x002ED4u + (uint32_t)(int32_t)(int16_t)r->d[4] * 1u))); /* 0x009236 move.b $2ed4(tab, d4.w * 1), d0 */
    r->a[0] += 4u;                                                   /* 0x00923C addq.l #$4, a0 */
    r->d[1] = 0x1Eu;                                                 /* 0x00923E moveq #$1e, d1 */
L_009240:
    wr32(m, r->a[0], r->d[0]);                                       /* 0x009240 move.l d0, (a0)+ */
    r->a[0] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x009242 dbra d1, $9240 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_009240;
    r->pc = rd32(m, r->a[7]);                                        /* 0x009246 rts */
    r->a[7] += 4u;
    return 0;
}
