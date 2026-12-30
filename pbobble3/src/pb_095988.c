/* ROM 0x095988: update cursor selection index A5+0x3038 using player index A5+0x302C and max index A5+0x3036 via 0x0959A0. */
#include "pb_auto.h"

static void fn_0959A0(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)(uint16_t)r->d[0];
    uint32_t ptr;
    uint8_t b;
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];

    r->a[0] = 0x00080880u;                          /* 0x0959A0 lea.l $80880.l, a0 */
    ptr = rd32(m, r->a[0] + (uint32_t)((int32_t)idx * 4)); /* 0x0959A6 move.b ([a0, d0.w * 4]), d0 */
    b = rd8(m, ptr);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;

    if ((b & 0x08u) != 0u) {                        /* 0x0959AA..0x0959AE btst.b #$3, d0 ; beq.b $959b8 */
        /* 0x0959B0..0x0959B6 (no capture reaches it yet, not counted) */
        d1 = (uint16_t)(d1 + 1u);
        r->d[1] = set_word(r->d[1], d1);
        if ((int16_t)d1 > (int16_t)d2) {
            d1 = 0u;
            r->d[1] = 0u;
        }
    }

    if ((b & 0x04u) != 0u) {                        /* 0x0959B8..0x0959BC btst.b #$2, d0 ; beq.b $959c4 */
        /* 0x0959BE..0x0959C2 (no capture reaches it yet, not counted) */
        d1 = (uint16_t)(d1 - 1u);
        r->d[1] = set_word(r->d[1], d1);
        if ((d1 & 0x8000u) != 0u) {
            d1 = d2;
            r->d[1] = set_word(r->d[1], d1);
        }
    }

    r->a[7] += 4u;                                  /* 0x0959C4 rts */
}

int Pb_095988(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u); /* 0x095988..0x09598C */

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x3038u)); /* 0x09598E move.w $3038(a5), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x3036u)); /* 0x095992 move.w $3036(a5), d2 */

    push_long(m, r, 0x0009599Au);                   /* 0x095996 bsr.w $959a0 */
    fn_0959A0(m, r);

    wr16(m, a5 + 0x3038u, (uint16_t)r->d[1]);       /* 0x09599A move.w d1, $3038(a5) */
    r->a[7] += 4u;                                  /* 0x09599E rts */
    return 0;
}
