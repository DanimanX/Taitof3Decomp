/* ROM 0x04B7CC: read a 16-bit path speed word from A0, aim toward (A4+0x150, A4+0x154), and compute X/Z velocity. */
#include "gl_auto.h"

int Gl_04B7CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t w;

    w = rd16(m, a0);                                                    /* 0x04B7CC move.w (a0)+, d0 */
    a0 += 2u;
    r->a[0] = a0;
    w = (uint16_t)(w + rd16(m, a4 + 0x148u));                           /* 0x04B7CE add.w $148(a4), d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x146u, w);                                            /* 0x04B7D2 move.w d0, $146(a4) */
    wr32(m, a4 + 0x14Cu, a0);                                           /* 0x04B7D6 move.l a0, $14c(a4) */

    r->d[2] = rd32(m, a4 + 0x08u);                                      /* 0x04B7DA move.l $8(a4), d2 */
    r->d[3] = rd32(m, a4 + 0x14u);                                      /* 0x04B7DE move.l $14(a4), d3 */
    r->d[0] = rd32(m, a4 + 0x150u);                                     /* 0x04B7E2 movem.l $150(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x154u);
    r->d[0] -= r->d[2];                                                 /* 0x04B7E8 sub.l d2, d0 */
    r->d[1] -= r->d[3];                                                 /* 0x04B7EA sub.l d3, d1 */

    push_long(m, r, 0x0004B7F0u);                                       /* 0x04B7EC jsr $4be18(pc) */
    if (Gl_04BE18(m, r) < 0)
        return -1;
    /* 0x04B7F0 nop */

    w = (uint16_t)((uint16_t)r->d[0] + 0x0020u);                        /* 0x04B7F2 addi.w #$20, d0 */
    w = (uint16_t)(w >> 6);                                             /* 0x04B7F6 lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], w);
    wr8(m, a4 + 0x158u, (uint8_t)w);                                    /* 0x04B7F8 move.b d0, $158(a4) */
    wr32(m, a4 + 0x15Cu, r->d[1]);                                      /* 0x04B7FC move.l d1, $15c(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u);            /* 0x04B800 move.b $158(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x146u));                  /* 0x04B804 move.w $146(a4), d1 */
    push_long(m, r, 0x0004B80Cu);                                       /* 0x04B808 jsr $4b638(pc) */
    if (Gl_04B638(m, r) < 0)
        return -1;

    wr32(m, a4 + 0x18u, r->d[0]);                                       /* 0x04B80C movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[1]);
    wr32(m, a4 + 0x160u, 0u);                                           /* 0x04B812 clr.l $160(a4) */
    r->a[7] += 4u;                                                      /* 0x04B816 rts */
    return 0;
}
