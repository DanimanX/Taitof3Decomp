/* ROM 0x0B560A: copy length-prefixed sound command bytes from A0 into sound DPRAM ring buffer at 0xC00000. */
#include "gl_auto.h"

/* ROM 0x0B57BA: copy (A0)+ bytes into ring buffer A1 + D1.w (mod 0x400), leaving D0.w = 0xFFFF. */
static void s0B57BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;

    r->d[0] = 0u;                               /* 0x0B57BA moveq #$0, d0 */
    d0w = rd8(m, a0);                           /* 0x0B57BC move.b (a0)+, d0 */
    a0 += 1u;
    /* 0x0B57BE  bra.b $b57ca ; dbra d0, $b57c0 */
    while (d0w != 0u) {
        d0w = (uint16_t)(d0w - 1u);
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a0)); /* 0x0B57C0 move.b (a0)+, (a1, d1.w) */
        a0 += 1u;
        d1w = (uint16_t)(d1w + 1u) & 0x03FFu;   /* 0x0B57C4 addq.w #$1, d1 ; 0x0B57C6 andi.w #$3ff, d1 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0B57CE rts */
}

int Gl_0B560A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w;

    /* 0x0B560A  movem.l d0-d1/a0-a2, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    r->a[1] = a1;                               /* 0x0B560E lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x0B5614..0x0B5618 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x0B561Eu);                 /* 0x0B561A bsr.w $b57ba */
    s0B57BA(m, r);

    d1w = (uint16_t)r->d[1];
    d1w = (uint16_t)(d1w + d1w);                /* 0x0B561E add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a1 + 0x0480u, d1w);                 /* 0x0B5620 move.w d1, $480(a1) */

    /* 0x0B5624  movem.l (a7)+, d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    r->a[7] += 4u;                              /* 0x0B5628 rts */
    return 0;
}
