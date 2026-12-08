/* ROM 0x056A60: step the 16-bit counter at A4+0x120 toward the target word at
 * A4+0x148 (+1 per call while below it, -4 while above, snapping onto the target). */
#include "gl_auto.h"

int Gl_056A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    int16_t  res;

    /* 0x056A60  move.w $148(a4),d0   (upper word of D0 untouched) */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0148u);
    r->d[0] = d0;

    /* 0x056A64  move.w d0,d1         (word move: only D1's LOW word changes,
                                       * its upper word is kept from the old D1) */
    d1 = (r->d[1] & 0xFFFF0000u) | (d0 & 0xFFFFu);
    r->d[1] = d1;

    /* 0x056A66  sub.w $120(a4),d0    (16-bit signed difference target-current) */
    res = (int16_t)(d0 - (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0120u));
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)res;
    r->d[0] = d0;

    /* 0x056A6A  ble.b $56a72   (signed: res <= 0, i.e. current >= target) */
    if (res <= 0) {
        /* 0x056A72  addq.w #4,d0 */
        d0 = (d0 & 0xFFFF0000u) | ((uint32_t)(uint16_t)(d0 + 4u));
        r->d[0] = d0;

        /* 0x056A74  bmi.b $56a7c */
        if ((int16_t)(uint16_t)d0 < 0) {
            /* 0x056A7C  subq.w #4,$120(a4) */
            wr16(m, a4 + 0x0120u, (uint16_t)(rd16(m, a4 + 0x0120u) - 4u));
        } else {
            /* 0x056A76  move.w d1,$120(a4)   -- snap onto the target */
            wr16(m, a4 + 0x0120u, (uint16_t)d1);
        }
    } else {
        /* 0x056A6C  addq.w #1,$120(a4) */
        wr16(m, a4 + 0x0120u, (uint16_t)(rd16(m, a4 + 0x0120u) + 1u));
    }

    /* 0x056A80  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
