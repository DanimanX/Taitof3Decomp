/* ROM 0x04C0BC: pack four 2-bit fields from stack args C..12(A6), bitwise-invert low byte, and write into low bytes of gfx RAM 0x626000+(A5-0x626) columns 8(A6)..A(A6). */
#include "pb_auto.h"

int Pb_04C0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0;
    uint32_t d0;
    uint16_t d1w;
    uint16_t d6w;
    uint16_t d7w;

    push_long(m, r, r->a[6]);                       /* 0x04C0BC link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 20u;
    r->a[7] = save_sp;                              /* 0x04C0C0 movem.l d0-d1/d6-d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    a0 = 0x00626000u;                               /* 0x04C0C4 movea.l #$626000, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04C0CA adda.w -$626(a5), a0 */

    d0 = set_word(r->d[0], rd16(m, a6 + 0xCu));     /* 0x04C0CE move.w $c(a6), d0 */
    d1w = rd16(m, a6 + 0xEu);                       /* 0x04C0D2 move.w $e(a6), d1 */
    d0 = (d0 & ~0x0000000Cu) | (((uint32_t)d1w & 3u) << 2); /* 0x04C0D6 bfins d1, d0{28:2} */
    d1w = rd16(m, a6 + 0x10u);                      /* 0x04C0DA move.w $10(a6), d1 */
    d0 = (d0 & ~0x00000030u) | (((uint32_t)d1w & 3u) << 4); /* 0x04C0DE bfins d1, d0{26:2} */
    d1w = rd16(m, a6 + 0x12u);                      /* 0x04C0E2 move.w $12(a6), d1 */
    d0 = (d0 & ~0x000000C0u) | (((uint32_t)d1w & 3u) << 6); /* 0x04C0E6 bfins d1, d0{24:2} */
    d0 = (d0 & 0xFFFFFF00u) | ((uint8_t)~(uint8_t)d0); /* 0x04C0EA not.b d0 */

    d6w = rd16(m, a6 + 8u);                         /* 0x04C0EC move.w $8(a6), d6 */
    d7w = rd16(m, a6 + 0xAu);                       /* 0x04C0F0 move.w $a(a6), d7 */
    a0 += (uint32_t)((int32_t)(int16_t)d6w * 2);    /* 0x04C0F4 lea.l (a0, d6.w * 2), a0 */
    d7w = (uint16_t)(d7w - d6w);                    /* 0x04C0F8 sub.w d6, d7 */

    for (;;) {
        uint16_t w = rd16(m, a0);                   /* 0x04C0FA move.w (a0), d1 */
        w = (uint16_t)((w & 0xFF00u) | (uint8_t)d0); /* 0x04C0FC move.b d0, d1 */
        wr16(m, a0, w);                             /* 0x04C0FE move.w d1, (a0)+ */
        a0 += 2u;
        d7w = (uint16_t)(d7w - 1u);                 /* 0x04C100 dbra d7, $4c0fa */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C104 movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6);                          /* 0x04C108 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04C10A rts */
    return 0;
}
