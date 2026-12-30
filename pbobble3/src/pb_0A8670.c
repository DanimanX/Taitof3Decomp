/* ROM 0x0A8670: convert D0.w popped groups and character type D2.b into garbage D0.w (quotient /4) and remainder D1.w (%4). */
#include "pb_auto.h"

int Pb_0A8670(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    uint8_t d2b = (uint8_t)(r->d[2] & 0xFFu);
    uint16_t step;

    (void)m;
    if (d0w == 0u) {                                /* 0x0A8670..0x0A8672 tst.w d0 ; beq.w $a86c2 */
        r->a[7] += 4u;                              /* 0x0A86C2 rts */
        return 0;
    }

    d0w = (uint16_t)(d0w - 1u);                     /* 0x0A8676 subi.w #$1, d0 */
    switch (d2b) {                                  /* 0x0A867A..0x0A86BE */
    case 1u:  step = 4u; break;                     /* 0x0A8688..0x0A868C -> 0x0A86C4 */
    case 2u:  step = 5u; break;                     /* 0x0A8680..0x0A8684 -> 0x0A86FA */
    case 3u:
    case 4u:  step = 7u; break;                     /* 0x0A868E..0x0A869A -> 0x0A870C */
    case 5u:
    case 7u:  step = 8u; break;                     /* 0x0A869E..0x0A86B2 -> 0x0A871E */
    case 6u:  step = 9u; break;                     /* 0x0A86A6..0x0A86AA -> 0x0A86E8 */
    default:  step = 6u; break;                     /* 0x0A867A..0x0A867E, 0x0A86B6..0x0A86BE -> 0x0A86D6 */
    }

    for (;;) {
        d1w = (uint16_t)(d1w + step);
        if (d0w-- == 0u) {                          /* dbra d0 */
            break;
        }
    }

    d0w = (uint16_t)(d1w >> 2);                     /* move.w d1, d0 ; lsr.w #$2, d0 */
    d1w &= 3u;                                      /* andi.w #$3, d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    r->a[7] += 4u;                                  /* 0x0A86C2 rts */
    return 0;
}
