/* ROM 0x02825C: award player 1 bonus score or chained multiplier popup */
#include "gl_auto.h"

int Gl_02825C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (rd16(m, a5 - 0x3452u) != 3u) {             /* 0x02825C cmpi.w #$3,-$3452(a5) */
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x028264 */
        r->d[1] = set_word(r->d[1], 0x4000u);      /* 0x028268 move.w #$4000,d1 */
        r->d[0] = 0x00001000u;                     /* 0x02826C move.l #$1000,d0 */
        return Gl_001F24(m, r);                    /* 0x028272 jmp $1f24.l */
    }

    /* 0x028278..0x0282B0 (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 3u));
    d0w = (uint16_t)((uint16_t)rd8(m, a5 - 0x3419u) + 1u);
    if (d0w > 9u) {
        d0w = 9u;
    }
    wr8(m, a5 - 0x3419u, (uint8_t)d0w);
    r->d[0] = rd32(m, 0x00028312u + (uint32_t)(int16_t)d0w * 4u);
    r->d[1] = set_word(r->d[1], 0x4000u);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000282A2u);
    if (Gl_001F24(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = r->d[0];
    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    r->d[2] = 0u;
    r->d[4] = 0u;
    return Gl_028990(m, r);
}
