/* ROM 0x02914A: dispatch sprite/graphic script entries from A6 list */
#include "gl_auto.h"

int Gl_02914A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    /* 0x02914A move.w (a6)+,d0 ; bmi.b $2917e */
    d0w = rd16(m, r->a[6]);
    r->a[6] += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {
        /* 0x02917E rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02914E move.w d0,-(a7) */
    push_word(m, r, d0w);

    for (;;) {
        uint16_t tag;
        uint16_t cnt;

        /* 0x029150 tst.w (a6)+ ; bpl.b $29168 */
        tag = rd16(m, r->a[6]);
        r->a[6] += 2u;
        if ((int16_t)tag < 0) {
            /* 0x029154 movea.l $4(a6),a4 ; lea.l $12(a6),a6 */
            uint32_t target;

            r->a[4] = rd32(m, r->a[6] + 4u);
            r->a[6] += 0x12u;
            /* 0x02915C pea.l $29178(pc) */
            push_long(m, r, 0x00029178u);
            /* 0x029162 jmp ([$fff8,a6]) */
            target = rd32(m, r->a[6] - 8u);
            (void)target;
            /* 0x029162 indirect target (no capture reaches it yet, not counted) */
            return -1;
        } else {
            /* 0x029168..0x029176 */
            r->d[4] = set_word(r->d[4], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[5] = set_word(r->d[5], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[2] = set_word(r->d[2], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[3] = set_word(r->d[3], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->d[6] = set_word(r->d[6], rd16(m, r->a[6]));
            r->a[6] += 2u;
            r->a[1] = rd32(m, r->a[6]);
            r->a[6] += 4u;
            r->a[2] = rd32(m, r->a[6]);
            r->a[6] += 4u;
            /* 0x029176 jsr (a2) */
            push_long(m, r, 0x00029178u);
            /* 0x029176 indirect target (no capture reaches it yet, not counted) */
            return -1;
        }

        /* 0x029178 subq.w #$1,(a7) ; bpl.b $29150 */
        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0) {
            break;
        }
    }

    /* 0x02917C addq.l #$2,a7 ; rts */
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}
