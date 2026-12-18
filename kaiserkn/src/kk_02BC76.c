/* ROM 0x02BC76: roll AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from 0x02C02A, else check distance D2.w and opponent state A3+0x56/A3+0x5C and exit to 0x02AE64 (or yield via 0x000A86). */
#include "kk_auto.h"

int Kk_02BC76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)r->d[2];

    push_long(m, r, 0x0002BC7Cu);                                  /* 0x02BC76 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02BC7C beq.w $2c01a */
        d0w = rd16(m, a5 + 0x13BCu);                               /* 0x02C01A move.w $13bc(a5),d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x02C01E add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x011Eu,                                      /* 0x02C020 move.w $2c02a(pc,d0.w),$11e(a2) */
             rd16(m, 0x0002C02Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02C026 bra.w $2ae64 (stack untouched) */
    }

    if (d2w > 0x00A0u) {                                           /* 0x02BC80..0x02BC84 cmpi.w #$a0,d2 ; bhi.b $2bc96 */
        if (rd16(m, a3 + 0x5Cu) != 5u) {                           /* 0x02BC96..0x02BC9C cmpi.w #$5,$5c(a3) ; bne.w $2ae64 */
            return 0;                                              /* exits to 0x02AE64 (stack untouched) */
        }
        /* 0x02BCA0..0x02BCB4 (no capture reaches it yet, not counted) -> 0x02B174 / 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    if (d2w <= 0x0074u) {                                          /* 0x02BC86..0x02BC8A cmpi.w #$74,d2 ; bls.b $2bcb6 */
        if (rd16(m, a3 + 0x56u) == 4u) {                           /* 0x02BCB6..0x02BCBC cmpi.w #$4,$56(a3) ; beq.b $2bccc */
            if (rd16(m, a3 + 0x5Cu) != 5u) {                       /* 0x02BCCC..0x02BCD2 cmpi.w #$5,$5c(a3) ; bne.w $2ae64 */
                return 0;                                          /* exits to 0x02AE64 (stack untouched) */
            }
            /* 0x02BCD6..0x02BCE0 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
            return -1;
        }
        /* 0x02BCBE..0x02BCC8 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    /* 0x02BC8C..0x02BC90 (no capture reaches it yet, not counted) -> 0x02AA3C -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
