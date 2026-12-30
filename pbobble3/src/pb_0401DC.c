/* ROM 0x0401DC: set bit $A000 in $626000 line-RAM and fill $61C000 tilemap words from stack args (row, count, attr). */
#include "pb_auto.h"

int Pb_0401DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 12u;
    uint16_t d0w, d1w, cnt;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x0401DC link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x0401E0 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    d0w = rd16(m, a6_frame + 8u);                   /* 0x0401E4 move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 10u);                  /* 0x0401E8 move.w $a(a6), d1 */
    wr16(m, save_sp - 4u, d0w);                     /* 0x0401EC movem.w d0-d1, -(a7) */
    wr16(m, save_sp - 2u, d1w);

    d0w = (uint16_t)(d0w + rd16(m, a5 - 0x0504u));  /* 0x0401F0 add.w -$504(a5), d0 */
    d0w &= 0x00FFu;                                 /* 0x0401F4 andi.w #$ff, d0 */
    a0 = 0x00626000u + (uint32_t)(int32_t)(int16_t)d0w * 2u; /* 0x0401F8 lea.l $626000(d0.w * 2), a0 */

    cnt = (uint16_t)(d1w - 1u);                     /* 0x040204 subq.w #$1, d1 */
    do {                                            /* 0x040206..0x040208 */
        wr16(m, a0, rd16(m, a0) | 0xA000u);         /* 0x040206 or.w d0, (a0)+ */
        a0 += 2u;
    } while (cnt-- != 0u);

    d0w = rd16(m, save_sp - 4u);                    /* 0x04020C movem.w (a7)+, d0-d1 */
    d1w = rd16(m, save_sp - 2u);
    d0w = (uint16_t)((d0w & 0x00F8u) << 4);         /* 0x040210..0x040214 andi.w #$f8, d0 ; lsl.w #$4, d0 */
    a0 = 0x0061C000u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x040216 lea.l $61c000(d0.w), a0 */

    d1w = (uint16_t)((d1w & 0x00F8u) << 3);         /* 0x04021E..0x040222 andi.w #$f8, d1 ; lsl.w #$3, d1 */
    cnt = (uint16_t)(d1w - 1u);                     /* 0x040224 subq.w #$1, d1 */

    d0w = rd16(m, a6_frame + 12u) & 0x003Fu;        /* 0x040226..0x04022A move.w $c(a6), d0 ; andi.w #$3f, d0 */
    d0w = (uint16_t)(((d0w >> 7) | (d0w << 9)) | 0x0100u); /* 0x04022E..0x040230 ror.w #$7, d0 ; ori.w #$100, d0 */
    do {                                            /* 0x040234..0x040236 */
        wr16(m, a0, d0w);                           /* 0x040234 move.w d0, (a0)+ */
        a0 += 2u;
    } while (cnt-- != 0u);

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04023A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04023E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x040240 rts */
    return 0;
}
