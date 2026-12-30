/* ROM 0x04A654: draw NUL-terminated ASCII string A0 at (D0.w, D1.w) with attribute D2.w using font table 0x12C0B6 and 0x002AE0. */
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

int Pb_04A654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;                    /* 0x04A654 movem.l d0-d4/a0-a1, -(a7) */

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);

    r->a[1] = 0x0012C0B6u;                          /* 0x04A658 lea.l $12c0b6.l, a1 */
    r->d[3] = set_word(r->d[3], 0u);                /* 0x04A65E clr.w d3 */

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]);               /* 0x04A660 move.b (a0)+, d3 */
        r->a[0] += 1u;
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x04A662 beq.b $4a68e */
            break;
        }
        {
            uint8_t idx = (uint8_t)(ch - 0x20u);    /* 0x04A664 subi.b #$20, d3 */
            uint16_t d3w = (uint16_t)((((uint16_t)r->d[3] & 0xFF00u) | idx) << 2); /* 0x04A668 lsl.w #$2, d3 */
            uint32_t d4;
            r->d[3] = set_word(r->d[3], d3w);
            d4 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d3w); /* 0x04A66A move.l (a1, d3.w), d4 */
            r->d[4] = d4;
            if (d4 != 0u) {                         /* 0x04A66E beq.b $4a68a */
                push_word(m, r, 0u);                /* 0x04A670 move.w #$0, -(a7) */
                push_word(m, r, (uint16_t)r->d[2]); /* 0x04A674 move.w d2, -(a7) */
                push_word(m, r, (uint16_t)r->d[1]); /* 0x04A676 move.w d1, -(a7) */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x04A678 move.w d0, -(a7) */
                push_word(m, r, 0u);                /* 0x04A67A move.w #$0, -(a7) */
                push_long(m, r, d4);                /* 0x04A67E move.l d4, -(a7) */
                push_long(m, r, 0x0004A686u);       /* 0x04A680 jsr $2ae0.l */
                sub_002AE0(m, r);
                r->a[7] += 14u;                     /* 0x04A686 lea.l $e(a7), a7 */
            }
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x04A68A addq.w #$8, d0 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A68E movem.l (a7)+, d0-d4/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                              /* 0x04A692 rts */
    return 0;
}
