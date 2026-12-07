/* ROM 0x0258D8: test point (D0,D1) against P1/P2 hitboxes and set bit 7 of player status if hit */
#include "gl_auto.h"

static int point_hit_player(const f3mem_t *m, f3regs_t *r, uint32_t box_off, uint32_t flag_off)
{
    /* 0x0258E0 / 0x02590A cmp.l -box_off(a5),d1 ; bge.b */
    if ((int32_t)r->d[1] >= (int32_t)rd32(m, r->a[5] - box_off)) {
        return 0;
    }
    /* 0x0258E6 / 0x025910 cmp.l -(box_off+4)(a5),d1 ; blt.b */
    if ((int32_t)r->d[1] < (int32_t)rd32(m, r->a[5] - (box_off + 4u))) {
        return 0;
    }
    /* 0x0258EC / 0x025916 cmp.l -(box_off+8)(a5),d0 ; bge.b */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, r->a[5] - (box_off + 8u))) {
        return 0;
    }
    /* 0x0258F2 / 0x02591C cmp.l -(box_off+12)(a5),d0 ; blt.b */
    if ((int32_t)r->d[0] < (int32_t)rd32(m, r->a[5] - (box_off + 0x0Cu))) {
        return 0;
    }
    /* 0x0258F8 / 0x025922 bset.b #$7,-flag_off(a5) */
    wr8(m, r->a[5] - flag_off, rd8(m, r->a[5] - flag_off) | 0x80u);
    return 1;
}

int Gl_0258D8(const f3mem_t *m, f3regs_t *r)
{
    uint8_t active = rd8(m, r->a[5] - 0x34EEu);

    /* 0x0258D8 btst.b #$0,-$34ee(a5) ; beq.b $25902 */
    if ((active & 1u) && point_hit_player(m, r, 0x3490u, 0x34C4u)) {
        /* 0x0258FE tst.l a7 ; rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x025902 btst.b #$1,-$34ee(a5) ; beq.b $2592c */
    if ((active & 2u) && point_hit_player(m, r, 0x3390u, 0x33C4u)) {
        /* 0x025928 tst.l a7 ; rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x02592C cmp.w d0,d0 ; rts */
    r->a[7] += 4u;
    return 0;
}
