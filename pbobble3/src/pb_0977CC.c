/* ROM 0x0977CC: advance background parallax scroll at A5+0x30BC/30C0 and stream tilemap columns via Pb_0053A0. */
#include "pb_auto.h"

int Pb_0977CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t v30bc;
    int32_t v30c0;

    /* 0x0977CC..0x0977DC */
    v30bc = rd32(m, a5 + 0x30BCu) - 0x00004000u;
    wr32(m, a5 + 0x30BCu, v30bc);
    v30c0 = (int32_t)(rd32(m, a5 + 0x30C0u) - 0x00004000u);
    wr32(m, a5 + 0x30C0u, (uint32_t)v30c0);

    if (v30c0 < 0) {
        uint32_t d0 = 0u;
        uint16_t d1, d2;
        uint32_t addr;

        /* 0x0977E0..0x0977F6 */
        wr32(m, a5 + 0x30C0u, (uint32_t)v30c0 + 0x00200000u);
        wr16(m, a5 + 0x30C4u, (uint16_t)(rd16(m, a5 + 0x30C4u) - 2u));

        d1 = (uint16_t)(rd16(m, a5 + 0x30C4u) & 0x001Fu);
        d2 = rd16(m, a5 + 0x30C6u);

        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);

        /* 0x0977FA movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);

        /* 0x0977FE..0x097820 */
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x0020u);

        d0 = set_word(d0, (uint16_t)((uint16_t)(d0 << 2) + (uint16_t)(d1 << 7)));
        addr = (uint32_t)((int32_t)(int16_t)d0 + 0x00613000);
        r->d[0] = addr;
        r->d[1] = set_word(r->d[1], (uint16_t)(d1 << 7));

        push_long(m, r, addr);
        push_long(m, r, rd32(m, (uint32_t)(0x00097844 + (int32_t)(int16_t)d2 * 4)));
        push_long(m, r, 0x00097826u);
        Pb_0053A0(m, r);

        /* 0x097826..0x09782A lea.l $10(a7), a7 ; movem.l (a7)+, d0-d1 */
        r->a[7] += 16u;
        r->d[0] = rd32(m, r->a[7]);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        /* 0x09782E..0x097838 */
        d2 = (uint16_t)(d2 + 1u);
        if ((int16_t)d2 < 0x0015) {
            r->d[2] = set_word(r->d[2], d2);
        } else {
            d2 = 0u;
            r->d[2] = 0u;
        }
        wr16(m, a5 + 0x30C6u, d2);
    }

    /* 0x09783C..0x097842 move.l $30bc(a5), -$638(a5) ; rts */
    wr32(m, a5 - 0x0638u, rd32(m, a5 + 0x30BCu));
    r->a[7] += 4u;
    return 0;
}
