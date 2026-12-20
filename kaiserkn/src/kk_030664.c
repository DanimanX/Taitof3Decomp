/* ROM 0x030664: AI projectile defense check; computes range threshold via Kk_02ADD8 into D4/D5 (D5=D0, D4=D0+0x20), exits to 0x02FDDE if neither projectile A3+0x2C nor A3+0x30 is active, otherwise queries Kk_02ACB4 and exits to 0x030632 (D0<=D5), yields via 0x02AA22->0x02A8A2 (D5<D0<=D4), or clears A2+0x58 and yields via 0x02A8A2 (D0>D4). */
#include "kk_auto.h"

int Kk_030664(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w, d4w, d5w;

    push_long(m, r, 0x0003066Au);                                  /* 0x030664 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)r->d[0];
    d4w = (uint16_t)(d0w + 0x0020u);                               /* 0x03066A..0x03066C move.w d0,d4 ; addi.w #$20,d4 */
    d5w = d0w;                                                     /* 0x030670 move.w d0,d5 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);

    if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) >= 0 &&           /* 0x030672..0x03067A tst.b ([$2c,a3],$1) ; bmi.b $30688 */
        (int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {           /* 0x03067C..0x030684 tst.b ([$30,a3],$1) ; bpl.w $2fdde */
        return 0;                                                  /* exits to 0x02FDDE (stack untouched) */
    }

    push_long(m, r, 0x0003068Eu);                                  /* 0x030688 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= (int16_t)d5w) {                            /* 0x03068E..0x030690 cmp.w d5,d0 ; ble.b $30632 */
        return 0;                                                  /* exits to 0x030632 (stack untouched) */
    }
    if ((int16_t)d0w > (int16_t)d4w) {                             /* 0x030692..0x030694 cmp.w d4,d0 ; ble.b $306a2 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x030696 clr.w $58(a2) */
        push_long(m, r, 0x000306A0u);                              /* 0x03069A jsr $2a8a2.l */
        return 0;                                                  /* exits at 0x02A8A2 (task yield) */
    }

    r->d[0] = 0x00000004u;                                         /* 0x0306A2 moveq #$4,d0 */
    push_long(m, r, 0x000306AAu);                                  /* 0x0306A4 jsr $2aa22.l */
    /* ROM 0x02AA22: store action D0.w into A2+0x58, decrement 8-frame counter in D1.w, and yield via 0x02A8A2. */
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 0x00000007u;                                         /* 0x02AA26..0x02AA28 moveq #$8,d1 ; subq.w #$1,d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    return 0;                                                      /* exits at 0x02A8A2 (task yield) */
}
