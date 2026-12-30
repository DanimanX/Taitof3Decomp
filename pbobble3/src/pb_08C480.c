/* ROM 0x08C480: set bits 10..8 to arg3 in words [arg1..arg2] of line RAM at 0x626000 + *(A5-0x626). */
#include "pb_auto.h"

int Pb_08C480(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x08C480 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint16_t d0w, d1w, d6w, d7w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x08C484 movem.l d0-d1/d6-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    d0w = rd16(m, a6_frame + 12u);                      /* 0x08C488 move.w $c(a6), d0 */
    d6w = rd16(m, a6_frame + 8u);                       /* 0x08C48C move.w $8(a6), d6 */
    d7w = rd16(m, a6_frame + 10u);                      /* 0x08C490 move.w $a(a6), d7 */

    a0 = 0x00626000u;                                   /* 0x08C494 movea.l #$626000, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08C49A adda.w -$626(a5), a0 */
    a0 += (uint32_t)((int32_t)(int16_t)d6w * 2);        /* 0x08C49E lea.l (a0, d6.w*2), a0 */
    d7w = (uint16_t)(d7w - d6w);                        /* 0x08C4A2 sub.w d6, d7 */

    for (;;) {
        d1w = rd16(m, a0);                              /* 0x08C4A4 move.w (a0), d1 */
        d1w = (uint16_t)((d1w & 0xF8FFu) | ((d0w & 7u) << 8)); /* 0x08C4A6 bfins d0, d1{21:3} */
        wr16(m, a0, d1w);                               /* 0x08C4AA move.w d1, (a0)+ */
        a0 += 2u;
        d7w = (uint16_t)(d7w - 1u);                     /* 0x08C4AC dbra d7, $8c4a4 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x08C4B0 movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x08C4B4 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x08C4B6 rts */
    return 0;
}
