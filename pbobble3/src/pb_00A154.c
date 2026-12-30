/* ROM 0x00A154: menu/value auto-repeat step with timer at 0x407B52 and signed [min, max] clamping; returns updated word in D0.w. */
#include "pb_auto.h"

int Pb_00A154(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t d4w;
    uint16_t d1w;
    uint16_t min_v;
    uint16_t max_v;
    uint16_t step_v;
    uint32_t a0 = 0x00407B52u;                      /* 0x00A160 movea.l #$407b52, a0 */

    r->a[7] = save_sp;                              /* 0x00A154 movem.l d3-d5, -(a7) */
    wr32(m, save_sp + 0u, r->d[3]);
    wr32(m, save_sp + 4u, r->d[4]);
    wr32(m, save_sp + 8u, r->d[5]);

    d4w = rd16(m, save_sp + 0x10u);                 /* 0x00A158 move.w $10(a7), d4 */
    d1w = rd16(m, save_sp + 0x12u);                 /* 0x00A15C move.w $12(a7), d1 */
    min_v = rd16(m, save_sp + 0x14u);
    max_v = rd16(m, save_sp + 0x16u);
    step_v = rd16(m, save_sp + 0x18u);

    if ((d4w & 0x0004u) != 0u || (d4w & 0x0008u) != 0u) { /* 0x00A166..0x00A174 */
        uint16_t timer = rd16(m, a0);               /* 0x00A176 tst.w (a0) */

        if (timer == 0u || (int16_t)timer > 0x0014) { /* 0x00A178..0x00A17E cmpi.w #$14, (a0) ; ble.b $a1b2 */
            int32_t d5 = 1;                         /* 0x00A180 moveq #$1, d5 */
            int32_t d3 = 0;                         /* 0x00A182 moveq #$0, d3 */

            while (d3 < d5) {                       /* 0x00A184..0x00A1B0 bra.b $a1ae / cmp.l d5, d3 ; blt.b $a186 */
                if ((d4w & 0x0008u) != 0u) {        /* 0x00A186..0x00A18C andi.w #$8, d0 ; beq.b $a194 */
                    d1w = (uint16_t)(d1w + step_v); /* 0x00A18E add.w $18(a7), d1 */
                } else {
                    d1w = (uint16_t)(d1w - step_v); /* 0x00A194 sub.w $18(a7), d1 */
                }
                if ((int16_t)d1w > (int16_t)max_v) { /* 0x00A198..0x00A19C cmp.w $16(a7), d1 ; ble.b $a1a2 */
                    d1w = max_v;                    /* 0x00A19E move.w $16(a7), d1 */
                }
                if ((int16_t)d1w < (int16_t)min_v) { /* 0x00A1A2..0x00A1A6 cmp.w $14(a7), d1 ; bge.b $a1ac */
                    d1w = min_v;                    /* 0x00A1A8 move.w $14(a7), d1 */
                }
                d3 += 1;                            /* 0x00A1AC addq.l #$1, d3 */
            }
        }
        if ((int16_t)rd16(m, a0) < 0x0078) {        /* 0x00A1B2..0x00A1B6 cmpi.w #$78, (a0) ; bge.b $a1be */
            wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u)); /* 0x00A1B8 addq.w #$1, (a0) */
        }
    } else {
        wr16(m, a0, 0u);                            /* 0x00A1BC clr.w (a0) */
    }

    r->d[0] = set_word(r->d[0], d1w);               /* 0x00A1BE move.w d1, d0 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->d[3] = rd32(m, save_sp + 0u);                /* 0x00A1C0 movem.l (a7)+, d3-d5 */
    r->d[4] = rd32(m, save_sp + 4u);
    r->d[5] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x00A1C4 rts */
    return 0;
}
