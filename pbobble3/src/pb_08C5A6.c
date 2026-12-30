/* ROM 0x08C5A6: set bits [8:0] of (arg1 - arg0 + 1) words starting at 0x627400 + A5[-0x626] + arg0 to ((arg4 & 1) << 8) | ((arg2 & 0xF) << 4) | (arg3 & 0xF). */
#include "pb_auto.h"

int Pb_08C5A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08C5A6 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint16_t d0w, d1w, d2w, d7w, field;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x08C5AA movem.l d0-d2/d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    d1w = rd16(m, a6_frame + 8u);                   /* 0x08C5AE move.w $8(a6), d1 */
    a0 = 0x00627400u;                               /* 0x08C5B2 movea.l #$627400, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08C5B8 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08C5BC adda.w d1, a0 */

    d7w = rd16(m, a6_frame + 0x0Au);                /* 0x08C5BE move.w $a(a6), d7 */
    d7w = (uint16_t)(d7w - d1w);                    /* 0x08C5C2 sub.w d1, d7 */

    d0w = rd16(m, a6_frame + 0x0Cu);                /* 0x08C5C4 move.w $c(a6), d0 */
    d1w = rd16(m, a6_frame + 0x0Eu);                /* 0x08C5C8 move.w $e(a6), d1 */
    d2w = rd16(m, a6_frame + 0x10u);                /* 0x08C5CC move.w $10(a6), d2 */
    field = (uint16_t)((d1w & 0x000Fu) |            /* 0x08C5D0 bfins d0, d1{24:4} */
                       ((d0w & 0x000Fu) << 4) |     /* 0x08C5D4 bfins d2, d1{23:1} */
                       ((d2w & 0x0001u) << 8));

    for (;;) {                                      /* 0x08C5D8..0x08C5E0 */
        uint16_t v = (uint16_t)((rd16(m, a0) & 0xFE00u) | field); /* 0x08C5DA bfins d1, d2{23:9} */
        wr16(m, a0, v);                             /* 0x08C5DE move.w d2, (a0)+ */
        a0 += 2u;
        if (d7w == 0u) {
            break;
        }
        d7w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C5E4 movem.l (a7)+, d0-d2/d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C5E8 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C5EA rts */
    return 0;
}
