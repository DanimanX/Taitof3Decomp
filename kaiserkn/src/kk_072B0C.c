/* ROM 0x072B0C: decode packed 16-bit commands from (A0) into 4-byte records at (A1),
 * scaling each field by fixed-point coefficients loaded from $6DD0(A5). */
#include "kk_auto.h"

int Kk_072B0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    int32_t  i;

    /* 0x072B0C: movem.l d2-d7,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] +  0u, d2);
    wr32(m, r->a[7] +  4u, d3);
    wr32(m, r->a[7] +  8u, d4);
    wr32(m, r->a[7] + 12u, d5);
    wr32(m, r->a[7] + 16u, d6);
    wr32(m, r->a[7] + 20u, d7);

    /* 0x072B10: move.w d1,d7 ; lsl.w #4,d7 ; addi.w #f,d7 */
    i = (uint16_t)(((uint16_t)r->d[1] << 4) + 0xFu);                                            /* 0x072B12 lsl.w #$4, d7 ; 0x072B14 addi.w #$f, d7 */

    /* 0x072B18: movem.l $6DD0(a5),d4-d6 */
    d4 = rd32(m, a5 + 0x6DD0u);
    d5 = rd32(m, a5 + 0x6DD4u);
    d6 = rd32(m, a5 + 0x6DD8u);

    /* 0x072B1E: loop */
    for (;;) {
        uint16_t cmd;
        uint16_t d1;

        /* 0x072B1E: move.w (a0)+,d0 */
        cmd = (uint16_t)rd16(m, a0);
        a0 += 2u;

        /* 0x072B20-0x072B30: extract bits 12-15, rotate left 5, add bit 3 shifted right 3 */
        {
            uint16_t t2 = (uint16_t)(cmd & 0xF000);
            uint16_t t3 = (uint16_t)(cmd & 0x0008);
            t2 = (uint16_t)((t2 << 5) | (t2 >> 11));   /* rol.w #5 */
            t3 = (uint16_t)(t3 >> 3);
            d3 = (uint16_t)(t3 + t2);
        }

        /* 0x072B32: move.w d3,d1 */
        d1 = (uint16_t)d3;

        /* 0x072B34-0x072B46: extract bits 8-11, shift right 7, add bit 2 shifted right 2 */
        {
            uint16_t t2 = (uint16_t)(cmd & 0x0F00);
            uint16_t t3 = (uint16_t)(cmd & 0x0004);
            t2 = (uint16_t)(t2 >> 7);
            t3 = (uint16_t)(t3 >> 2);
            d1 = (uint16_t)(d1 + t2 + t3);
        }

        /* 0x072B48-0x072B5A: extract bits 4-7, shift right 3, add bit 2 shifted right 1 */
        {
            uint16_t t2 = (uint16_t)(cmd & 0x00F0);
            uint16_t t3 = (uint16_t)(cmd & 0x0004);
            t2 = (uint16_t)(t2 >> 3);
            t3 = (uint16_t)(t3 >> 1);
            d1 = (uint16_t)(d1 + t2 + t3);
        }

        /* 0x072B5C: mulu.w #$B0,d1 */
        r->d[1] = (uint32_t)d1 * 0x00B0u;
        d1 = (uint16_t)r->d[1];

        /* 0x072B60: clr.b (a1)+ */
        wr8(m, a1, 0u);
        a1 += 1u;

        /* 0x072B62-0x072B6E: muls.w d4,d0 ; swap/add/swap ; move.b d0,(a1)+ */
        {
            uint32_t prod = (uint32_t)((int32_t)(int16_t)d1 * (int32_t)(int16_t)d4);
            r->d[0] = (prod << 16) | (uint16_t)((prod >> 16) + (d4 >> 16));
            wr8(m, a1, (uint8_t)r->d[0]);
            a1 += 1u;
        }

        /* 0x072B70-0x072B7C: muls.w d5,d0 ; swap/add/swap ; move.b d0,(a1)+ */
        {
            uint32_t prod = (uint32_t)((int32_t)(int16_t)d1 * (int32_t)(int16_t)d5);
            r->d[0] = (prod << 16) | (uint16_t)((prod >> 16) + (d5 >> 16));
            wr8(m, a1, (uint8_t)r->d[0]);
            a1 += 1u;
        }

        /* 0x072B7E-0x072B8A: muls.w d6,d0 ; swap/add/swap ; move.b d0,(a1)+ */
        {
            uint32_t prod = (uint32_t)((int32_t)(int16_t)d1 * (int32_t)(int16_t)d6);
            r->d[0] = (prod << 16) | (uint16_t)((prod >> 16) + (d6 >> 16));
            wr8(m, a1, (uint8_t)r->d[0]);
            a1 += 1u;
        }

        /* 0x072B8C: dbra d7,$72B1E */
        i--;
        if (i >= 0)
            continue;
        break;
    }

    /* 0x072B90: movem.l (a7)+,d2-d7 */
    d2 = rd32(m, r->a[7] +  0u);
    d3 = rd32(m, r->a[7] +  4u);
    d4 = rd32(m, r->a[7] +  8u);
    d5 = rd32(m, r->a[7] + 12u);
    d6 = rd32(m, r->a[7] + 16u);
    d7 = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;

    /* 0x072B94: rts */
    r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
    r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1;
    return 0;
}
