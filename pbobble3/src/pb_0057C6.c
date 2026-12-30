/* ROM 0x0057C6: format 32-bit unsigned integer (SP+4) into NUL-terminated decimal string at (SP+8) of width (SP+14) padded with byte (SP+12). */
#include "pb_auto.h"

int Pb_0057C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x0057C6 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint32_t d0, a0;
    uint16_t d1w;
    uint8_t pad;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x0057CA movem.l d0-d3/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    d0 = rd32(m, a6_frame + 8u);                        /* 0x0057CE move.l $8(a6),d0 */
    a0 = rd32(m, a6_frame + 0x0Cu);                     /* 0x0057D2 movea.l $c(a6),a0 */
    d1w = rd16(m, a6_frame + 0x12u);                    /* 0x0057D6 move.w $12(a6),d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0057DA adda.w d1,a0 */
    wr8(m, a0, 0u);                                     /* 0x0057DC clr.b (a0) */

    d1w = (uint16_t)(d1w - 1u);                         /* 0x0057DE..0x0057E0 subq.w #1,d1; bmi $57f6 */
    if ((int16_t)d1w >= 0) {
        for (;;) {
            uint32_t rem = d0 % 10u;                    /* 0x0057E6 divu.l d2,d3:d0 */
            d0 = d0 / 10u;
            a0 -= 1u;                                   /* 0x0057EA..0x0057EE addi.b #$30,d3; move.b d3,-(a0) */
            wr8(m, a0, (uint8_t)(rem + 0x30u));
            if (d0 == 0u) {                             /* 0x0057F0..0x0057F2 tst.l d0; dbeq d1,$57e6 */
                break;
            }
            d1w = (uint16_t)(d1w - 1u);
            if (d1w == 0xFFFFu) {
                break;
            }
        }
    }

    if ((int16_t)d1w >= 0) {                            /* 0x0057F6..0x0057F8 tst.w d1; bmi $5804 */
        pad = (uint8_t)rd16(m, a6_frame + 0x10u);       /* 0x0057FA move.w $10(a6),d0 */
        for (;;) {                                      /* 0x0057FE..0x005800 move.b d0,-(a0); dbra d1,$57fe */
            a0 -= 1u;
            wr8(m, a0, pad);
            if (d1w-- == 0u) {
                break;
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x005804 movem.l (a7)+,d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x005808 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x00580A rts */
    return 0;
}
