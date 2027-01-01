/* ROM 0x002C42: toggle bit (D1 & 31) of D3, add *(A6)+ to D6, and if signed result < 0 emit a sprite entry from (A0+2), D0, D1, D2 into *(A5-0x23F4) and increment A5-0x2362. */
#include "pb_auto.h"

int Pb_002C42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d6 = r->d[6];
    uint32_t src, res;
    int n_flag, v_flag;

    d3 ^= (1u << (d1 & 31u));                      /* 0x002C42 bchg.b d1, d3 */

    src = rd32(m, a6);                              /* 0x002C44 add.l (a6)+, d6 */
    a6 += 4u;
    res = d6 + src;
    n_flag = (res & 0x80000000u) != 0u;
    v_flag = (((d6 ^ res) & (src ^ res)) & 0x80000000u) != 0u;
    d6 = res;

    if (n_flag ^ v_flag) {                          /* 0x002C46 blt.w $2c4c */
        uint16_t d0w, d1w, d2w;

        a0 += 2u;                                   /* 0x002C4C addq.w #$2, a0 */
        a1 = rd32(m, a5 - 0x23F4u);                 /* 0x002C4E movea.l -$23f4(a5), a1 */
        wr16(m, a1, rd16(m, a0));                   /* 0x002C52 move.w (a0)+, (a1)+ */
        a0 += 2u;
        a1 += 2u;
        wr16(m, a1, (uint16_t)d0);                  /* 0x002C54 move.w d0, (a1)+ */
        a1 += 2u;
        d1w = (uint16_t)(d1 & 0x0FFFu);             /* 0x002C56 andi.w #$fff, d1 */
        d1 = set_word(d1, d1w);
        wr16(m, a1, d1w);                           /* 0x002C5A move.w d1, (a1)+ */
        a1 += 2u;
        d2w = (uint16_t)(d2 & 0x0FFFu);             /* 0x002C5C andi.w #$fff, d2 */
        d2 = set_word(d2, d2w);
        wr16(m, a1, d2w);                           /* 0x002C60 move.w d2, (a1)+ */
        a1 += 2u;
        d0 = (d0 >> 16) | (d0 << 16);               /* 0x002C62 swap d0 */
        d0w = (uint16_t)(d0 & 0x03FFu);             /* 0x002C64 andi.w #$3ff, d0 */
        d1w = rd16(m, a0);                          /* 0x002C68 move.w (a0)+, d1 */
        a0 += 2u;
        d1w &= 0x0300u;                             /* 0x002C6A andi.w #$300, d1 */
        d1 = set_word(d1, d1w);
        d0w ^= d1w;                                 /* 0x002C6E eor.w d1, d0 */
        d0 = set_word(d0, d0w);
        wr16(m, a1, d0w);                           /* 0x002C70 move.w d0, (a1) */
        wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002C72 addq.w #$1, -$2362(a5) */
        a1 += 8u;                                   /* 0x002C76 addq.w #$8, a1 */
        wr32(m, a5 - 0x23F4u, a1);                  /* 0x002C78 move.l a1, -$23f4(a5) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[6] = a6;
    r->a[7] += 4u;                                  /* 0x002C4A / 0x002C7C rts */
    return 0;
}
