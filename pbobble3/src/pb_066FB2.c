/* ROM 0x066FB2: unpack (D0.w<<3)+1 pairs of 2bpp nibble-packed words from (A0)+ into planar bytes at 0x61E000 + (int16_t)(D1.w<<4). */
#include "pb_auto.h"

int Pb_066FB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x0061E000u;                      /* 0x066FB6 lea.l $61e000.l, a1 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t d1;
    uint16_t d2w, d3w, d4w;
    uint32_t x = (r->sr >> 4) & 1u;

    r->a[7] = save_sp;                              /* 0x066FB2 movem.l d1-d4/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->a[1]);

    x = (d0w >> 13) & 1u;                           /* 0x066FBC lsl.w #$3, d0 */
    d0w = (uint16_t)(d0w << 3);
    x = (d1w >> 12) & 1u;                           /* 0x066FBE lsl.w #$4, d1 */
    d1w = (uint16_t)(d1w << 4);
    a1 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x066FC0 adda.w d1, a1 */

    for (;;) {
        d2w = 0u;                                   /* 0x066FC2 clr.w d2 */
        d3w = 0u;                                   /* 0x066FC4 clr.w d3 */

        d1 = (uint32_t)rd16(m, a0) << 16;           /* 0x066FC6..0x066FCA clr.l d1 ; move.w (a0)+, d1 ; swap d1 */
        a0 += 2u;
        d4w = 3u;                                   /* 0x066FCC move.w #$3, d4 */
        for (;;) {
            uint16_t w;
            uint32_t nx;
            d1 = (d1 >> 4) | (d1 << 28);            /* 0x066FD0 ror.l #$4, d1 */
            w = (uint16_t)d1;
            w = (uint16_t)((w << 4) | (w >> 12));   /* 0x066FD2 rol.w #$4, d1 */
            nx = w & 1u;                            /* 0x066FD4 roxr.w #$1, d1 */
            w = (uint16_t)((w >> 1) | (x << 15));
            x = nx;
            nx = (d2w >> 15) & 1u;                  /* 0x066FD6 roxl.w #$1, d2 */
            d2w = (uint16_t)((d2w << 1) | x);
            x = nx;
            nx = w & 1u;                            /* 0x066FD8 roxr.w #$1, d1 */
            w = (uint16_t)((w >> 1) | (x << 15));
            x = nx;
            d1 = (d1 & 0xFFFF0000u) | w;
            nx = (d3w >> 15) & 1u;                  /* 0x066FDA roxl.w #$1, d3 */
            d3w = (uint16_t)((d3w << 1) | x);
            x = nx;
            if (d4w-- == 0u) {                      /* 0x066FDC dbra d4, $66fd0 */
                break;
            }
        }

        d1 = (uint32_t)rd16(m, a0) << 16;           /* 0x066FE0..0x066FE4 clr.l d1 ; move.w (a0)+, d1 ; swap d1 */
        a0 += 2u;
        d4w = 3u;                                   /* 0x066FE6 move.w #$3, d4 */
        for (;;) {
            uint16_t w;
            uint32_t nx;
            d1 = (d1 >> 4) | (d1 << 28);            /* 0x066FEA ror.l #$4, d1 */
            w = (uint16_t)d1;
            w = (uint16_t)((w << 4) | (w >> 12));   /* 0x066FEC rol.w #$4, d1 */
            nx = w & 1u;                            /* 0x066FEE roxr.w #$1, d1 */
            w = (uint16_t)((w >> 1) | (x << 15));
            x = nx;
            nx = (d2w >> 15) & 1u;                  /* 0x066FF0 roxl.w #$1, d2 */
            d2w = (uint16_t)((d2w << 1) | x);
            x = nx;
            nx = w & 1u;                            /* 0x066FF2 roxr.w #$1, d1 */
            w = (uint16_t)((w >> 1) | (x << 15));
            x = nx;
            d1 = (d1 & 0xFFFF0000u) | w;
            nx = (d3w >> 15) & 1u;                  /* 0x066FF4 roxl.w #$1, d3 */
            d3w = (uint16_t)((d3w << 1) | x);
            x = nx;
            if (d4w-- == 0u) {                      /* 0x066FF6 dbra d4, $66fea */
                break;
            }
        }

        wr8(m, a1++, (uint8_t)d3w);                 /* 0x066FFA move.b d3, (a1)+ */
        wr8(m, a1++, (uint8_t)d2w);                 /* 0x066FFC move.b d2, (a1)+ */
        if (d0w-- == 0u) {                          /* 0x066FFE dbra d0, $66fc2 */
            d0w = 0xFFFFu;
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x067002 movem.l (a7)+, d1-d4/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x067006 rts */
    return 0;
}
