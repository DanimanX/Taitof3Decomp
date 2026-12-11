/* ROM 0x028200: award player 2 bonus score or chained multiplier popup */
#include "gl_auto.h"

int Gl_028200(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    wr16(m, a5 - 0x4732u,
         (uint16_t)(rd16(m, a5 - 0x4732u) +
                    (rd16(m, a5 - 0x336Au) == 0x0500u ? 3u : 2u))); /* 0x028200..0x02821C */

    if (rd16(m, a5 - 0x336Au) != 0x0500u) {        /* 0x028200 cmpi.w #$500,-$336a(a5) */
        r->d[1] = set_word(r->d[1], 0x8000u);      /* 0x02820C move.w #$8000,d1 */
        r->d[0] = 0x00001000u;                     /* 0x028210 move.l #$1000,d0 */
        return Gl_001F24(m, r);                    /* 0x028216 jmp $1f24.l */
    }

    /* 0x028220..0x028256 (no capture reaches it yet, not counted) */
    d0w = (uint16_t)((uint16_t)rd8(m, a5 - 0x331Au) + 1u);
    if (d0w > 9u) {
        d0w = 9u;
    }
    wr8(m, a5 - 0x331Au, (uint8_t)d0w);
    r->d[0] = rd32(m, 0x00028312u + (uint32_t)(int16_t)d0w * 4u);
    r->d[1] = set_word(r->d[1], 0x8000u);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00028246u);
    if (Gl_001F24(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = r->d[0];
    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    r->d[2] = 0u;
    r->d[4] = set_word(r->d[4], 0x8000u);
    return Gl_028990(m, r);
}
