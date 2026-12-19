/* ROM 0x04D1CE: decrement a countdown timer in a 0x20-byte struct array at A5+0x5798;
 * when a timer reaches -1, reinitialize it from D3/D2 and load a handler pointer. */
#include "kk_auto.h"

int Kk_04D1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 + 0x5798u;   /* 0x04D1CE lea.l $5798(a5), a0 */

    /* 0x04D1D2 move.w d7, -(a7) */
    sp -= 2u;
    wr16(m, sp, (uint16_t)r->d[7]);

    /* 0x04D1D4 move.w #$2f, d7 */
    r->d[7] = 0x002Fu;

    /* 0x04D1D8 subq.w #$1, (a0) */
    {
        int16_t val = (int16_t)rd16(m, a0);
        val -= 1;
        wr16(m, a0, (uint16_t)val);
        if (val < 0) goto found_zero;
    }

    /* 0x04D1DC lea.l $20(a0), a0 */
    a0 += 0x20u;

    /* 0x04D1E0 dbra d7, $4d1d8 */
    r->d[7] = (uint32_t)((int16_t)(uint16_t)r->d[7] - 1);
    if ((int16_t)(uint16_t)r->d[7] != -1) goto loop1;

    /* 0x04D1E4 move.w (a7)+, d7 */
    r->d[7] = rd16(m, sp);
    sp += 2u;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;

loop1:
    /* 0x04D1D8 subq.w #$1, (a0) */
    {
        int16_t val = (int16_t)rd16(m, a0);
        val -= 1;
        wr16(m, a0, (uint16_t)val);
        if (val < 0) goto found_zero;
    }
    /* 0x04D1DC lea.l $20(a0), a0 */
    a0 += 0x20u;
    /* 0x04D1E0 dbra d7, $4d1d8 */
    r->d[7] = (uint32_t)((int16_t)(uint16_t)r->d[7] - 1);
    if ((int16_t)(uint16_t)r->d[7] != -1) goto loop1;

    /* 0x04D1E4 move.w (a7)+, d7 */
    r->d[7] = rd16(m, sp);
    sp += 2u;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;

found_zero:
    /* 0x04D1E8 move.w #$2f, (a0) */
    wr16(m, a0, 0x002Fu);
    /* 0x04D1EC clr.w $1a(a0) */
    wr16(m, a0 + 0x1Au, 0u);
    /* 0x04D1F0 clr.w $2(a0) */
    wr16(m, a0 + 0x02u, 0u);
    /* 0x04D1F4 clr.w $1e(a0) */
    wr16(m, a0 + 0x1Eu, 0u);
    /* 0x04D1F8 move.w d3, $1c(a0) */
    wr16(m, a0 + 0x1Cu, (uint16_t)r->d[3]);
    /* 0x04D1FC swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x04D1FE move.w d3, $18(a0) */
    wr16(m, a0 + 0x18u, (uint16_t)r->d[3]);
    /* 0x04D202 move.w d2, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)r->d[2];
    /* 0x04D204 swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x04D206 clr.w d2 */
    r->d[2] &= 0xFFFF0000u;
    /* 0x04D208 clr.w d3 */
    r->d[3] &= 0xFFFF0000u;
    /* 0x04D20A movem.l d0-d3, $8(a0) */
    wr32(m, a0 + 0x08u, r->d[0]);
    wr32(m, a0 + 0x0Cu, r->d[1]);
    wr32(m, a0 + 0x10u, r->d[2]);
    wr32(m, a0 + 0x14u, r->d[3]);
    /* 0x04D210 move.l $4d1b6(pc, d4.w), $4(a0) ; index *4 */
    {
        uint32_t tbl_addr = 0x04D1B6u + (uint32_t)(int32_t)r->d[4] * 4u;
        wr32(m, a0 + 0x04u, rd32(m, tbl_addr));
    }

    /* 0x04D216 bra.b $4d21e */
    goto skip_body;

loop2_body:
    /* 0x04D218 tst.w (a0) */
    {
        int16_t val = (int16_t)rd16(m, a0);
        if (val >= 0) {
            /* 0x04D21C subq.w #$1, (a0) */
            wr16(m, a0, (uint16_t)(val - 1));
        }
    }

skip_body:
    /* 0x04D21E lea.l $20(a0), a0 */
    a0 += 0x20u;
    /* 0x04D222 dbra d7, $4d218 */
    r->d[7] = (uint32_t)((int16_t)(uint16_t)r->d[7] - 1);
    if ((int16_t)(uint16_t)r->d[7] != -1) goto loop2_body;

    /* 0x04D226 move.w (a7)+, d7 */
    r->d[7] = rd16(m, sp);
    sp += 2u;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
