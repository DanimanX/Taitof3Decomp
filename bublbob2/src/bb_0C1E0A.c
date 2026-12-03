/* ROM 0x0C1E0A: choose vertical climb/drop behavior (+0x63) relative to target *(+0x7C) Y. */
#include "bb_auto.h"

/* ROM 0x002160: read cell map[row * 0x24 + col] into caller stack word. */
static void h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;
    uint32_t map = rd32(m, sp + 0x0Cu);
    uint16_t off = (uint16_t)(rd16(m, sp + 0x12u) * 0x24u + rd16(m, sp + 0x14u));

    wr32(m, sp, r->d[0]);                      /* 0x002160 movem.l d0/a0,-(a7) */
    wr32(m, sp + 4u, r->a[0]);
    wr16(m, sp + 0x10u, rd8(m, map + (uint32_t)(int32_t)(int16_t)off)); /* 0x002164-0x00217C */
    r->a[7] += 4u;                             /* 0x002180-0x002184 */
}

static uint16_t probe_map(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row)
{
    uint16_t v;

    push_word(m, r, col);                      /* 0x0C1E3E */
    push_word(m, r, row);                      /* 0x0C1E40 */
    push_word(m, r, 0u);                       /* 0x0C1E42 */
    push_long(m, r, r->a[5] - 0x0AD8u);        /* 0x0C1E46 pea -$ad8(a5) */
    push_long(m, r, 0x000C1E50u);              /* 0x0C1E4A jsr $2160 */
    h_002160(m, r);
    v = rd16(m, r->a[7] + 4u);                 /* 0x0C1E50 move.w 4(a7),d0 */
    r->a[7] += 10u;                            /* 0x0C1E54 lea $a(a7),a7 */
    return v;
}

int Bb_0C1E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);
    uint16_t target_y = rd16(m, a0 + 0x0Au);
    uint16_t self_y = rd16(m, a6 + 0x0Au);

    r->a[0] = a0;                              /* 0x0C1E0A movea.l $7c(a6),a0 */
    r->d[0] = set_word(r->d[0], target_y);     /* 0x0C1E0E move.w $a(a0),d0 */
    if (target_y > self_y) {                   /* 0x0C1E12-0x0C1E16 cmp.w $a(a6),d0 ; bhi */
        uint8_t cnt;

        if ((rd8(m, a6 + 1u) & 4u) || (rd8(m, a6 + 1u) & 8u)) /* 0x0C1E7E-0x0C1E8C */
            wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) + 1u)); /* 0x0C1E8E */
        cnt = rd8(m, a6 + 0x62u);              /* 0x0C1E92-0x0C1E94 moveq #0,d0 ; move.b $62(a6),d0 */
        if ((int16_t)(uint16_t)cnt > 2) {      /* 0x0C1E98-0x0C1E9C cmpi.w #2,d0 ; ble */
            cnt = 2u;                          /* 0x0C1E9E moveq #2,d0 */
            wr8(m, a6 + 0x62u, 2u);            /* 0x0C1EA0 move.b #2,$62(a6) */
        }
        r->d[0] = (uint32_t)cnt;
        wr8(m, a6 + 0x63u, rd8(m, 0x000C1EAEu + cnt)); /* 0x0C1EA6 */
    } else if (target_y == self_y) {           /* 0x0C1E18 beq */
        wr8(m, a6 + 0x62u, 0u);                /* 0x0C1E72 */
        wr8(m, a6 + 0x63u, 0u);                /* 0x0C1E76 */
    } else {
        uint16_t d3, d4, d1 = 4u;

        wr8(m, a6 + 0x62u, 0u);                /* 0x0C1E1A clr.b $62(a6) */
        d3 = (uint16_t)(rd16(m, a6 + 6u) >> 3); /* 0x0C1E1E-0x0C1E22 */
        d3 = (rd8(m, a6 + 3u) & 1u) ? (uint16_t)(d3 - 3u) : (uint16_t)(d3 - 1u); /* 0x0C1E24-0x0C1E30 */
        d4 = (uint16_t)((self_y >> 3) - 2u);   /* 0x0C1E32-0x0C1E38 */
        r->d[3] = set_word(r->d[3], d3);
        r->d[4] = set_word(r->d[4], d4);
        r->d[1] = 4u;                          /* 0x0C1E3A moveq #4,d1 */
        r->d[2] = 0u;                          /* 0x0C1E3C moveq #0,d2 */
        for (;;) {
            uint16_t c = probe_map(m, r, d3, d4); /* 0x0C1E3E-0x0C1E50 */

            r->d[0] = set_word(r->d[0], c);
            if (c == 0u) {                     /* 0x0C1E58-0x0C1E5A tst.w d0 ; beq */
                wr8(m, a6 + 0x63u, 0u);        /* 0x0C1E6A */
                break;
            }
            d4 = (uint16_t)(d4 - 1u);          /* 0x0C1E5C subq.w #1,d4 */
            r->d[4] = set_word(r->d[4], d4);
            d1 = (uint16_t)(d1 - 1u);          /* 0x0C1E5E dbra d1,$c1e3e */
            r->d[1] = set_word(r->d[1], d1);
            if (d1 == 0xFFFFu) {
                wr8(m, a6 + 0x63u, 2u);        /* 0x0C1E62 */
                break;
            }
        }
    }
    r->a[7] += 4u;                             /* 0x0C1EAC / 0x0C1E7C / 0x0C1E70 / 0x0C1E68 rts */
    return 0;
}
