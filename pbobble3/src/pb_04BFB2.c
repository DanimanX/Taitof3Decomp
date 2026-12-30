/* ROM 0x04BFB2: set low 4 bits across line-RAM planes 0x62B000..0x62B600 + (A5-0x626) for range [arg0..arg1]. */
#include "pb_auto.h"

int Pb_04BFB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 40u;
    int32_t base_off = (int32_t)(int16_t)rd16(m, a5 - 0x0626u);
    uint32_t a0 = 0x0062B000u + (uint32_t)base_off; /* 0x04BFBA..0x04BFC0 */
    uint32_t a1 = 0x0062B200u + (uint32_t)base_off; /* 0x04BFC4..0x04BFCA */
    uint32_t a2 = 0x0062B400u + (uint32_t)base_off; /* 0x04BFCE..0x04BFD4 */
    uint32_t a3 = 0x0062B600u + (uint32_t)base_off; /* 0x04BFD8..0x04BFDE */
    uint16_t d0_w, d1_w, d2_w, d3_w, d6_w, d7_w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04BFB2 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x04BFB6 movem.l d0-d3/d6-d7/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[6]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);
    wr32(m, save_sp + 32u, r->a[2]);
    wr32(m, save_sp + 36u, r->a[3]);

    d0_w = rd16(m, a6_frame + 0x0Cu);               /* 0x04BFE2 move.w $c(a6), d0 */
    d1_w = rd16(m, a6_frame + 0x0Eu);               /* 0x04BFE6 move.w $e(a6), d1 */
    d2_w = rd16(m, a6_frame + 0x10u);               /* 0x04BFEA move.w $10(a6), d2 */
    d3_w = rd16(m, a6_frame + 0x12u);               /* 0x04BFEE move.w $12(a6), d3 */
    d6_w = rd16(m, a6_frame + 0x08u);               /* 0x04BFF2 move.w $8(a6), d6 */
    d7_w = rd16(m, a6_frame + 0x0Au);               /* 0x04BFF6 move.w $a(a6), d7 */

    a0 += (uint32_t)((int32_t)(int16_t)d6_w * 2);   /* 0x04BFFA lea.l (a0, d6.w * 2), a0 */
    d7_w = (uint16_t)(d7_w - d6_w);                 /* 0x04BFFE sub.w d6, d7 */

    do {                                            /* 0x04C000..0x04C020 */
        d6_w = (uint16_t)((rd16(m, a0) & 0xFFF0u) | (d0_w & 0x000Fu)); /* 0x04C000..0x04C002 */
        wr16(m, a0, d6_w);                          /* 0x04C006 move.w d6, (a0)+ */
        a0 += 2u;
        d6_w = (uint16_t)((rd16(m, a1) & 0xFFF0u) | (d1_w & 0x000Fu)); /* 0x04C008..0x04C00A */
        wr16(m, a1, d6_w);                          /* 0x04C00E move.w d6, (a1)+ */
        a1 += 2u;
        d6_w = (uint16_t)((rd16(m, a2) & 0xFFF0u) | (d2_w & 0x000Fu)); /* 0x04C010..0x04C012 */
        wr16(m, a2, d6_w);                          /* 0x04C016 move.w d6, (a2)+ */
        a2 += 2u;
        d6_w = (uint16_t)((rd16(m, a3) & 0xFFF0u) | (d3_w & 0x000Fu)); /* 0x04C018..0x04C01A */
        wr16(m, a3, d6_w);                          /* 0x04C01E move.w d6, (a3)+ */
        a3 += 2u;
    } while (d7_w-- != 0u);                         /* 0x04C020 dbra d7, $4c000 */

    r->d[2] = set_word(r->d[2], d2_w);
    r->d[3] = set_word(r->d[3], d3_w);
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;

    /* 0x04C024 movem.l (a7)+, d0-d1/d6-d7/a0 (partial restore mismatching save list) */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04C028 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C02A rts */
    return 0;
}
