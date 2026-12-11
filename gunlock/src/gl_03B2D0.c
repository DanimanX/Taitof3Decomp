/* ROM 0x03B2D0: set animation stream 0x03BA3C and sprite table 0x0C4E94, then enter 0x03B410/0x03B418. */
#include "gl_auto.h"

/* ROM 0x03B410: set handler 0x03B418, advance animation stream byte at $60(A4), draw sprite via 0x02D544, and add frame velocity. */
static int sGl_03B410(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0;
    int8_t b;

    wr32(m, a4 + 0x04u, 0x0003B418u); /* 0x03B410 move.l #$3b418,$4(a4) */
    a0 = rd32(m, a4 + 0x60u);         /* 0x03B418 movea.l $60(a4),a0 */
    b = (int8_t)rd8(m, a0++);         /* 0x03B41C move.b (a0)+,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)b); /* 0x03B41E ext.w d5 */
    if (b < 0) {                      /* 0x03B420 bmi.b $3b44c */
        /* 0x03B44C (no capture reaches it yet, not counted) */
        return -1;
    }

    wr32(m, a4 + 0x60u, a0);          /* 0x03B422 move.l a0,$60(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);    /* 0x03B426 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);    /* 0x03B42A move.l $c(a4),d1 */
    r->d[3] = 0x0000000Au;            /* 0x03B42E moveq #$a,d3 */
    r->a[0] = rd32(m, a4 + 0x64u);    /* 0x03B430 movea.l $64(a4),a0 */

    push_long(m, r, 0x0003B43Au);     /* 0x03B434 jsr $2d544.l */
    if (Gl_02D544(m, r) < 0)
        return -1;

    a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x18u);    /* 0x03B43A move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x03B43E add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);    /* 0x03B442 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x03B446 add.l d0,$c(a4) */
    r->a[7] = sp + 4u;                /* 0x03B44A rts */
    return 0;
}

int Gl_03B2D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x60u, 0x0003BA3Cu); /* 0x03B2D0 move.l #$3ba3c,$60(a4) */
    wr32(m, a4 + 0x64u, 0x000C4E94u); /* 0x03B2D8 move.l #$c4e94,$64(a4) */
    return sGl_03B410(m, r);          /* 0x03B2E0 bra.w $3b410 */
}
