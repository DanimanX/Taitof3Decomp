/* ROM 0x036B7C: AI projectile/range check via Kk_02AE04 and Kk_02ACB4, resetting SP from A2+0x120 and exiting to 0x0367D6 or yielding via 0x02A8A2/0x02A902/0x02A96A/0x02A9E0. */
#include "kk_auto.h"

int Kk_036B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00036B82u);                                  /* 0x036B7C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x036B82 beq.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x036B86 movea.l $120(a2),a7 */

    if ((int32_t)r->d[7] < 0) {                                    /* 0x036B8A..0x036B8C tst.l d7 ; bmi.w $36bf0 */
        /* 0x036BF0 (no capture reaches it yet, not counted) -> 0x001FFA / 0x02A8A2 / 0x02A9E0 -> 0x000A86 */
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[2] < 0) {                          /* 0x036B90..0x036B92 tst.w d2 ; bmi.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 */
    }
    if ((uint16_t)r->d[2] > 0x0070u) {                             /* 0x036B96..0x036B9A cmpi.w #$70,d2 ; bhi.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 */
    }

    push_long(m, r, 0x00036BA4u);                                  /* 0x036B9E jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x00A0 && (int16_t)d0w >= 0) {             /* 0x036BA4..0x036BAC cmpi.w #$a0,d0 ; bgt.b $36bb0 ; tst.w d0 ; bpl.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 */
    }

    if ((int32_t)r->d[6] < 0 || (r->d[6] & (1u << 26)) != 0u) {    /* 0x036BB0..0x036BB8 tst.l d6 ; bmi.b $36be2 ; btst.b #$1a,d6 ; bne.b $36be2 */
        /* 0x036BE2 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    if ((uint16_t)r->d[2] > 0x0040u) {                             /* 0x036BBA..0x036BBE cmpi.w #$40,d2 ; bhi.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 */
    }

    /* 0x036BC2 (no capture reaches it yet, not counted) -> 0x02A902 -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
