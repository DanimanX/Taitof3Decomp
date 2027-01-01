/* ROM 0x064324: increment two frame counters at A5-0x60CA/A5-0x60C6 and advance stages at A5-0x60CC/A5-0x60C8 against difficulty threshold tables. */
#include "pb_auto.h"

int Pb_064324(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt1 = (uint16_t)(rd16(m, a5 - 0x60CAu) + 1u); /* 0x064324 addq.w #$1, -$60ca(a5) */
    uint16_t cnt2 = (uint16_t)(rd16(m, a5 - 0x60C6u) + 1u); /* 0x064328 addq.w #$1, -$60c6(a5) */
    uint16_t stg1 = rd16(m, a5 - 0x60CCu);
    uint16_t stg2;

    wr16(m, a5 - 0x60CAu, cnt1);
    wr16(m, a5 - 0x60C6u, cnt2);

    if (stg1 != 2u) {                                       /* 0x06432C..0x064332 cmpi.w #$2, -$60cc(a5) ; beq.b $64350 */
        uint16_t d1w = (uint16_t)(rd16(m, a5 - 0x6104u) << 1); /* 0x064338..0x06433C move.w -$6104(a5), d1 ; lsl.w #$1, d1 */
        int16_t lim1;

        r->d[0] = set_word(r->d[0], cnt1);                  /* 0x064334 move.w -$60ca(a5), d0 */
        d1w = (uint16_t)(d1w + stg1);                       /* 0x06433E add.w -$60cc(a5), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        lim1 = (int16_t)rd16(m, (uint32_t)(0x00064376u + (int32_t)(int16_t)d1w * 2)); /* 0x064342 cmp.w $64376(pc, d1.w * 2), d0 */
        /* 0x064346..0x064348 nop ; nop */
        if ((int16_t)cnt1 > lim1) {                         /* 0x06434A ble.b $64350 */
            wr16(m, a5 - 0x60CCu, (uint16_t)(stg1 + 1u));   /* 0x06434C addq.w #$1, -$60cc(a5) */
        }
    }

    stg2 = rd16(m, a5 - 0x60C8u);
    if (stg2 != 2u) {                                       /* 0x064350..0x064356 cmpi.w #$2, -$60c8(a5) ; beq.b $64374 */
        uint16_t d1w = (uint16_t)(rd16(m, a5 - 0x6104u) << 1); /* 0x06435C..0x064360 move.w -$6104(a5), d1 ; lsl.w #$1, d1 */
        int16_t lim2;

        r->d[0] = set_word(r->d[0], cnt2);                  /* 0x064358 move.w -$60c6(a5), d0 */
        d1w = (uint16_t)(d1w + stg2);                       /* 0x064362 add.w -$60c8(a5), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        lim2 = (int16_t)rd16(m, (uint32_t)(0x0006438Eu + (int32_t)(int16_t)d1w * 2)); /* 0x064366 cmp.w $6438e(pc, d1.w * 2), d0 */
        /* 0x06436A..0x06436C nop ; nop */
        if ((int16_t)cnt2 > lim2) {                         /* 0x06436E ble.b $64374 */
            wr16(m, a5 - 0x60C8u, (uint16_t)(stg2 + 1u));   /* 0x064370 addq.w #$1, -$60c8(a5) */
        }
    }

    r->a[7] += 4u;                                          /* 0x064374 rts */
    return 0;
}
