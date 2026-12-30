/* ROM 0x0AB164: Draw P2 label and 2P score when mode != 0x1A. */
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
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);       /* 0x0A9372..0x0A9376 */
    } else {                                        /* 0x0A937E..0x0A940C (no capture reaches it yet, not counted) */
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

/* ROM 0x0A9BF8: Draw null-terminated string at A1 starting at (D1.w, D2.w) with prio 0x126. */
static int pb_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9BF8 clr.w d0 */
    for (;;) {
        push_long(m, r, r->a[1]);                   /* 0x0A9BFA movem.l a1, -(a7) */
        r->a[7] -= 12u;                             /* 0x0A9BFE movem.l d0-d2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        uint8_t ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9C02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C06 beq.b $a9c5e */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        if (ch == 0x20u) {                          /* 0x0A9C08 (no capture reaches it yet, not counted) */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x000A9C20u);
            if (pb_0A9326(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);

            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if ((r->d[3] & 0xFFu) == 0x29u) {       /* 0x0A9C2A (no capture reaches it yet, not counted) */
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u));
            }
            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000A9C4Cu);
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u));
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* partial 0x0AB2D2: Draw 8-digit BCD score from (A2) at (D0.w, D1.w) with zero suppression. */
static int pb_0AB2D2(const f3mem_t *m, f3regs_t *r)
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
            wr8(m, 0x0041F7CAu, 1u);
            r->a[7] -= 8u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);

            int16_t d3w = (int16_t)(int8_t)nib;
            r->d[3] = set_word(r->d[3], (uint16_t)d3w);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, ret1_tbl[i]);
            if (pb_0A9326(m, r) < 0) return -1;

            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->a[7] -= 16u;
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
            push_long(m, r, ret2_tbl[i]);
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;

            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u));
    }

    r->a[7] += 4u;                                  /* 0x0AB594 rts */
    return 0;
}

/* ROM 0x0AB596: Draw trailing '0' digit sprite for score display and advance X by 8. */
static int pb_0AB596(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] &= 0xFFFF0000u;                         /* 0x0AB596 clr.w d3 */
    r->a[7] -= 8u;                                  /* 0x0AB598 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    int16_t d3w = (int16_t)(int8_t)(r->d[3] & 0xFFu); /* 0x0AB59C ext.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3w);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, 0x000AB5ACu);                   /* 0x0AB5A8 bsr.w $a9326 */
    if (pb_0A9326(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5AC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] -= 16u;                                 /* 0x0AB5B0 movem.l d0-d2/a0, -(a7) */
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
    push_long(m, r, 0x000AB5CCu);                   /* 0x0AB5C6 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5D0 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB5D4 addi.w #$8, d0 */
    r->a[7] += 4u;                                  /* 0x0AB5D8 rts */
    return 0;
}

int Pb_0AB164(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F772u) == 0x001Au) {          /* 0x0AB164..0x0AB16C */
        r->a[7] += 4u;                              /* 0x0AB19A rts */
        return 0;
    }

    r->d[1] = set_word(r->d[1], 0x00D8u);           /* 0x0AB170 move.w #$d8, d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB174 move.w #$0, d2 */
    r->a[1] = 0x000AB19Cu;                          /* 0x0AB178 lea.l $ab19c.l, a1 ("P2") */
    push_long(m, r, 0x000AB182u);                   /* 0x0AB17E bsr.w $a9bf8 */
    if (pb_0A9BF8(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], 0x00F0u);           /* 0x0AB182 move.w #$f0, d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);           /* 0x0AB186 move.w #$0, d1 */
    r->a[2] = 0x00413588u;                          /* 0x0AB18A..0x0AB190 lea $413510, a2; adda #$78, a2 */

    push_long(m, r, 0x000AB2CEu);                   /* 0x0AB196->0x0AB2CA bsr.w $ab2d2 */
    if (pb_0AB2D2(m, r) < 0) return -1;
    return pb_0AB596(m, r);                         /* 0x0AB2CE bra.w $ab596 */
}
