/* ROM 0x08C382: write inverted 2-bit layer priority control byte into low byte of 0x626000 words arg0..arg1. */
#include "pb_auto.h"

int Pb_08C382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 20u;
    uint32_t a0;
    uint8_t d0b;
    uint16_t d6w, d7w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08C382 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08C386 movem.l d0-d1/d6-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    a0 = 0x00626000u;                               /* 0x08C38A movea.l #$626000, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08C390 adda.w -$626(a5), a0 */

    d0b = (uint8_t)(rd16(m, a6_frame + 0x0Cu) & 0xFFu); /* 0x08C394 move.w $c(a6), d0 */
    d0b = (uint8_t)((d0b & ~0x0Cu) | ((rd16(m, a6_frame + 0x0Eu) & 3u) << 2)); /* 0x08C398..0x08C39C bfins d1, d0{28:2} */
    d0b = (uint8_t)((d0b & ~0x30u) | ((rd16(m, a6_frame + 0x10u) & 3u) << 4)); /* 0x08C3A0..0x08C3A4 bfins d1, d0{26:2} */
    d0b = (uint8_t)((d0b & ~0xC0u) | ((rd16(m, a6_frame + 0x12u) & 3u) << 6)); /* 0x08C3A8..0x08C3AC bfins d1, d0{24:2} */
    d0b = (uint8_t)(~d0b);                          /* 0x08C3B0 not.b d0 */

    d6w = rd16(m, a6_frame + 8u);                   /* 0x08C3B2 move.w $8(a6), d6 */
    d7w = rd16(m, a6_frame + 0x0Au);                /* 0x08C3B6 move.w $a(a6), d7 */
    a0 += (uint32_t)(int32_t)(int16_t)d6w * 2u;     /* 0x08C3BA lea (a0, d6.w*2), a0 */
    d7w = (uint16_t)(d7w - d6w);                    /* 0x08C3BE sub.w d6, d7 */

    for (;;) {                                      /* 0x08C3C0..0x08C3C6 */
        uint16_t v = (uint16_t)((rd16(m, a0) & 0xFF00u) | d0b);
        wr16(m, a0, v);
        a0 += 2u;
        if (d7w == 0u) {
            break;
        }
        d7w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C3CA movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C3CE unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C3D0 rts */
    return 0;
}
