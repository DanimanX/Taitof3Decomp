/* ROM 0x005188: compute a tile/buffer address base + ((x << 2) + (y << 7)) and store it at SP+8 (overwriting x, y args). */
#include "pb_auto.h"

int Pb_005188(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint16_t x, y, off;

    /* 0x005188 movem.l d0-d1, -(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    x = rd16(m, r->a[7] + 0x10u);                 /* 0x00518C move.w $10(a7), d0 */
    y = rd16(m, r->a[7] + 0x12u);                 /* 0x005190 move.w $12(a7), d1 */
    d0 = (uint16_t)(x << 2);                      /* 0x005194 asl.w #$2, d0 */
    d1 = (uint16_t)(y << 7);                      /* 0x005196 asl.w #$7, d1 */
    off = (uint16_t)(d0 + d1);                    /* 0x005198 add.w d1, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)off;         /* 0x00519A ext.l d0 */
    d0 += rd32(m, r->a[7] + 0x0Cu);               /* 0x00519C add.l $c(a7), d0 */
    wr32(m, r->a[7] + 0x10u, d0);                 /* 0x0051A0 move.l d0, $10(a7) */

    /* 0x0051A4 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                            /* 0x0051A8 rts */
    return 0;
}
