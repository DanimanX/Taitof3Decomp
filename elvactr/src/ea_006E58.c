/* ROM 0x006E58: decompress/decode data from A0 to 0x61E000 using bit-shuffling */
#include "ea_auto.h"

int Ea_006E58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x61E000u + (uint32_t)(int32_t)(int16_t)((uint16_t)r->d[1] << 4);
    uint32_t count = (uint16_t)((uint16_t)r->d[0] << 3);
    uint32_t sp = r->a[7];

    r->a[7] = sp - 20u;                            /* 0x006E58 movem.l d1-d4/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    for (uint32_t i = 0; i <= count; i++) {        /* 0x006E68..0x006EA4 dbra d0 */
        uint16_t d2w = 0, d3w = 0;                 /* 0x006E68 clr.w d2 / 0x006E6A clr.w d3 */
        uint32_t d1 = (uint32_t)rd16(m, a0) << 16; /* 0x006E6C..0x006E70 */
        a0 += 2;
        for (int j = 0; j < 4; j++) {              /* 0x006E72..0x006E82 dbra d4 */
            uint16_t d1w = (uint16_t)d1;
            uint16_t d2w_cur = d2w;
            uint16_t d3w_cur = d3w;
            uint8_t x = 0;

            // 006E76 ror.l #4, d1
            x = (uint8_t)((d1 >> 3) & 1);
            d1 = (d1 >> 4) | (d1 << 28);
            d1w = (uint16_t)d1;

            // 006E78 rol.w #4, d1
            x = (uint8_t)((d1w >> 15) & 1);
            d1w = (d1w << 4) | (d1w >> 12);
            
            // 006E7A roxr.w #1, d1
            uint8_t x1 = (uint8_t)(d1w & 1);
            d1w = (d1w >> 1) | (x << 15);
            x = x1;
            
            // 006E7C roxl.w #1, d2
            uint8_t x2 = (uint8_t)((d2w_cur >> 15) & 1);
            d2w_cur = (d2w_cur << 1) | x;
            x = x2;
            
            // 006E7E roxr.w #1, d1
            uint8_t x3 = (uint8_t)(d1w & 1);
            d1w = (d1w >> 1) | (x << 15);
            x = x3;
            
            // 006E80 roxl.w #1, d3
            uint8_t x4 = (uint8_t)((d3w_cur >> 15) & 1);
            d3w_cur = (d3w_cur << 1) | x;
            x = x4;
            
            d2w = d2w_cur;
            d3w = d3w_cur;
        }
        d1 = (uint32_t)rd16(m, a0) << 16;          /* 0x006E86..0x006E8A */
        a0 += 2;
        for (int j = 0; j < 4; j++) {              /* 0x006E8C..0x006E9C dbra d4 */
            uint16_t d1w = (uint16_t)d1;
            uint16_t d2w_cur = d2w;
            uint16_t d3w_cur = d3w;
            uint8_t x = 0;

            // 006E90 ror.l #4, d1
            x = (uint8_t)((d1 >> 3) & 1);
            d1 = (d1 >> 4) | (d1 << 28);
            d1w = (uint16_t)d1;

            // 006E92 rol.w #4, d1
            x = (uint8_t)((d1w >> 15) & 1);
            d1w = (d1w << 4) | (d1w >> 12);
            
            // 006E94 roxr.w #1, d1
            uint8_t x1 = (uint8_t)(d1w & 1);
            d1w = (d1w >> 1) | (x << 15);
            x = x1;
            
            // 006E96 roxl.w #1, d2
            uint8_t x2 = (uint8_t)((d2w_cur >> 15) & 1);
            d2w_cur = (d2w_cur << 1) | x;
            x = x2;
            
            // 006E98 roxr.w #1, d1
            uint8_t x3 = (uint8_t)(d1w & 1);
            d1w = (d1w >> 1) | (x << 15);
            x = x3;
            
            // 006E9A roxl.w #1, d3
            uint8_t x4 = (uint8_t)((d3w_cur >> 15) & 1);
            d3w_cur = (d3w_cur << 1) | x;
            x = x4;
            
            d2w = d2w_cur;
            d3w = d3w_cur;
        }
        wr8(m, a1, (uint8_t)d3w);                  /* 0x006EA0 move.b d3, (a1)+ */
        a1 += 1;
        wr8(m, a1, (uint8_t)d2w);                  /* 0x006EA2 move.b d2, (a1)+ */
        a1 += 1;
    }

    r->a[0] = a0;                                  /* 0x006EA8 movem.l (a7)+, d1-d4/a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;   /* 0x006EA4 dbra d0 ends at -1 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x006EAC rts */
    return 0;
}
