/* ROM 0x025AF6: probe 2x2 tilemap cells at 0x614000 for screen coordinates (D0,D1) */
#include "gl_auto.h"

int Gl_025AF6(const f3mem_t *m, f3regs_t *r)
{
    uint8_t scale_b;
    uint16_t d0w, d1w, d2w;

    /* 0x025AF6 move.b -$7f30(a5),d2 ; beq.b $25b0e */
    scale_b = rd8(m, r->a[5] - 0x7F30u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        /* 0x025AFC..0x025B0C */
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    /* 0x025B0E..0x025B26 */
    d0w = (uint16_t)r->d[0] + 0x68u;
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - 0x42F2u)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - 0x42F0u))) >> 2) & 0x00FCu);

    /* 0x025B2A lea.l $614000.l,a2 */
    r->a[2] = 0x614000u;

    /* 0x025B30..0x025B38 */
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        goto done;
    }

    /* 0x025B3A..0x025B48 */
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        goto done;
    }

    /* 0x025B4A..0x025B5A */
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        goto done;
    }

    /* 0x025B5C..0x025B64 */
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    (void)rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w);

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    /* 0x025B68 rts */
    r->a[7] += 4u;
    return 0;
}
