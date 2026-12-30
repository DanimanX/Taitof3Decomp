/* partial 0x0AB2D2: Draw 8-digit BCD score from (A2) at X=D0.w, Y=D1.w with leading-zero suppression. */
#include "pb_auto.h"

/* ROM 0x0A9326: Map ASCII character D0.b and font bank D1.b to glyph sprite pointer A1. */
static int pb_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A (no capture reaches it yet, not counted) */
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    int16_t d1w = (int16_t)(int8_t)d1b;             /* 0x0A932E ext.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    uint32_t a1 = rd32(m, 0x000A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */

    if (d1b == 3u) {                                /* 0x0A9338 (no capture reaches it yet, not counted) */
        if ((uint8_t)(d0b - 0x30u) >= 10u) {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d0b - 0x30u);
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0b -= 0x30u;
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A935C */
        d0b -= 0x30u;                               /* 0x0A935E */
    } else {                                        /* 0x0A9366..0x0A940C (no capture reaches it yet, not counted) */
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    int16_t d0w = (int16_t)(int8_t)d0b;             /* 0x0A9404 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

int Pb_0AB2D2(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret1_tbl[8] = {
        0x000AB2FAu, 0x000AB352u, 0x000AB3AAu, 0x000AB404u,
        0x000AB45Cu, 0x000AB4B6u, 0x000AB50Eu, 0x000AB568u
    };
    static const uint32_t ret2_tbl[8] = {
        0x000AB31Au, 0x000AB372u, 0x000AB3CAu, 0x000AB424u,
        0x000AB47Cu, 0x000AB4D6u, 0x000AB52Eu, 0x000AB588u
    };

    uint32_t a2 = r->a[2];
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB2D2 clr.b $41f7ca.l */

    for (int i = 0; i < 8; i++) {
        uint8_t byte = rd8(m, a2 + (uint32_t)(i >> 1));
        uint8_t nib = (i & 1) ? (byte & 0x0Fu) : (byte >> 4);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;

        if (nib != 0u || (i > 0 && rd8(m, 0x0041F7CAu) != 0u)) {
            wr8(m, 0x0041F7CAu, 1u);                /* move.b #$1, $41f7ca.l */
            r->a[7] -= 8u;                          /* movem.l d0-d1, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);

            int16_t d3w = (int16_t)(int8_t)nib;     /* ext.w d3 */
            r->d[3] = set_word(r->d[3], (uint16_t)d3w);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
            r->d[1] &= 0xFFFFFF00u;                 /* move.b #$0, d1 */
            push_long(m, r, ret1_tbl[i]);           /* bsr.w $a9326 */
            if (pb_0A9326(m, r) < 0) return -1;

            r->d[0] = rd32(m, r->a[7] + 0u);        /* movem.l (a7)+, d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->a[7] -= 16u;                         /* movem.l d0-d2/a0, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->a[0]);

            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
            push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, ret2_tbl[i]);           /* jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* lea.l $e(a7), a7 */

            r->d[0] = rd32(m, r->a[7] + 0u);        /* movem.l (a7)+, d0-d2/a0 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* addi.w #$8, d0 */
    }

    r->a[7] += 4u;                                  /* 0x0AB594 rts */
    return 0;
}
