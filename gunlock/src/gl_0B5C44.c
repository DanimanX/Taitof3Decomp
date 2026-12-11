/* ROM 0x0B5C44: queue a 0x068C DPRAM packet (rec[1], arg1, 4, arg2) when
 * A5+0x70A2[rec[1]&0x7F] is active. */
#include "gl_auto.h"

/* 0x0B55EA: copy one length-prefixed packet from A5+0x7122 into (A1,D1)&0x3FF. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 + 0x7122u;
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;

    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2++);
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)r->d[0]);
    d0w = (uint16_t)((r->d[0] & 0xFFu) - 1u);
    for (;;) {
        d1w = (uint16_t)(d1w + 1u) & 0x03FFu;
        if (d0w == 0u) {
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2++));
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
    r->a[7] += 4u;
}

int Gl_0B5C44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t saved_sp;
    uint16_t d0w;
    uint32_t a0, a1, a2;

    push_movem(m, r, 0x0703u);                         /* 0x0B5C44 movem.l d0-d1/a0-a2, -(a7) */
    saved_sp = r->a[7];

    d0w = rd16(m, saved_sp + 0x18u);                   /* 0x0B5C48 move.w $18(a7), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a5 + 0x709Cu);                        /* 0x0B5C4C movea.l $709c(a5), a0 */
    a0 = rd32(m, a0 + (int32_t)(int16_t)d0w * 4);      /* 0x0B5C50 movea.l (a0, d0.w*4), a0 */
    a0 += 1u;                                          /* 0x0B5C54 adda.w #$1, a0 */
    r->a[0] = a0;

    d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);              /* 0x0B5C58..0x0B5C5C */
    r->d[0] = d0w;
    a1 = a5 + 0x70A2u;                                 /* 0x0B5C60 lea.l $70a2(a5), a1 */
    r->a[1] = a1;

    if (rd8(m, a1 + (int16_t)d0w) != 0u) {            /* 0x0B5C64..0x0B5C68 */
        a1 = 0x00C00000u;                              /* 0x0B5C6A lea.l $c00000.l, a1 */
        r->a[1] = a1;
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a1 + 0x0480u) >> 1)); /* 0x0B5C70..0x0B5C74 */

        a2 = a5 + 0x7122u;                             /* 0x0B5C76 lea.l $7122(a5), a2 */
        wr16(m, a2, 0x068Cu);                          /* 0x0B5C7A move.w #$68c, (a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                   /* 0x0B5C7E move.b (a0), (a2)+ */
        wr8(m, a2 + 3u, rd8(m, saved_sp + 0x1Bu));     /* 0x0B5C80 move.b $1b(a7), (a2)+ */
        wr8(m, a2 + 4u, 4u);                           /* 0x0B5C84 move.b #$4, (a2)+ */
        wr8(m, a2 + 5u, rd8(m, saved_sp + 0x1Du));     /* 0x0B5C88 move.b $1d(a7), (a2)+ */
        r->a[2] = a2 + 6u;
        push_long(m, r, 0x000B5C90u);                  /* 0x0B5C8C bsr.w $b55ea */
        s0B55EA(m, r);

        wr16(m, a1 + 0x0480u, (uint16_t)((uint16_t)r->d[1] << 1)); /* 0x0B5C90..0x0B5C92 */
    }

    r->d[0] = rd32(m, saved_sp + 0u);                  /* 0x0B5C96 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, saved_sp + 4u);
    r->a[0] = rd32(m, saved_sp + 8u);
    r->a[1] = rd32(m, saved_sp + 12u);
    r->a[2] = rd32(m, saved_sp + 16u);
    r->a[7] = sp + 4u;                                 /* 0x0B5C9A rts */
    return 0;
}
