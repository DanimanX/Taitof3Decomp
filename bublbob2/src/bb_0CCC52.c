/* ROM 0x0CCC52: boss phase-4 return check; if within 8px of (0xA0, 0x60),
 * reset animation to 0xCC2D8, pick direction from +0x68 velocity, and
 * reset +0x73 to 0; always integrate +0x68/+0x6C velocity into +6/+0xA. */
#include "bb_auto.h"

int Bb_0CCC52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t dx, dy;
    uint32_t vx, vy;

    dx = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u);     /* 0x0CCC52-0x0CCC56 */
    if (dx & 0x8000u)                                 /* 0x0CCC5A bpl */
        dx = (uint16_t)(-(int16_t)dx);                /* 0x0CCC5C neg.w d0 */
    r->d[0] = set_word(r->d[0], dx);
    if ((int16_t)dx <= 8) {                           /* 0x0CCC5E-0x0CCC62 bgt */
        dy = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x0060u); /* 0x0CCC64-0x0CCC68 */
        if (dy & 0x8000u)                             /* 0x0CCC6C bpl */
            dy = (uint16_t)(-(int16_t)dy);            /* 0x0CCC6E neg.w d0 */
        r->d[0] = set_word(r->d[0], dy);
        if ((int16_t)dy <= 8) {                       /* 0x0CCC70-0x0CCC74 bgt */
            wr32(m, a6 + 0x26u, 0x000CC2D8u);         /* 0x0CCC76 */
            wr32(m, a6 + 0x2Au, 0x000CC2D8u);         /* 0x0CCC7E */
            wr16(m, a6 + 0x2Eu, 0u);                  /* 0x0CCC86 */
            wr8(m, a6 + 0x62u, 0u);                   /* 0x0CCC8A */
            wr8(m, a6 + 0x71u, 1u);                   /* 0x0CCC90 */
            if ((int32_t)rd32(m, a6 + 0x68u) < 0) {   /* 0x0CCC96-0x0CCC9A bpl */
                wr8(m, a6 + 0x62u, 0x80u);            /* 0x0CCC9C */
                wr8(m, a6 + 0x71u, 0u);               /* 0x0CCCA2 */
            }
            wr8(m, a6 + 0x73u, 0u);                   /* 0x0CCCA6 */
        }
    }
    vx = rd32(m, a6 + 0x68u);                         /* 0x0CCCAA */
    vy = rd32(m, a6 + 0x6Cu);                         /* 0x0CCCAE */
    r->d[0] = vx;
    r->d[1] = vy;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);          /* 0x0CCCB2 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy);    /* 0x0CCCB6 */
    r->a[7] += 4u;                                    /* 0x0CCCBA rts */
    return 0;
}
