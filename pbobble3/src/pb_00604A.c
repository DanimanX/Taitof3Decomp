/* ROM 0x00604A: clear a D2.w-by-D3.w word rectangle in fix text RAM (0x61C000) starting at (x, y) from *(A0). */
#include "pb_auto.h"

int Pb_00604A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t d2w = rd16(m, sp + 4u);                /* 0x00604E move.w $1c(a7), d2 */
    uint16_t d3w = rd16(m, sp + 6u);                /* 0x006052 move.w $1e(a7), d3 */
    uint32_t a0 = rd32(m, sp + 8u);                 /* 0x006056 movea.l $20(a7), a0 */
    uint16_t x = rd16(m, a0);                       /* 0x00605A move.w (a0)+, d0 */
    uint16_t y = rd16(m, a0 + 2u);                  /* 0x00605C move.w (a0)+, d1 */
    uint32_t row_base;

    r->a[7] = save_sp;                              /* 0x00604A movem.l d0-d3/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    x = (uint16_t)(x + x);                          /* 0x006064 add.w d0, d0 */
    y = (uint16_t)(y << 7);                         /* 0x006066 lsl.w #$7, d1 */
    row_base = 0x0061C000u + (uint32_t)(int32_t)(int16_t)x + (uint32_t)(int32_t)(int16_t)y; /* 0x00605E..0x00606A */

    d2w = (uint16_t)(d2w - 1u);                     /* 0x00606C subq.w #$1, d2 */
    d3w = (uint16_t)(d3w - 1u);                     /* 0x00606E subq.w #$1, d3 */

    for (;;) {
        uint32_t p = row_base;                      /* 0x006070 movea.l a0, a1 */
        uint16_t col = d2w;                         /* 0x006072 move.w d2, d0 */
        for (;;) {
            wr16(m, p, 0u);                         /* 0x006074 clr.w (a0)+ */
            p += 2u;
            col = (uint16_t)(col - 1u);             /* 0x006076 dbra d0, $6074 */
            if (col == 0xFFFFu) {
                break;
            }
        }
        row_base += 0x80u;                          /* 0x00607A lea.l $80(a1), a0 */
        d3w = (uint16_t)(d3w - 1u);                 /* 0x00607E dbra d3, $6070 */
        if (d3w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x006082 movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x006086 rts */
    return 0;
}
