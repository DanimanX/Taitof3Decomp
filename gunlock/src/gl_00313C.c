/* ROM 0x00313C: convert 1 packed 15-bit RGB word at (A0)+ into a 32-bit palette long at (A1)+ using ROM LUTs. */
#include "gl_auto.h"

int Gl_00313C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t raw = rd16(m, a0);                 /* 0x00313C move.w (a0)+, d0 */
    uint16_t w0 = (uint16_t)(raw & (uint16_t)r->d[3]); /* 0x003142 and.w d3, d0 */
    uint16_t w1 = (uint16_t)((raw & (uint16_t)r->d[4]) >> 5); /* 0x003146..0x003148 */
    uint16_t w2 = (uint16_t)(raw & (uint16_t)r->d[5]); /* 0x00314A and.w d5, d2 */
    uint32_t d0;

    w0 = (uint16_t)((w0 << 6) | (w0 >> 10));    /* 0x003144 rol.w #$6, d0 */
    d0 = rd32(m, 0x0029A8u + (uint32_t)((int32_t)(int16_t)w0 * 4)); /* 0x00314C */
    d0 += rd32(m, 0x002A28u + (uint32_t)((int32_t)(int16_t)w1 * 4)); /* 0x003152 */
    d0 += rd32(m, 0x002AA8u + (uint32_t)((int32_t)(int16_t)w2 * 4)); /* 0x003158 */
    wr32(m, a1, d0);                            /* 0x00315E move.l d0, (a1)+ */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], w1);
    r->d[2] = set_word(r->d[2], w2);
    r->a[0] = a0 + 2u;
    r->a[1] = a1 + 4u;
    r->a[7] += 4u;                              /* 0x003160 rts */
    return 0;
}
