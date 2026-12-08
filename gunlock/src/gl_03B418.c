/* ROM 0x03B418: read a signed byte from the stream at $60(A4); if negative clear ($A4), else call 0x02D544 and add frame deltas. */
#include "gl_auto.h"

int Gl_03B418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint8_t b;

    /* 0x03B418 movea.l $60(a4),a0 */
    a0 = rd32(m, a4 + 0x60u);

    /* 0x03B41C move.b (a0)+,d5 */
    b = rd8(m, a0);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)b;
    a0 = a0 + 1u;

    /* 0x03B41E ext.l d5 (sign-extend the loaded byte) */
    r->d[5] = (uint32_t)(int32_t)(int8_t)(uint8_t)r->d[5];

    /* 0x03B420 bmi.b $3b44c */
    if ((int32_t)r->d[5] < 0) {
        wr16(m, a4 + 0x00u, 0u);                   /* 0x03B44C clr.w (a4) */
        r->a[7] = sp + 4u;                         /* 0x03B44E rts */
        return 0;
    }

    wr32(m, a4 + 0x60u, a0);                       /* 0x03B422 move.l a0,$60(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03B426 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x03B42A move.l $c(a4),d1 */
    r->d[3] = 0x0000000Au;                         /* 0x03B42E moveq #$a,d3 */
    a0 = rd32(m, a4 + 0x64u);                      /* 0x03B430 movea.l $64(a4),a0 */
    r->a[0] = a0;

    push_long(m, r, 0x03B43Au);                    /* 0x03B434 jsr $2d544.l */
    Gl_02D544(m, r);

    r->d[0] = rd32(m, r->a[4] + 0x18u);            /* 0x03B43A move.l $18(a4),d0 */
    wr32(m, r->a[4] + 0x08u, rd32(m, r->a[4] + 0x08u) + r->d[0]); /* 0x03B43E add.l d0,$8(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x1Cu);            /* 0x03B442 move.l $1c(a4),d0 */
    wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + r->d[0]); /* 0x03B446 add.l d0,$c(a4) */

    r->a[7] = sp + 4u;                             /* 0x03B44A rts */
    return 0;
}
