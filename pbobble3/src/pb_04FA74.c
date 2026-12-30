/* ROM 0x04FA74: compute screen sprite coords from A5+0x2F9A descriptor and D2/D3, push args, and emit via 0x002AE0. */
#include "pb_auto.h"

/* partial 0x002ACA (entry 0x002AE0): mid-instruction entry into Pb_002ACA; OR 0x48 into D3.b, combine (A1)+/D0 into *(A0), advance A0 by 8, increment A5-0x2362. */
static int sub_002AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] & 0xFFu) | 0x48u); /* 0x002AE0 ori.b #$48, d3 */
    d1w = rd16(m, a1);                                  /* 0x002AE4 move.w (a1)+, d1 */
    a1 += 2u;
    d1w &= 0x0300u;                                     /* 0x002AE6 andi.w #$300, d1 */
    d1w ^= (uint16_t)(d0 & 0xFFFFu);                    /* 0x002AEA eor.w d0, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x002AEC swap d0 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (d0 & 0x00FFu)); /* 0x002AEE move.b d0, d1 */
    wr16(m, a0, d1w);                                   /* 0x002AF0 move.w d1, (a0) */
    a0 += 8u;                                           /* 0x002AF2 addq.w #$8, a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 addq.w #$1, -$2362(a5) */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x002AF8 rts */
    return 0;
}

int Pb_04FA74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d2w, d3w;

    r->a[7] -= 12u;                                     /* 0x04FA74 movem.l d2-d3/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = rd32(m, a5 + 0x2F9Au);                         /* 0x04FA78 movea.l $2f9a(a5), a0 */
    a0 = rd32(m, a0 + 4u);                              /* 0x04FA7C movea.l $4(a0), a0 */
    r->a[0] = a0;

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a0 + 4u)); /* 0x04FA80 add.w $4(a0), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a0 + 6u)); /* 0x04FA84 add.w $6(a0), d3 */
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, rd16(m, a0 + 8u));                  /* 0x04FA88 move.w $8(a0), -(a7) */
    push_word(m, r, 0x01A0u);                           /* 0x04FA8C move.w #$1a0, -(a7) */
    push_word(m, r, d3w);                               /* 0x04FA90 move.w d3, -(a7) */
    push_word(m, r, d2w);                               /* 0x04FA92 move.w d2, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x04FA94 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a0));                       /* 0x04FA98 move.l (a0), -(a7) */
    push_long(m, r, 0x0004FAA0u);                       /* 0x04FA9A jsr $2ae0.l */
    sub_002AE0(m, r);
    r->a[7] += 14u;                                     /* 0x04FAA0 lea.l $e(a7), a7 */

    r->d[2] = rd32(m, r->a[7] + 0u);                    /* 0x04FAA4 movem.l (a7)+, d2-d3/a0 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x04FAA8 rts */
    return 0;
}
