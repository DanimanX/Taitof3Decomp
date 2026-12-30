/* ROM 0x04C02C: pack 4 nibble-word args into a 16-bit attribute word and fill 0x627600 + *(A5-0x626) + [arg0..arg1]*2. */
#include "pb_auto.h"

int Pb_04C02C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 20u;
    uint32_t a0;
    uint16_t d0w, d1w, d6w, d7w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04C02C link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x04C030 movem.l d0-d1/d6-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    a0 = 0x00627600u;                               /* 0x04C034 movea.l #$627600, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04C03A adda.w -$626(a5), a0 */

    d0w = rd16(m, a6_frame + 12u);                  /* 0x04C03E move.w $c(a6), d0 */
    d1w = rd16(m, a6_frame + 14u);                  /* 0x04C042 move.w $e(a6), d1 */
    d0w = (uint16_t)((d0w & 0xFF0Fu) | ((d1w & 0x000Fu) << 4)); /* 0x04C046 bfins d1, d0{24:4} */
    d1w = rd16(m, a6_frame + 16u);                  /* 0x04C04A move.w $10(a6), d1 */
    d0w = (uint16_t)((d0w & 0xF0FFu) | ((d1w & 0x000Fu) << 8)); /* 0x04C04E bfins d1, d0{20:4} */
    d1w = rd16(m, a6_frame + 18u);                  /* 0x04C052 move.w $12(a6), d1 */
    d0w = (uint16_t)((d0w & 0x0FFFu) | ((d1w & 0x000Fu) << 12)); /* 0x04C056 bfins d1, d0{16:4} */

    d6w = rd16(m, a6_frame + 8u);                   /* 0x04C05A move.w $8(a6), d6 */
    d7w = rd16(m, a6_frame + 10u);                  /* 0x04C05E move.w $a(a6), d7 */
    a0 += (uint32_t)(int32_t)(int16_t)d6w * 2u;     /* 0x04C062 lea.l (a0, d6.w*2), a0 */
    d7w = (uint16_t)(d7w - d6w);                    /* 0x04C066 sub.w d6, d7 */
    do {                                            /* 0x04C068..0x04C06A */
        wr16(m, a0, d0w);                           /* 0x04C068 move.w d0, (a0)+ */
        a0 += 2u;
    } while (d7w-- != 0u);                          /* 0x04C06A dbra d7, $4c068 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C06E movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04C072 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C074 rts */
    return 0;
}
