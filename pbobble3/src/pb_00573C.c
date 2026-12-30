/* ROM 0x00573C: format 32-bit unsigned value arg0 as arg1 zero-padded decimal (attr, digit) words into arg2, returning end ptr in D0. */
#include "pb_auto.h"

int Pb_00573C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x00573C link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint32_t d1, a0;
    uint16_t d2w, d3w, d0w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x005740 movem.l d1-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->d[4]);
    wr32(m, save_sp + 16u, r->a[0]);

    d1 = rd32(m, a6_frame + 8u);                    /* 0x005744 move.l $8(a6), d1 */
    d2w = rd16(m, a6_frame + 12u);                  /* 0x005748 move.w $c(a6), d2 */
    a0 = rd32(m, a6_frame + 14u);                   /* 0x00574C movea.l $e(a6), a0 */
    d3w = rd16(m, a6_frame + 18u);                  /* 0x005750 move.w $12(a6), d3 */

    d3w &= 0x003Fu;                                 /* 0x005754 andi.w #$3f, d3 */
    d3w = (uint16_t)((d3w >> 7) | (d3w << 9));      /* 0x005758 ror.w #$7, d3 */
    d3w |= 0x0030u;                                 /* 0x00575A ori.w #$30, d3 */

    d0w = (uint16_t)(d2w + d2w);                    /* 0x00575E..0x005760 move.w d2, d0 ; add.w d0, d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x005762 adda.w d0, a0 */
    r->d[0] = a0;                                   /* 0x005764 move.l a0, d0 */

    d2w = (uint16_t)(d2w - 1u);                     /* 0x005766 subq.w #$1, d2 */
    for (;;) {
        uint32_t rem = d1 % 10u;                    /* 0x005768 divu.l #$a, d4:d1 */
        uint16_t w;
        d1 /= 10u;
        w = (uint16_t)((uint16_t)rem + d3w);        /* 0x005770 add.w d3, d4 */
        a0 -= 2u;                                   /* 0x005772 move.w d4, -(a0) */
        wr16(m, a0, w);
        if (d2w == 0u) {                            /* 0x005774 dbra d2, $5768 */
            break;
        }
        d2w--;
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x005778 movem.l (a7)+, d1-d4/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->d[4] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x00577C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00577E rts */
    return 0;
}
