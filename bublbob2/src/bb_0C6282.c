/* ROM 0x0C6282: move the projectile down and dampen its horizontal drift until impact.
 * Stack fix: d0/d1 hold the step and friction the ROM leaves there, so 0x0431AE's
 * movem.l save shows them; track them in r->d[0]/r->d[1]. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C6282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0103u); /* 0x0C6282 */
    uint32_t effect = r->a[6];

    uint8_t flags = rd8(m, effect + 1u);
    if (flags & 1u) { /* 0x0C6286–0x0C628C */
        wr8(m, effect + 0x26u, 0u); /* 0x0C628E */
        wr32(m, r->a[4], 0x0C614Au); /* 0x0C6292–0x0C6298 */
    } else {
        uint32_t step = rd32(m, effect + 0x2Cu); /* 0x0C629A */
        if (step >> 31) /* 0x0C629E–0x0C62A2 */
            step = 0u - step;
        r->d[0] = step; /* 0x0C629A–0x0C62A2: d0 = |effect+0x2C| (visible in 0x0431AE's save) */
        wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + step); /* 0x0C62A4 */
        if (flags & 2u) { /* 0x0C62A8–0x0C62AE */
            wr32(m, effect + 0x38u, 0x0C33D0u); /* 0x0C62B0 */
            wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C62B8 */
            wr16(m, effect + 0x3Cu, 0u); /* 0x0C62BE */
            wr32(m, r->a[4], 0x0C6308u); /* 0x0C62C2–0x0C62C8 */
        } else {
            uint32_t drift = rd32(m, effect + 0x28u);
            uint32_t friction = (drift >> 31) ? 0xFFFFF000u : 0x1000u; /* 0x0C62CA–0x0C62D6 */
            r->d[1] = friction; /* 0x0C62CA–0x0C62D6 move.l #$1000,d1 ; neg.l d1 */
            uint8_t frames = (uint8_t)(rd8(m, effect + 0x23u) - 1u);
            wr8(m, effect + 0x23u, frames); /* 0x0C62D8 */
            if (!(frames & 0x80u)) { /* 0x0C62DC */
                r->d[0] = (drift >> 1) | (drift & 0x80000000u); /* 0x0C62DE–0x0C62E2 move.l d0 ; asr.l #1 */
                wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C62DE–0x0C62E4 */
                wr32(m, effect + 0x28u, drift - friction); /* 0x0C62E8 */
            }
        }
        animate(m, r, 0x0C62F4u); /* 0x0C62EC–0x0C62F4 */
    }
    if ((int16_t)rd16(m, effect + 0xAu) >= 0x100) /* 0x0C62F8–0x0C6300 */
        wr32(m, effect, 0u);
    /* 0x0C6302 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;
    return 0;
}
