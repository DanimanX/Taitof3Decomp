/* ROM 0x0692D6: tick 2 timed byte-mask entries at A5-0x1FBE (clear/set bitmasks on target bytes) and set A5-0x1FC0 = 0xFF if at least one slot remains active (0x00 if both expired). */
#include "pb_auto.h"

int Pb_0692D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a4 = a5 - 0x1FBEu;                    /* 0x0692DA lea.l -$1fbe(a5), a4 */
    int16_t d6w = 1;                                /* 0x0692DE move.w #$1, d6 */
    uint16_t d7w = 1u;                              /* 0x0692E2 move.w d6, d7 */

    r->a[7] = save_sp;                              /* 0x0692D6 movem.l d0/d6-d7/a0/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[6]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[4]);

    for (;;) {                                      /* 0x0692E4..0x06933A */
        uint32_t d0 = rd32(m, a4);                  /* 0x0692E4 move.l (a4), d0 */
        if (d0 != 0u) {                             /* 0x0692E6 beq.w $69336 */
            int16_t dly8 = (int16_t)rd16(m, a4 + 8u); /* 0x0692EA tst.w $8(a4) */
            int skip_apply = 0;

            if (dly8 >= 0) {                        /* 0x0692EE bmi.w $692fa */
                dly8 = (int16_t)((uint16_t)dly8 - 1u); /* 0x0692F2 subq.w #$1, $8(a4) */
                wr16(m, a4 + 8u, (uint16_t)dly8);
                if (dly8 >= 0) {                    /* 0x0692F6 bpl.w $69336 */
                    skip_apply = 1;
                }
            }

            if (skip_apply == 0) {
                int16_t dlyc = (int16_t)((uint16_t)rd16(m, a4 + 0x0Cu) - 1u); /* 0x0692FA subq.w #$1, $c(a4) */
                wr16(m, a4 + 0x0Cu, (uint16_t)dlyc);
                if (dlyc < 0) {                     /* 0x0692FE bpl.w $69322 */
                    int16_t cnt4;
                    wr16(m, a4 + 0x0Cu, rd16(m, a4 + 0x0Eu)); /* 0x069302 move.w $e(a4), $c(a4) */
                    wr16(m, a4 + 8u, rd16(m, a4 + 0x0Au));    /* 0x069308 move.w $a(a4), $8(a4) */
                    cnt4 = (int16_t)rd16(m, a4 + 4u);         /* 0x06930E tst.w $4(a4) */
                    if (cnt4 >= 0) {                          /* 0x069312 bmi.w $69322 */
                        cnt4 = (int16_t)((uint16_t)cnt4 - 1u); /* 0x069316 subq.w #$1, $4(a4) */
                        wr16(m, a4 + 4u, (uint16_t)cnt4);
                        if (cnt4 < 0) {                       /* 0x06931A bpl.w $69322 */
                            wr32(m, a4, 0u);                  /* 0x06931E clr.l (a4) */
                            d6w = (int16_t)((uint16_t)d6w - 1u); /* 0x069320 subq.w #$1, d6 */
                        }
                    }
                }

                {
                    uint32_t a0 = d0;               /* 0x069322 movea.l d0, a0 */
                    uint16_t val6 = rd16(m, a4 + 6u); /* 0x069324 move.w $6(a4), d0 */
                    if ((val6 & 0x8000u) != 0u) {   /* 0x069328 bpl.w $69334 */
                        wr8(m, a0, rd8(m, a0) & (uint8_t)(~(uint8_t)val6)); /* 0x06932C..0x06932E */
                    } else {
                        wr8(m, a0, rd8(m, a0) | (uint8_t)val6); /* 0x069334 or.b d0, (a0) */
                    }
                }
            }
        }
        a4 += 0x10u;                                /* 0x069336 lea.l $10(a4), a4 */
        if (d7w == 0u) {                            /* 0x06933A dbra d7, $692e4 */
            break;
        }
        d7w--;
    }

    wr8(m, a5 - 0x1FC0u, (d6w >= 0) ? 0xFFu : 0x00u); /* 0x06933E..0x069340 tst.w d6 ; spl.b -$1fc0(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x069344 movem.l (a7)+, d0/d6-d7/a0/a4 */
    r->d[6] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x069348 rts */
    return 0;
}
