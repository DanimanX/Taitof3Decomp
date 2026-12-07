/* ROM 0x025930: test bounds D2-D5 against P1/P2 hitboxes and set bit 7 of player status if hit */
#include "gl_auto.h"

static void check_player_box(const f3mem_t *m, f3regs_t *r, uint32_t box_off, uint32_t flag_off)
{
    int32_t v;

    /* 0x02593A / 0x02595E lea.l -off(a5),a0 */
    r->a[0] = r->a[5] - box_off;
    /* 0x02593E cmp.l (a0)+,d3 ; ble.b */
    v = (int32_t)rd32(m, r->a[0]);
    r->a[0] += 4u;
    if ((int32_t)r->d[3] <= v) {
        return;
    }
    /* 0x025942 cmp.l (a0)+,d2 ; bgt.b */
    v = (int32_t)rd32(m, r->a[0]);
    r->a[0] += 4u;
    if ((int32_t)r->d[2] > v) {
        return;
    }
    /* 0x025946 cmp.l (a0)+,d5 ; ble.b */
    v = (int32_t)rd32(m, r->a[0]);
    r->a[0] += 4u;
    if ((int32_t)r->d[5] <= v) {
        return;
    }
    /* 0x02594A cmp.l (a0)+,d4 ; bgt.b */
    v = (int32_t)rd32(m, r->a[0]);
    r->a[0] += 4u;
    if ((int32_t)r->d[4] > v) {
        return;
    }
    /* 0x02594E bset.b #$7,-flag_off(a5) ; moveq #$ff,d0 */
    wr8(m, r->a[5] - flag_off, rd8(m, r->a[5] - flag_off) | 0x80u);
    r->d[0] = 0xFFFFFFFFu;
}

int Gl_025930(const f3mem_t *m, f3regs_t *r)
{
    uint8_t active;

    /* 0x025930 moveq #$0,d0 */
    r->d[0] = 0u;
    active = rd8(m, r->a[5] - 0x34EEu);
    /* 0x025932 btst.b #$0,-$34ee(a5) ; beq.b $25956 */
    if (active & 1u) {
        check_player_box(m, r, 0x34ACu, 0x34C4u);
    }
    /* 0x025956 btst.b #$1,-$34ee(a5) ; beq.b $2597a */
    if (active & 2u) {
        check_player_box(m, r, 0x33ACu, 0x33C4u);
    }
    /* 0x02597A tst.w d0 ; rts */
    r->a[7] += 4u;
    return 0;
}
