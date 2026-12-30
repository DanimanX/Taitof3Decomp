/* ROM 0x0A2D2C: tick high-score display/entry via 0x0B650C when mode != 2, or transition to state 0x17 via 0x0A3122 and Pb_0A1AB6. */
#include "pb_auto.h"

/* partial 0x0A9326: map ASCII character D0.b and font style D1.b to sprite data pointer A1. */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)r->d[0];
    uint8_t d1b = (uint8_t)r->d[1];
    uint32_t a1;

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A cmpi.b #$5,d1 ; bcc.w $a940c */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C lea.l $17e24.l,a1 */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)d1b); /* 0x0A932E ext.w d1 */
    a1 = rd32(m, 0x000A9414u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u); /* 0x0A9330 */

    if (d1b == 3u) {
        if (d0b < 0x30u || d0b >= 0x3Au) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0b = (uint8_t)(d0b - 0x30u);
    } else if (d0b >= 0x30u && d0b < 0x3Au) {
        d0b = (uint8_t)(d0b - 0x30u);
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {
        d0b = (uint8_t)((uint8_t)(d0b - 0x41u) + 0x0Au);
    } else if (d0b == 0x2Eu) {
        d0b = 0x25u;
    } else if (d0b == 0x2Cu) {
        d0b = 0x24u;
    } else if (d0b == 0x26u) {
        d0b = 0x26u;
    } else if (d0b == 0x3Cu && d1b != 0u) {
        d0b = 0x27u;
    } else if (d0b == 0x27u && d1b == 0u) {
        d0b = 0x27u;
    } else if (d0b == 0x22u) {
        d0b = 0x27u;
    } else if (d0b == 0x2Du) {
        d0b = 0x2Au;
    } else if (d0b == 0x28u) {
        d0b = 0x28u;
    } else if (d0b == 0x29u) {
        d0b = 0x29u;
    } else {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)d0b); /* 0x0A9404 ext.w d0 */
    r->a[1] = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

/* partial 0x0A9BF8: draw small NUL-terminated ASCII string A1 at (D1.w, D2.w). */
static int sub_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9BF8 clr.w d0 */
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);                   /* 0x0A9BFA movem.l a1,-(a7) */
        r->a[7] -= 12u;                             /* 0x0A9BFE movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A9C02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9C66 rts */
            return 0;
        }
        if (ch == 0x20u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            uint8_t d3b;
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C14 move.b #$0,d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C18 movem.l d0,-(a7) */
            push_long(m, r, 0x000A9C20u);           /* 0x0A9C1C bsr.w $a9326 */
            rc = sub_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            d3b = (uint8_t)r->d[0];
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            if (d3b == 0x29u) {
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u));
            }
            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, (uint16_t)r->d[2]);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000A9C4Cu);           /* 0x0A9C46 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* partial 0x0A9D4E: draw medium (style 1) NUL-terminated ASCII string A1 at (D1.w, D2.w). */
static int sub_0A9D4E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9D4E clr.w d0 */
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        if (ch == 0x20u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 1u;
            push_long(m, r, 0x000A9D72u);
            rc = sub_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, (uint16_t)r->d[2]);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000A9D8Eu);
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* partial 0x0A9DAA: draw large (style 2) NUL-terminated ASCII string A1 at (D1.w, D2.w). */
static int sub_0A9DAA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        if (ch == 0x20u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
            push_long(m, r, 0x000A9DCEu);
            rc = sub_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            push_word(m, r, 0u);
            push_word(m, r, 0x0130u);
            push_word(m, r, (uint16_t)r->d[2]);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000A9DEAu);
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* partial 0x0AB2CA: draw 8-digit BCD score at A2 at (D0.w, D1.w) followed by a trailing '0'. */
static int sub_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    int i, rc;

    push_long(m, r, 0x000AB2CEu);
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB2D2 clr.b $41f7ca.l */
    for (i = 0; i < 8; i++) {
        uint8_t byte = rd8(m, r->a[2] + (uint32_t)(i >> 1));
        uint8_t nib = ((i & 1) == 0) ? (uint8_t)(byte >> 4) : (uint8_t)(byte & 0x0Fu);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;
        if (nib != 0u || (i != 0 && rd8(m, 0x0041F7CAu) != 0u)) {
            wr8(m, 0x0041F7CAu, 1u);
            r->a[7] -= 8u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)nib);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]);
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, 0x000AB2FAu + (uint32_t)i * 0x58u);
            rc = sub_0A9326(m, r);
            if (rc < 0) return rc;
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
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000AB31Au + (uint32_t)i * 0x58u);
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u));
    }
    r->a[7] += 4u;                                  /* 0x0AB594 rts */

    r->d[3] &= 0xFFFF0000u;                         /* 0x0AB596 clr.w d3 */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[3] = set_word(r->d[3], 0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, 0x000AB5ACu);
    rc = sub_0A9326(m, r);
    if (rc < 0) return rc;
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
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AB5CCu);
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u));
    r->a[7] += 4u;                                  /* 0x0AB5D8 rts */
    return 0;
}

/* partial 0x0B662E: render full high-score ranking table (mode 1 or 2/3). */
static int sub_0B662E_or_0B6644(const f3mem_t *m, f3regs_t *r, int is_1p)
{
    uint16_t d0w;
    uint32_t a2;
    int rc;

    if (is_1p) {
        wr16(m, 0x0041F76Cu, 1u);
        r->a[0] = 0x0041EFF0u;
        r->a[2] = 0x000B6A92u;
    } else {
        wr16(m, 0x0041F76Cu, 3u);
        r->a[0] = 0x0041F040u;
        r->a[2] = 0x000B6AEAu;
    }
    r->d[0] &= 0xFFFF0000u;

    for (d0w = 0u; d0w < 0x16u; d0w++) {
        uint32_t a1;
        uint8_t style;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[2]);
        a1 = rd32(m, r->a[2] + (uint32_t)(int32_t)(int16_t)d0w * 4u);
        r->d[1] = set_word(r->d[1], rd16(m, a1));
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, 0x0041F816u)));
        style = rd8(m, a1 + 4u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | style;
        r->a[1] = a1 + 5u;
        if (style == 0u) {
            push_long(m, r, 0x000B6688u);
            rc = sub_0A9BF8(m, r);
        } else if (style == 1u) {
            push_long(m, r, 0x000B6690u);
            rc = sub_0A9D4E(m, r);
        } else {
            push_long(m, r, 0x000B6680u);
            rc = sub_0A9DAA(m, r);
        }
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[0] = set_word(r->d[0], (uint16_t)(d0w + 1u));
    }

    a2 = 0x000B6C08u;
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], 4u);
    wr8(m, 0x0041F871u, 1u);

    for (;;) {
        uint8_t round_val;
        uint32_t char_spr;
        uint16_t char_pal, x, y, blink;
        int c;

        push_long(m, r, r->d[0]);
        round_val = rd8(m, r->a[0] + 4u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | round_val;
        if ((rd16(m, 0x0041F76Cu) == 1u && round_val >= 0x1Fu) ||
            (rd16(m, 0x0041F76Cu) != 1u && round_val >= 0x0Bu)) {
            uint16_t rx = (uint16_t)(rd16(m, a2) - 0x10u);
            uint16_t ry = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u));
            int k;
            r->d[1] = set_word(r->d[1], rx);
            r->d[2] = set_word(r->d[2], ry);
            for (k = 0; k < 3; k++) {
                uint32_t spr = (k == 0) ? 0x00015402u : 0x00015470u;
                uint32_t ret = (k == 0) ? 0x000B6704u : (k == 1) ? 0x000B672Au : 0x000B6750u;
                r->a[1] = spr;
                push_word(m, r, 0u);
                push_word(m, r, 0x0130u);
                push_word(m, r, ry);
                push_word(m, r, rx);
                push_word(m, r, 0u);
                push_long(m, r, spr);
                push_long(m, r, ret);
                rc = Pb_002A70(m, r);
                if (rc < 0) return rc;
                r->a[7] += 14u;
                if (k < 2) {
                    rx = (uint16_t)(rx + 0x10u);
                    r->d[1] = set_word(r->d[1], rx);
                }
            }
            goto char_portrait;
        }
        r->d[3] &= 0xFFFF0000u;
        while (round_val >= 10u) {
            round_val = (uint8_t)(round_val - 10u);
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u));
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | round_val;
        r->d[1] = set_word(r->d[1], rd16(m, a2));
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u)));
        if ((uint16_t)r->d[3] != 0u) {
            r->a[7] -= 12u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x30u);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
            push_long(m, r, 0x000B67EEu);
            rc = sub_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            push_word(m, r, 0u);
            push_word(m, r, 0x0130u);
            push_word(m, r, (uint16_t)r->d[2]);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000B680Au);
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(round_val + 0x30u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
        push_long(m, r, 0x000B6824u);
        rc = sub_0A9326(m, r);
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_word(m, r, 0u);
        push_word(m, r, 0x0130u);
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000B6840u);
        rc = Pb_002A70(m, r);
        if (rc < 0) return rc;
        r->a[7] += 14u;

    char_portrait:
        r->d[0] = 0u;
        {
            uint8_t ch_idx = rd8(m, r->a[0] + 8u);
            r->d[0] = ch_idx;
            char_pal = rd16(m, 0x000B6A82u + (uint32_t)ch_idx * 2u);
            r->d[2] = set_word(r->d[2], char_pal);
            char_spr = rd32(m, 0x000B6A62u + (uint32_t)ch_idx * 4u);
            r->a[1] = char_spr;
        }
        x = rd16(m, a2 + 4u);
        y = rd16(m, a2 + 6u);
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], y);
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        push_word(m, r, 0u);
        push_word(m, r, 0x0166u);
        push_word(m, r, (uint16_t)(y - 8u + rd16(m, 0x0041F816u)));
        push_word(m, r, (uint16_t)(x - 8u));
        push_word(m, r, 0u);
        push_long(m, r, 0x0001F06Au);
        push_long(m, r, 0x000B6894u);
        rc = Pb_002A70(m, r);
        if (rc < 0) return rc;
        r->a[7] += 14u;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F816u)));
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000B68B8u);
        rc = Pb_002A70(m, r);
        if (rc < 0) return rc;
        r->a[7] += 14u;

        push_long(m, r, r->a[2]);
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 8u));
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a2 + 0x0Au) + rd16(m, 0x0041F816u)));
        r->a[2] = r->a[0];
        push_long(m, r, 0x000B68D6u);
        rc = sub_0AB2CA(m, r);
        if (rc < 0) return rc;
        a2 = rd32(m, r->a[7]);
        r->a[2] = a2;
        r->a[7] += 4u;

        r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu));
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F816u)));
        r->d[3] &= 0xFFFF0000u;
        blink = 0u;
        if (!(rd16(m, 0x0041F772u) == 0x0Bu && rd16(m, 0x0041F774u) == 1u &&
              rd8(m, 0x0041F871u) == rd8(m, 0x0041F870u)) &&
            rd8(m, r->a[0] + 5u) == 0x4Eu && rd8(m, r->a[0] + 6u) == 0x41u &&
            rd8(m, r->a[0] + 7u) == 0x4Bu) {
            blink = 1u;
        }
        r->d[3] = set_word(r->d[3], blink);

        for (c = 0; c < 3; c++) {
            uint8_t ch = rd8(m, r->a[0] + 5u + (uint32_t)c);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
            if (ch != 0u && ch != 0x20u) {
                uint32_t ret1 = 0x000B6942u + (uint32_t)c * 0x60u;
                uint32_t ret2 = (blink == 0u) ? (0x000B6962u + (uint32_t)c * 0x60u)
                                              : (0x000B6980u + (uint32_t)c * 0x60u);
                r->a[7] -= 16u;
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                wr32(m, r->a[7] + 12u, r->d[3]);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, ret1);
                rc = sub_0A9326(m, r);
                if (rc < 0) return rc;
                r->d[0] = rd32(m, r->a[7] + 0u);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                push_word(m, r, 0u);
                push_word(m, r, (blink == 0u) ? 0x0130u : 0x012Eu);
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[1]);
                push_word(m, r, 0u);
                push_long(m, r, r->a[1]);
                push_long(m, r, ret2);
                rc = Pb_002A70(m, r);
                if (rc < 0) return rc;
                r->a[7] += 14u;
            }
            if (c < 2) {
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
            }
        }

        d0w = (uint16_t)rd32(m, r->a[7]);
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, 0x0041F871u, (uint8_t)(rd8(m, 0x0041F871u) + 1u));
        r->a[0] += 0x10u;
        a2 += 0x10u;
        r->a[2] = a2;
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[7] += 4u;                                  /* 0x0B6A60 rts */
    return 0;
}

/* partial 0x0B6D6E: draw remaining seconds (up to 20) for high-score name entry. */
static int sub_0B6D6E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t rem, sec, tens;
    int rc;

    rem = (uint16_t)(0x04B0u - rd16(m, 0x0041F7FCu));
    if (0x04B0u < rd16(m, 0x0041F7FCu)) {
        rem = 0u;
    }
    sec = 0u;
    while (rem >= 0x3Cu) {
        rem -= 0x3Cu;
        sec++;
    }
    if (sec >= 0x14u) {
        sec = 0x14u;
    }
    tens = 0u;
    while (sec >= 0x0Au) {
        sec -= 0x0Au;
        tens++;
    }

    r->d[0] = set_word(r->d[0], tens);
    r->d[1] = set_word(r->d[1], sec);
    push_long(m, r, r->d[1]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(tens + 0x30u);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, 0x000B6DBCu);
    rc = sub_0A9326(m, r);
    if (rc < 0) return rc;

    push_word(m, r, 0u);
    push_word(m, r, 0x0126u);
    push_word(m, r, 8u);
    push_word(m, r, 0x0120u);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000B6DD8u);
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;

    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] + 0x30u);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, 0x000B6DF0u);
    rc = sub_0A9326(m, r);
    if (rc < 0) return rc;

    push_word(m, r, 0u);
    push_word(m, r, 0x0126u);
    push_word(m, r, 8u);
    push_word(m, r, 0x0128u);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000B6E0Cu);
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;                                  /* 0x0B6E10 rts */
    return 0;
}

/* partial 0x0B6F9C: write selected alphabet character (0x41F86E) into current name slot of A1. */
static int sub_0B6F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t slot = (uint16_t)(rd8(m, 0x0041F870u) - 1u);
    uint16_t pos = rd8(m, 0x0041F86Fu);
    uint8_t idx = rd8(m, 0x0041F86Eu);
    uint8_t ch;

    push_long(m, r, a1);
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(slot << 4);
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(pos + 5u);
    ch = rd8(m, 0x000B6F2Eu + idx);
    r->d[0] = ch;
    wr8(m, a1, ch);
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B6E12: process directional/button input for name entry on table A1. */
static int sub_0B6E12(const f3mem_t *m, f3regs_t *r)
{
    uint8_t dpad, btns;
    int rc;

    if (rd8(m, 0x0041F85Eu) == 1u) {
        btns = rd8(m, 0x00407955u);
        dpad = rd8(m, 0x00407954u);
    } else {
        btns = rd8(m, 0x00407959u);
        dpad = rd8(m, 0x00407958u);
    }
    wr8(m, 0x0041F832u, btns);
    wr8(m, 0x0041F831u, dpad);

    if ((btns & 0x10u) != 0u) {
        /* 0x0B6FEC (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((btns & 0x08u) != 0u) {
        uint8_t c = (uint8_t)(rd8(m, 0x0041F86Eu) + 1u);
        wr8(m, 0x0041F86Eu, (c >= 0x26u) ? 0u : c);
    } else if ((btns & 0x04u) != 0u) {
        uint8_t c = rd8(m, 0x0041F86Eu);
        wr8(m, 0x0041F86Eu, (c == 0u) ? 0x25u : (uint8_t)(c - 1u));
    }

    if ((dpad & 0x08u) != 0u) {
        uint8_t hold = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);
        if (hold >= 0x1Eu) {
            hold = 0x1Eu;
            if ((rd8(m, 0x0041F84Cu) & 1u) == 0u) {
                uint8_t c = (uint8_t)(rd8(m, 0x0041F86Eu) + 1u);
                wr8(m, 0x0041F86Eu, (c >= 0x26u) ? 0u : c);
            }
        }
        wr8(m, 0x0041F87Du, hold);
    } else if ((dpad & 0x04u) != 0u) {
        uint8_t hold = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);
        if (hold >= 0x1Eu) {
            hold = 0x1Eu;
            if ((rd8(m, 0x0041F84Cu) & 1u) == 0u) {
                uint8_t c = rd8(m, 0x0041F86Eu);
                wr8(m, 0x0041F86Eu, (c == 0u) ? 0x25u : (uint8_t)(c - 1u));
            }
        }
        wr8(m, 0x0041F87Du, hold);
    } else {
        wr8(m, 0x0041F87Du, 0u);
    }

    push_long(m, r, 0x000B6EB4u);
    rc = sub_0B6F9C(m, r);
    if (rc < 0) return rc;
    r->d[0] &= 0xFFFF0000u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B7094: draw underline cursor sprite beneath the active name character. */
static int sub_0B7094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000B6C08u;
    uint16_t slot = (uint16_t)(rd8(m, 0x0041F870u) - 1u);
    uint16_t pos = rd8(m, 0x0041F86Fu);
    uint16_t x, y;
    int rc;

    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(slot << 4);
    r->a[1] = a1;
    x = (uint16_t)(rd16(m, a1 + 0x0Cu) + (pos << 4));
    y = (uint16_t)(rd16(m, a1 + 0x0Eu) + 0x1Du);
    r->d[0] = x;
    r->d[2] = pos << 4;
    r->d[1] = set_word(r->d[1], y);

    push_word(m, r, 0u);
    push_word(m, r, 0x0128u);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0u);
    push_long(m, r, 0x000183A2u);
    push_long(m, r, 0x000B70DEu);
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B650C: dispatch high-score name entry state 0x41F774; returns D0.w != 0 when finished. */
static int sub_0B650C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F774u);             /* 0x0B650C move.w $41f774.l,d0 */
    uint32_t target = rd32(m, 0x000B651Cu + (uint32_t)(int32_t)(int16_t)st * 4u); /* 0x0B6512 */
    int rc;

    r->d[0] = set_word(r->d[0], st);
    r->a[0] = target;                               /* 0x0B651A jmp (a0) */

    if (target == 0x000B65A4u) {                    /* 0x0B65A4 */
        r->a[1] = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u;
        push_long(m, r, 0x000B65BEu);               /* 0x0B65BA bsr.w $b6e12 */
        rc = sub_0B6E12(m, r);
        if (rc < 0) return rc;
        if ((uint16_t)r->d[0] != 0u) {
            /* 0x0B65DC (no capture reaches it yet, not counted) */
            return -1;
        }
        push_long(m, r, 0x000B65C6u);               /* 0x0B65C2 bsr.w $b7094 */
        rc = sub_0B7094(m, r);
        if (rc < 0) return rc;
        push_long(m, r, 0x000B65CAu);               /* 0x0B65C6 bsr.w $b6d6e */
        rc = sub_0B6D6E(m, r);
        if (rc < 0) return rc;
        wr16(m, 0x0041F7FCu, (uint16_t)(rd16(m, 0x0041F7FCu) + 1u));
        if (rd16(m, 0x0041F7FCu) >= 0x04B0u) {
            /* 0x0B65DC (no capture reaches it yet, not counted) */
            return -1;
        }
    } else if (target == 0x000B658Au) {             /* 0x0B658A */
        uint16_t t = (uint16_t)(rd16(m, 0x0041F7FCu) + 1u);
        wr16(m, 0x0041F7FCu, t);
        if (t >= 0x003Cu) {
            wr16(m, 0x0041F7FCu, 0u);
            wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u));
        }
    } else {
        /* 0x0B652C / 0x0B660E (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] &= 0xFFFF0000u;                         /* 0x0B65EE clr.w d0 */
    push_long(m, r, r->d[0]);                       /* 0x0B65F0 movem.l d0,-(a7) */
    if (rd16(m, 0x0041F76Cu) == 1u) {
        push_long(m, r, 0x000B6608u);
        rc = sub_0B662E_or_0B6644(m, r, 1);
    } else {
        push_long(m, r, 0x000B6608u);
        rc = sub_0B662E_or_0B6644(m, r, 0);
    }
    if (rc < 0) return rc;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B660C rts */
    return 0;
}

int Pb_0A2D2C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd16(m, 0x0041F76Cu) != 2u) {               /* 0x0A2D2C..0x0A2D34 cmpi.w #$2, $41f76c.l ; beq.b $a2d40 */
        push_long(m, r, 0x000A2D3Cu);               /* 0x0A2D36 jsr $b650c.l */
        rc = sub_0B650C(m, r);
        if (rc < 0) {
            return rc;
        }
        if ((uint16_t)r->d[0] == 0u) {              /* 0x0A2D3C..0x0A2D3E tst.w d0 ; beq.b $a2d5c */
            r->a[7] += 4u;                          /* 0x0A2D5C rts */
            return 0;
        }
    }

    /* 0x0A2D40..0x0A2D58 (no capture reaches it yet, not counted) */
    wr16(m, 0x0041F774u, 0u);                       /* 0x0A2D40 clr.w $41f774.l */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A2D46 clr.w $41f7da.l */
    wr16(m, 0x0041F772u, 0x0017u);                  /* 0x0A2D4C move.w #$17, $41f772.l */
    return -1;                                      /* 0x0A2D54..0x0A2D58 bsr.w $a3122 ; bra.w $a1ab6 */
}
