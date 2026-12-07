/* ROM 0x0030D0: convert 4 packed 15-bit RGB words at (A0)+ into 4 32-bit palette longs at (A1)+ using ROM LUTs (falls through into 0x003118 and 0x00313C). */
#include "gl_auto.h"

int Gl_0030D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t mask0 = (uint16_t)r->d[3];
    uint16_t mask1 = (uint16_t)r->d[4];
    uint16_t mask2 = (uint16_t)r->d[5];
    uint32_t d0 = r->d[0];
    uint16_t w1 = (uint16_t)r->d[1];
    uint16_t w2 = (uint16_t)r->d[2];
    int i;

    /* 0x0030D0..0x00315E: 2 words here, falling through into 0x003118 (1) and 0x00313C (1) */
    for (i = 0; i < 4; i++) {
        uint16_t raw = rd16(m, a0);             /* move.w (a0)+, d0 */
        uint16_t w0 = (uint16_t)(raw & mask0);  /* and.w d3, d0 */
        a0 += 2u;
        w0 = (uint16_t)((w0 << 6) | (w0 >> 10)); /* rol.w #$6, d0 */
        w1 = (uint16_t)((raw & mask1) >> 5);    /* and.w d4, d1 ; lsr.w #$5, d1 */
        w2 = (uint16_t)(raw & mask2);           /* and.w d5, d2 */

        d0 = rd32(m, 0x0029A8u + (uint32_t)((int32_t)(int16_t)w0 * 4));
        d0 += rd32(m, 0x002A28u + (uint32_t)((int32_t)(int16_t)w1 * 4));
        d0 += rd32(m, 0x002AA8u + (uint32_t)((int32_t)(int16_t)w2 * 4));
        wr32(m, a1, d0);                        /* move.l d0, (a1)+ */
        a1 += 4u;
    }

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], w1);
    r->d[2] = set_word(r->d[2], w2);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x003160 rts */
    return 0;
}
