/* ROM 0x08C42C: pack 4 nibble-word args (15 - arg2..arg5) into a 16-bit attribute word and fill 0x626200 + A5[-0x626] + [arg0..arg1]*2. */
#include "pb_auto.h"

int Pb_08C42C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 32u;
    uint16_t d0w, d1w, d2w, d3w, d4w, d6w, d7w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                         /* 0x08C42C link.w a6, #$0 */
    r->a[7] = save_sp;                                  /* 0x08C430 movem.l d0-d4/d6-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[6]);
    wr32(m, save_sp + 24u, r->d[7]);
    wr32(m, save_sp + 28u, r->a[0]);

    d4w = 0x000Fu;                                      /* 0x08C434 moveq #$f, d4 */
    d0w = (uint16_t)(d4w - rd16(m, a6_frame + 0x0Cu));  /* 0x08C436..0x08C43E */
    d1w = (uint16_t)(d4w - rd16(m, a6_frame + 0x0Eu));  /* 0x08C438..0x08C442 */
    d2w = (uint16_t)(d4w - rd16(m, a6_frame + 0x10u));  /* 0x08C43A..0x08C446 */
    d3w = (uint16_t)(d4w - rd16(m, a6_frame + 0x12u));  /* 0x08C43C..0x08C44A */

    d6w = rd16(m, a6_frame + 0x08u);                    /* 0x08C44E move.w $8(a6), d6 */
    d7w = rd16(m, a6_frame + 0x0Au);                    /* 0x08C452 move.w $a(a6), d7 */

    d1w = (uint16_t)((d1w & 0xFF0Fu) | ((d3w & 0x000Fu) << 4));  /* 0x08C456 bfins d3, d1{24:4} */
    d1w = (uint16_t)((d1w & 0xF0FFu) | ((d0w & 0x000Fu) << 8));  /* 0x08C45A bfins d0, d1{20:4} */
    d1w = (uint16_t)((d1w & 0x0FFFu) | ((d2w & 0x000Fu) << 12)); /* 0x08C45E bfins d2, d1{16:4} */

    a0 = 0x00626200u;                                   /* 0x08C462 movea.l #$626200, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08C468 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)(int16_t)d6w * 2u;         /* 0x08C46C lea.l (a0, d6.w*2), a0 */
    d7w = (uint16_t)(d7w - d6w);                        /* 0x08C470 sub.w d6, d7 */
    do {                                                /* 0x08C472..0x08C474 */
        wr16(m, a0, d1w);                               /* 0x08C472 move.w d1, (a0)+ */
        a0 += 2u;
    } while (d7w-- != 0u);                              /* 0x08C474 dbra d7, $8c472 */

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x08C478 movem.l (a7)+, d0-d4/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[6] = rd32(m, save_sp + 20u);
    r->d[7] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x08C47C unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x08C47E rts */
    return 0;
}
