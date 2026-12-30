/* ROM 0x005702: format D1 bits of D7 as (attr<<1, 'H'/'L') byte pairs into A0, returning end ptr in D0. */
#include "pb_auto.h"

int Pb_005702(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x005702 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint32_t d7, a0;
    uint16_t d1w, d2w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x005706 movem.l d1-d2/d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);

    d7 = rd32(m, a6_frame + 8u);                        /* 0x00570A move.l $8(a6), d7 */
    d1w = rd16(m, a6_frame + 12u);                      /* 0x00570E move.w $c(a6), d1 */
    a0 = rd32(m, a6_frame + 14u);                       /* 0x005712 movea.l $e(a6), a0 */
    d2w = rd16(m, a6_frame + 18u);                      /* 0x005716 move.w $12(a6), d2 */
    d2w = (uint16_t)(d2w + d2w);                        /* 0x00571A add.w d2, d2 */

    for (;;) {
        d1w = (uint16_t)(d1w - 1u);                     /* 0x00571C subq.w #1, d1 */
        if ((int16_t)d1w < 0) {                         /* 0x00571E blt.b $5732 */
            break;
        }
        wr8(m, a0++, (uint8_t)d2w);                     /* 0x005720 move.b d2, (a0)+ */
        if (((d7 >> (d1w & 31u)) & 1u) != 0u) {         /* 0x005722..0x005724 btst.l d1, d7 ; bne.b $572c */
            wr8(m, a0++, 0x48u);                        /* 0x00572C move.b #$48, (a0)+ */
        } else {
            wr8(m, a0++, 0x4Cu);                        /* 0x005726 move.b #$4c, (a0)+ */
        }
    }

    r->d[0] = a0;                                       /* 0x005732 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                    /* 0x005734 movem.l (a7)+, d1-d2/d7/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x005738 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x00573A rts */
    return 0;
}
