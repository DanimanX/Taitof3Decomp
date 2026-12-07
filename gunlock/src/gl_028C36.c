/* ROM 0x028C36: compute layer/priority flags in D3 by comparing D2 against A5+0x45CC table */
#include "gl_auto.h"

int Gl_028C36(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    /* 0x028C36 moveq #$0,d3 */
    r->d[3] = 0u;
    /* 0x028C38 move.w $45ca(a5),d0 ; bmi.b $28c50 */
    cnt = rd16(m, r->a[5] + 0x45CAu);
    r->d[0] = set_word(r->d[0], cnt);
    if ((int16_t)cnt < 0) {
        /* 0x028C50 rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x028C3E lea.l $45cc(a5),a0 */
    r->a[0] = r->a[5] + 0x45CCu;
    do {
        /* 0x028C42 cmp.l (a0),d2 ; ble.b $28c4a */
        if ((int32_t)r->d[2] > (int32_t)rd32(m, r->a[0])) {
            /* 0x028C46 addi.b #$40,d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(r->d[3] + 0x40u);
        }
        /* 0x028C4A addq.l #$8,a0 */
        r->a[0] += 8u;
        /* 0x028C4C dbra d0,$28c42 */
        cnt = (uint16_t)(cnt - 1u);
        r->d[0] = set_word(r->d[0], cnt);
    } while (cnt != 0xFFFFu);

    /* 0x028C50 rts */
    r->a[7] += 4u;
    return 0;
}
