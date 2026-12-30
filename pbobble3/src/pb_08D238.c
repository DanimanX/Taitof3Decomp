/* ROM 0x08D238: query P2 start/credit state via 0x00280C and select prompt string in A0 via 0x08D24A. */
#include "pb_auto.h"

/* ROM 0x00280C: check P2 credit/start readiness; returns D0.b = 0xFF (free/ready), remaining coins, or 0. */
static int sub_00280C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x240Eu);          /* 0x00280C move.w -$240e(a5), d0 */

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                /* 0x002810 beq.b $2822 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |         /* 0x002822..0x002826 tst.w -$2420(a5) ; seq.b d0 */
                  ((rd16(m, a5 - 0x2420u) == 0u) ? 0xFFu : 0x00u);
        r->a[7] += 4u;                              /* 0x002828 rts */
        return 0;
    }

    {
        /* 0x002812..0x002820 (no capture reaches it yet, not counted) */
        uint16_t sub_val = rd16(m, a5 - 0x241Eu);   /* 0x002812 sub.w -$241e(a5), d0 */
        uint16_t diff = (uint16_t)(d0w - sub_val);
        r->d[0] = set_word(r->d[0], diff);
        if ((int16_t)d0w <= (int16_t)sub_val ||     /* 0x002816 ble.b $281e */
            rd16(m, a5 - 0x2420u) != 0u) {          /* 0x002818..0x00281C tst.w -$2420(a5) ; beq.b $2820 */
            r->d[0] = 0u;                           /* 0x00281E moveq #$0, d0 */
        }
    }

    r->a[7] += 4u;                                  /* 0x002828 rts */
    return 0;
}

int Pb_08D238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D23Eu);                   /* 0x08D238 jsr $280c.l */
    if (sub_00280C(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]); /* 0x08D23E ext.w d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x2408u)); /* 0x08D240 move.w -$2408(a5), d1 */

    push_long(m, r, 0x0008D248u);                   /* 0x08D244 bsr.w $8d24a */
    if (Pb_08D24A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x08D248 rts */
    return 0;
}
