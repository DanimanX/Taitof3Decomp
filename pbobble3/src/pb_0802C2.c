/* ROM 0x0802C2: copy rectangular blocks of 16-word strips from stack arg A0 to 0x630000+((row<<9)+col)*2. */
#include "pb_auto.h"

int Pb_0802C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save_sp = a6 - 24u;
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w, d2w;

    wr32(m, a6, r->a[6]);                           /* 0x0802C2 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x0802C6 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    a0 = rd32(m, a6 + 8u);                          /* 0x0802CA movea.l $8(a6), a0 */
    d0w = rd16(m, a6 + 0xCu);                       /* 0x0802CE move.w $c(a6), d0 */
    d0w = (uint16_t)(d0w << 8);                     /* 0x0802D2 lsl.w #$8, d0 */
    d0w = (uint16_t)(d0w + d0w);                    /* 0x0802D4 add.w d0, d0 */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 0xEu));     /* 0x0802D6 add.w $e(a6), d0 */
    a1 = 0x00630000u + (uint32_t)((int32_t)(int16_t)d0w * 2); /* 0x0802DA lea.l $630000(d0.w*2), a1 */

    d0w = (uint16_t)(rd16(m, a6 + 0x10u) - 1u);     /* 0x0802E2..0x0802E6 move.w $10(a6), d0 ; subq.w #1, d0 */
    do {
        a2 = a1;                                    /* 0x0802E8 movea.l a1, a2 */
        d1w = (uint16_t)(rd16(m, a6 + 0x12u) - 1u); /* 0x0802EA..0x0802EE move.w $12(a6), d1 ; subq.w #1, d1 */
        do {
            d2w = 0x000Fu;                          /* 0x0802F0 moveq #$f, d2 */
            do {
                wr16(m, a2, rd16(m, a0));           /* 0x0802F2 move.w (a0)+, (a2)+ */
                a0 += 2u;
                a2 += 2u;
            } while (d2w-- != 0u);                  /* 0x0802F4 dbra d2, $802f2 */
        } while (d1w-- != 0u);                      /* 0x0802F8 dbra d1, $802f0 */
        a1 += 0x0400u;                              /* 0x0802FC lea.l $400(a1), a1 */
    } while (d0w-- != 0u);                          /* 0x080300 dbra d0, $802e8 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x080304 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6);                          /* 0x080308 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08030A rts */
    return 0;
}
