/* ROM 0x09F1C8: emit F3 sprites for a list of (tile, x, y) entries pointed to by *(A4+0x60) with depth scale A4+0x11. */
#include "gl_auto.h"

static uint32_t divs16(uint32_t dividend, uint16_t divisor)
{
    int16_t sdiv = (int16_t)divisor;
    int32_t num = (int32_t)dividend;
    int32_t q;
    int32_t rem;

    if (sdiv == 0) {
        return dividend;
    }
    q = num / (int32_t)sdiv;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)sdiv;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

int Gl_09F1C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1, a2, a3;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d6;
    uint16_t d2w, d5w, d7w;

    push_long(m, r, r->a[6]);                          /* 0x09F1C8 movem.l a6, -(a7) */

    a1 = rd32(m, a5 + 0x6204u) + 0x20u;                 /* 0x09F1CC..0x09F1D0 */
    a2 = 0x0002EE74u;                                   /* 0x09F1D4 lea.l $2ee74.l, a2 */
    d6 = rd32(m, a5 - 0x2968u);                         /* 0x09F1DA move.l -$2968(a5), d6 */
    d5w = rd16(m, a4 + 0x46u);                          /* 0x09F1DE move.w $46(a4), d5 */
    d2w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u);    /* 0x09F1E2..0x09F1E6 */
    a3 = rd32(m, a4 + 0x60u);                           /* 0x09F1EA movea.l $60(a4), a3 */
    d7w = rd16(m, a3);                                  /* 0x09F1EE move.w (a3)+, d7 */
    a3 += 2u;

    do {
        int32_t sx, sy;
        uint16_t d1w;

        if (a0 <= a1) {                                 /* 0x09F1F0..0x09F1F2 (no capture reaches it yet, not counted) */
            break;
        }
        a0 -= 8u;                                       /* 0x09F1F4 subq.l #$8, a0 */
        wr16(m, a0, d5w);                               /* 0x09F1F6 move.w d5, (a0) */

        sx = (int32_t)(int16_t)rd16(m, a3) << 8;        /* 0x09F1F8..0x09F1FC */
        a3 += 2u;
        d0 = divs16((uint32_t)sx - d6, d2w);            /* 0x09F1FE..0x09F200 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)(((uint16_t)d0 - 8u) & 0x0FFFu)); /* 0x09F202..0x09F208 */

        sy = (int32_t)(int16_t)rd16(m, a3) << 8;        /* 0x09F20A..0x09F20E */
        a3 += 2u;
        d0 = divs16((uint32_t)sy, d2w);                 /* 0x09F210 */
        d0 = set_word(d0, (uint16_t)(((uint16_t)d0 - 8u) & 0x0FFFu)); /* 0x09F212..0x09F214 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);                      /* 0x09F218 move.w d0, -(a0) */

        a0 -= 2u;
        wr16(m, a0, 0u);                                /* 0x09F21A clr.w -(a0) */

        d1 = (uint32_t)(rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d2w) >> 4); /* 0x09F21C..0x09F222 */
        d1w = rd16(m, 0x0009F23Cu + (uint32_t)(int16_t)d1 * 2u); /* 0x09F224 move.w $9f23c(pc, d1.w * 2), d1 */
        d1w = (uint16_t)(d1w + rd16(m, 0x000CA5E4u));   /* 0x09F22A add.w $ca5e4.l, d1 */
        d1 = set_word(d1, d1w);
        a0 -= 2u;
        wr16(m, a0, d1w);                               /* 0x09F230 move.w d1, -(a0) */

        d7w = (uint16_t)(d7w - 1u);                     /* 0x09F232 dbra d7, $9f1f0 */
    } while (d7w != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[7] += 4u;                                      /* 0x09F236 movem.l (a7)+, a6 */
    r->a[7] += 4u;                                      /* 0x09F23A rts */
    return 0;
}
