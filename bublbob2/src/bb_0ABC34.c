/* ROM 0x0ABC34: assign item A4 sprite/animation (0x0ABE70 if A3[d0*8] != 0 else
 * d2), play SFX 0x79 via 0x0F42E6 when unmuted, and set hit box 0x8A8A, timer
 * 0x708, state 0x12. */
#include "bb_auto.h"

/* ROM 0x0ABE70: attach animation script *(0x0AA418 + d2*4) to item A4 and step
 * it once via 0x0431AE. */
static void h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (int32_t)d2 * 4)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    r->a[7] -= 4u; wr32(m, r->a[7], a4);       /* 0x0ABE88 pea (a4) */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x0431AE */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
}

int Bb_0ABC34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = r->a[3];
    int16_t d0 = (int16_t)(uint16_t)r->d[0];

    if (rd16(m, a3 + (int32_t)d0 * 8) != 0u) { /* 0x0ABC34 tst.w (a3,d0.w*8) */
        push_long(m, r, 0x000ABC3Eu);          /* 0x0ABC3A bsr.w 0x0ABE70 */
        h_0ABE70(m, r);
    } else {
        wr16(m, a4 + 4u, (uint16_t)r->d[2]);   /* 0x0ABC40 */
    }
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0ABC44-0x0ABC56 (0x79 != 0x8B) */
        wr16(m, a5 - 0x32B4u, 0x0079u);        /* 0x0ABC66 */
        r->a[7] -= 2u; wr16(m, r->a[7], 0x0079u); /* 0x0ABC6C */
        push_long(m, r, 0x000ABC76u);          /* 0x0ABC70 jsr 0x0F42E6 */
        Bb_0F42E6(m, r);
        r->a[7] += 2u;                         /* 0x0ABC76 */
    }
    wr16(m, a4 + 0x18u, 0x8A8Au);              /* 0x0ABC78 */
    wr16(m, a4 + 0x26u, 0x0708u);              /* 0x0ABC7E */
    wr8(m, a4 + 0x24u, 0x12u);                 /* 0x0ABC84 */
    r->a[7] += 4u;                             /* 0x0ABC8A rts */
    return 0;
}
