/* ROM 0x00E596: place the attached sprite A6+0xC0 by the current animation
 * frame of A6 (tile index *(*(A6+0x1E) + 4*(A6+0x22))): x offset from
 * 0x0E5E6 (mirrored when A6 is flipped, bit 4 of byte 0) + A6+0x2E, y
 * offset from 0x0E5E8 + A6+0x32, tile from 0x0E5D8 (a negative tile flips it
 * back), flip into bit 1 of the sprite's byte 0. */
#include "bb_auto.h"

int Bb_00E596(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = a6 + 0xC0u, a0 = rd32(m, a6 + 0x1Eu);
    uint16_t d0, d1;
    uint32_t f;

    r->a[4] = a4;                              /* 0x00E596 lea $C0(a6),a4 */
    r->a[0] = a0;
    d0 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x22u) * 4u); /* move.w $22(a6),d0 ; move.w (a0,d0.w*4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = rd16(m, 0x0E5E6u + (uint32_t)(int32_t)(int16_t)d0 * 4u);
    f = (rd8(m, a6) & 0x10u) ? 0xFFFFFFFFu : 0u; /* bfexts (a6){3:1} ; bpl */
    if (f)
        d1 = (uint16_t)-d1;
    wr16(m, a4 + 6u, (uint16_t)(d1 + rd16(m, a6 + 0x2Eu)));
    d1 = (uint16_t)(rd16(m, 0x0E5E8u + (uint32_t)(int32_t)(int16_t)d0 * 4u) + rd16(m, a6 + 0x32u));
    wr16(m, a4 + 0x0Au, d1);
    d1 = rd16(m, 0x0E5D8u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* bpl */
    if (d1 & 0x8000u) {
        d1 = (uint16_t)-d1;
        f = (f & 0xFFFF0000u) | (uint16_t)~f;  /* not.w */
    }
    wr16(m, a4 + 4u, d1);
    wr8(m, a4, (uint8_t)((rd8(m, a4) & ~0x02u) | ((f & 1u) << 1))); /* bfins (a4){6:1} */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = f;
    r->a[7] += 4u;                             /* rts */
    return 0;
}
