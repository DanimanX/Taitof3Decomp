/* ROM 0x00C2D2: initialize up to D6 (capped at 6) 0x20-byte slots at A5-0x6F78
 * with alternating tile 0x4F2/0x4F3 based on (A5-0x8000) bit 31 and flags at
 * +0x1F and -0xA1. */
#include "bb_auto.h"

int Bb_00C2D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d3 = r->d[3], sv_d5 = r->d[5], sv_a0 = r->a[0];
    uint32_t a0 = a5 - 0x6F78u;
    uint32_t d5 = 0u;
    uint16_t d6 = (uint16_t)r->d[6];

    wr32(m, sp - 12u, sv_d3);                  /* 0x00C2D2 movem.l d3/d5/a0,-(a7) */
    wr32(m, sp - 8u, sv_d5);
    wr32(m, sp - 4u, sv_a0);

    do {
        if (((uint16_t)(d5 - d6) & 0x8000u) != 0u) { /* 0x00C2DC cmp.w d6,d5 ; bpl */
            uint16_t d3;

            wr16(m, a0 + 0x12u, 0xF7FFu);      /* 0x00C2E0-0x00C2E6 */
            wr8(m, a0 + 0x0Eu, 0u);            /* 0x00C2EC */
            wr8(m, a0 + 0x1Fu, 1u);            /* 0x00C2F2 */
            wr8(m, a0 - 0xA1u, 1u);            /* 0x00C2F8 */
            d3 = (uint16_t)(rd8(m, a5 - 0x7FFDu) & 1u); /* 0x00C2FE bfextu -$8000(a5){31:1},d3 */
            d3 = (uint16_t)(((d3 + (uint16_t)d5) & 1u) + 0x04F2u); /* 0x00C304-0x00C30A */
            wr16(m, a0 + 0x04u, d3);           /* 0x00C30E */
        }
        a0 += 0x20u;                           /* 0x00C312 */
        d5 += 1u;                              /* 0x00C316 */
    } while (((uint16_t)(d5 - 6u) & 0x8000u) != 0u); /* 0x00C318-0x00C31C cmpi.w #6,d5 ; bmi */

    r->d[3] = sv_d3;                           /* 0x00C31E movem.l (a7)+,d3/d5/a0 */
    r->d[5] = sv_d5;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                         /* 0x00C322 rts */
    return 0;
}
