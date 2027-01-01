/* ROM 0x0A8670: convert D0.w popped groups and character type D2.b into garbage D0.w (quotient /4) and remainder D1.w (%4). */
#include "pb_auto.h"

static void run_step(uint16_t d0w, uint16_t d1w, uint16_t step, uint16_t *out_d0, uint16_t *out_d1)
{
    for (;;) {
        d1w = (uint16_t)(d1w + step);
        if (d0w-- == 0u) {
            break;
        }
    }
    *out_d0 = (uint16_t)(d1w >> 2);
    *out_d1 = (uint16_t)(d1w & 3u);
}

int Pb_0A8670(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    uint8_t d2b = (uint8_t)(r->d[2] & 0xFFu);

    (void)m;
    if (d0w == 0u) {                                /* 0x0A8670..0x0A8672 tst.w d0 ; beq.w $a86c2 */
        r->a[7] += 4u;                              /* 0x0A86C2 rts */
        return 0;
    }

    d0w = (uint16_t)(d0w - 1u);                     /* 0x0A8676 subi.w #$1, d0 */
    if (d2b == 0u) {                                /* 0x0A867A..0x0A867E cmpi.b #$0, d2 ; beq.b $a86d6 */
        run_step(d0w, d1w, 6u, &d0w, &d1w);         /* 0x0A86D6..0x0A86E6 */
    } else if (d2b == 2u) {                         /* 0x0A8680..0x0A8684 cmpi.b #$2, d2 ; beq.w $a86fa */
        run_step(d0w, d1w, 5u, &d0w, &d1w);         /* 0x0A86FA..0x0A870A */
    } else if (d2b == 1u) {                         /* 0x0A8688..0x0A868C cmpi.b #$1, d2 ; beq.b $a86c4 */
        run_step(d0w, d1w, 4u, &d0w, &d1w);         /* 0x0A86C4..0x0A86D4 */
    } else if (d2b == 4u) {                         /* 0x0A868E..0x0A8692 cmpi.b #$4, d2 ; beq.w $a870c */
        run_step(d0w, d1w, 7u, &d0w, &d1w);         /* 0x0A870C..0x0A871C */
    } else if (d2b == 3u) {                         /* 0x0A8696..0x0A869A cmpi.b #$3, d2 ; beq.w $a870c */
        run_step(d0w, d1w, 7u, &d0w, &d1w);         /* 0x0A870C..0x0A871C */
    } else if (d2b == 5u) {                         /* 0x0A869E..0x0A86A2 cmpi.b #$5, d2 ; beq.w $a871e */
        run_step(d0w, d1w, 8u, &d0w, &d1w);         /* 0x0A871E..0x0A872E */
    } else if (d2b == 6u) {                         /* 0x0A86A6..0x0A86AA cmpi.b #$6, d2 ; beq.w $a86e8 */
        run_step(d0w, d1w, 9u, &d0w, &d1w);         /* 0x0A86E8..0x0A86F8 */
    } else if (d2b == 7u) {                         /* 0x0A86AE..0x0A86B2 cmpi.b #$7, d2 ; beq.w $a871e */
        run_step(d0w, d1w, 8u, &d0w, &d1w);         /* 0x0A871E..0x0A872E */
    } else if (d2b == 9u) {                         /* 0x0A86B6..0x0A86BA cmpi.b #$9, d2 ; beq.w $a86d6 */
        run_step(d0w, d1w, 6u, &d0w, &d1w);         /* 0x0A86D6..0x0A86E6 */
    } else {                                        /* 0x0A86BE bra.w $a86d6 */
        run_step(d0w, d1w, 6u, &d0w, &d1w);         /* 0x0A86D6..0x0A86E6 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0A86C2 rts */
    return 0;
}
