/* ROM 0x0529F0: adjust sprite coordinates relative to A5+0x2FB8/0x2FBC and emit via mid-entry 0x002AE0. */
#include "pb_auto.h"

/* partial 0x002ACA (entry 0x002AE0): mid-instruction entry into 0x002ACA; OR 0x48 into D3.b, combine (A1)+/D0 into *(A0), advance A0 by 8, increment A5-0x2362. */
static int sub_002AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] & 0xFFu) | 0x48u); /* 0x002AE0 ori.b #$48, d3 */
    d1w = rd16(m, a1);                              /* 0x002AE4 move.w (a1)+, d1 */
    a1 += 2u;
    d1w &= 0x0300u;                                 /* 0x002AE6 andi.w #$300, d1 */
    d1w ^= (uint16_t)(d0 & 0xFFFFu);                /* 0x002AEA eor.w d0, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x002AEC swap d0 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (d0 & 0x00FFu)); /* 0x002AEE move.b d0, d1 */
    wr16(m, a0, d1w);                               /* 0x002AF0 move.w d1, (a0) */
    a0 += 8u;                                       /* 0x002AF2 addq.w #$8, a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 addq.w #$1, -$2362(a5) */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x002AF8 rts */
    return 0;
}

int Pb_0529F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 8u;
    uint16_t d0w, d1w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x0529F0 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x0529F4 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0w = (uint16_t)(rd16(m, a6_frame + 0x0Cu) - rd16(m, a5 + 0x2FB8u)); /* 0x0529F8..0x0529FC */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(rd16(m, a6_frame + 0x0Eu) - rd16(m, a5 + 0x2FBCu)); /* 0x052A00..0x052A04 */
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, rd16(m, a6_frame + 0x12u));     /* 0x052A08 move.w $12(a6), -(a7) */
    push_word(m, r, rd16(m, a6_frame + 0x14u));     /* 0x052A0C move.w $14(a6), -(a7) */
    push_word(m, r, d1w);                           /* 0x052A10 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x052A12 move.w d0, -(a7) */
    push_word(m, r, rd16(m, a6_frame + 0x10u));     /* 0x052A14 move.w $10(a6), -(a7) */
    push_long(m, r, rd32(m, a6_frame + 8u));        /* 0x052A18 move.l $8(a6), -(a7) */
    push_long(m, r, 0x00052A22u);                   /* 0x052A1C jsr $2ae0.l */
    sub_002AE0(m, r);
    r->a[7] += 14u;                                 /* 0x052A22 lea.l $e(a7), a7 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x052A26 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x052A2A unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x052A2C rts */
    return 0;
}
