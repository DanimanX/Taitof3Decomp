/* ROM 0x0D1034: advance the A5+0x1CBC scroll accumulator towards the
 * A5+0x1CB8 target by half the remaining distance, clamping the per-frame
 * delta to the signed {-0x20000..0x20000} cmp2 window at 0xD1068, then
 * re-average the old A5+0x1CC0 delta and commit it. */
#include "ea_auto.h"

/* cmp2.l: carry set when v is outside the signed 32-bit bound pair. */
static int s_cmp2_l_out(int32_t v, int32_t lo, int32_t hi)
{
    return v < lo || v > hi;
}

int Ea_0D1034(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    int32_t lo = (int32_t)rd32(m, 0x000D1068u);     /* cmp2 bounds at 0xD1068 */
    int32_t hi = (int32_t)rd32(m, 0x000D106Cu);     /* and 0xD106C */

    d1 = rd32(m, a5 + 0x1CC0u);                     /* 0x0D1034 */
    d0 = rd32(m, a5 + 0x1CB8u);                     /* 0x0D1038 */
    d0 = (uint32_t)((int32_t)d0 - (int32_t)rd32(m, a5 + 0x1CBCu)); /* 0x0D103C */
    d0 = (uint32_t)((int32_t)d0 >> 1);              /* 0x0D1040 asr.l #1 */

    /* 0x0D1042 cmp2.l {-0x20000..0x20000},d0 ; 0x0D1048 bcc 0xD1058 */
    if (s_cmp2_l_out((int32_t)d0, lo, hi)) {
        d2 = d0;                                    /* 0x0D104A */
        d0 = 0x00020000u;                           /* 0x0D104C */
        if ((int32_t)d2 < 0)                        /* 0x0D1052 tst.l ; bpl */
            d0 = (uint32_t)-(int32_t)d0;            /* 0x0D1056 neg.l d0 */
        r->d[2] = d2;
    }

    wr32(m, a5 + 0x1CC0u, d0);                      /* 0x0D1058 */
    d1 = (uint32_t)((int32_t)d1 - (int32_t)d0);     /* 0x0D105C sub.l d0,d1 */
    d1 = (uint32_t)((int32_t)d1 >> 2);              /* 0x0D105E asr.l #2 */
    d0 = (uint32_t)((int32_t)d0 + (int32_t)d1);     /* 0x0D1060 add.l d1,d0 */
    /* 0x0D1062 add.l d0,$1CBC(a5) */
    wr32(m, a5 + 0x1CBCu, (uint32_t)((int32_t)rd32(m, a5 + 0x1CBCu) + (int32_t)d0));

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0D1066 rts */
    return 0;
}
