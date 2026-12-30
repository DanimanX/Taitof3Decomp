/* ROM 0x066BBE: format bitcount D1 (arg1) bits of long D7 (arg0) from MSB to LSB as (2*attr, 'H'/'L') pairs at dst (arg2), returning dst end ptr in D0. */
#include "pb_auto.h"

int Pb_066BBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                            /* 0x066BBE link.w a6, #$0 */
    uint32_t d7, a0;
    uint16_t d1_w, d2_w;

    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 16u;                               /* 0x066BC2 movem.l d1-d2/d7/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d7 = rd32(m, a6_frame + 8u);                            /* 0x066BC6 move.l $8(a6), d7 */
    d1_w = rd16(m, a6_frame + 12u);                         /* 0x066BCA move.w $c(a6), d1 */
    a0 = rd32(m, a6_frame + 14u);                           /* 0x066BCE movea.l $e(a6), a0 */
    d2_w = rd16(m, a6_frame + 18u);                         /* 0x066BD2 move.w $12(a6), d2 */
    d2_w = (uint16_t)(d2_w + d2_w);                         /* 0x066BD6 add.w d2, d2 */

    while (1) {
        d1_w = (uint16_t)(d1_w - 1u);                       /* 0x066BD8 subq.w #$1, d1 */
        if ((int16_t)d1_w < 0) {                            /* 0x066BDA blt.b $66bee */
            break;
        }
        wr8(m, a0, (uint8_t)d2_w);                          /* 0x066BDC move.b d2, (a0)+ */
        a0 += 1u;
        if ((d7 & (1u << (d1_w & 31u))) == 0u) {            /* 0x066BDE..0x066BE0 btst.l d1, d7 ; bne.b $66be8 */
            wr8(m, a0, 0x4Cu);                              /* 0x066BE2 move.b #$4c, (a0)+ ('L') */
            a0 += 1u;
        } else {
            wr8(m, a0, 0x48u);                              /* 0x066BE8 move.b #$48, (a0)+ ('H') */
            a0 += 1u;
        }
    }

    r->d[0] = a0;                                           /* 0x066BEE move.l a0, d0 */
    r->d[1] = rd32(m, r->a[7] + 0u);                        /* 0x066BF0 movem.l (a7)+, d1-d2/d7/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[6] = rd32(m, a6_frame);                            /* 0x066BF4 unlk a6 */
    r->a[7] = sp + 4u;                                      /* 0x066BF6 rts */
    return 0;
}
