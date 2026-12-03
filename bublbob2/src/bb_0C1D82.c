/* ROM 0x0C1D82: update airborne boss/enemy movement: probe ceiling/target via 0x0C1E0A, step X via 0x0C1DC4 + 0x0C1DD4/0x0C1DF0, and set jump velocity via 0x0C1EB2. */
#include "bb_auto.h"

/* ROM 0x002160: read cell map[row * 0x24 + col] into caller stack word. */
static void h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;
    uint32_t map = rd32(m, sp + 0x0Cu);
    uint16_t off = (uint16_t)(rd16(m, sp + 0x12u) * 0x24u + rd16(m, sp + 0x14u));

    wr32(m, sp, r->d[0]);                      /* 0x002160 movem.l d0/a0,-(a7) */
    wr32(m, sp + 4u, r->a[0]);
    wr16(m, sp + 0x10u, rd8(m, map + (uint32_t)(int32_t)(int16_t)off));
    r->a[7] += 4u;
}

/* ROM 0x0C1E0A: choose vertical climb/drop behavior (+0x63) relative to target *(+0x7C) Y. */
static void h_0C1E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);
    uint16_t target_y = rd16(m, a0 + 0x0Au);
    uint16_t self_y = rd16(m, a6 + 0x0Au);

    r->a[0] = a0;                              /* 0x0C1E0A */
    r->d[0] = set_word(r->d[0], target_y);     /* 0x0C1E0E */
    if (target_y > self_y) {                   /* 0x0C1E12-0x0C1E16 */
        uint8_t cnt;

        if ((rd8(m, a6 + 1u) & 4u) || (rd8(m, a6 + 1u) & 8u)) /* 0x0C1E7E-0x0C1E8C */
            wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) + 1u));
        cnt = rd8(m, a6 + 0x62u);              /* 0x0C1E92-0x0C1E94 */
        if ((int16_t)(uint16_t)cnt > 2) {      /* 0x0C1E98-0x0C1E9C */
            cnt = 2u;
            wr8(m, a6 + 0x62u, 2u);
        }
        r->d[0] = (uint32_t)cnt;
        wr8(m, a6 + 0x63u, rd8(m, 0x000C1EAEu + cnt)); /* 0x0C1EA6 */
    } else if (target_y == self_y) {           /* 0x0C1E18 */
        wr8(m, a6 + 0x62u, 0u);
        wr8(m, a6 + 0x63u, 0u);
    } else {
        uint16_t d3, d4, d1 = 4u;

        wr8(m, a6 + 0x62u, 0u);                /* 0x0C1E1A */
        d3 = (uint16_t)(rd16(m, a6 + 6u) >> 3);
        d3 = (rd8(m, a6 + 3u) & 1u) ? (uint16_t)(d3 - 3u) : (uint16_t)(d3 - 1u);
        d4 = (uint16_t)((self_y >> 3) - 2u);
        r->d[3] = set_word(r->d[3], d3);
        r->d[4] = set_word(r->d[4], d4);
        r->d[1] = 4u;
        r->d[2] = 0u;
        for (;;) {
            uint16_t c;

            push_word(m, r, d3);               /* 0x0C1E3E */
            push_word(m, r, d4);               /* 0x0C1E40 */
            push_word(m, r, 0u);               /* 0x0C1E42 */
            push_long(m, r, r->a[5] - 0x0AD8u); /* 0x0C1E46 */
            push_long(m, r, 0x000C1E50u);      /* 0x0C1E4A */
            h_002160(m, r);
            c = rd16(m, r->a[7] + 4u);         /* 0x0C1E50 */
            r->a[7] += 10u;                    /* 0x0C1E54 */
            r->d[0] = set_word(r->d[0], c);
            if (c == 0u) {                     /* 0x0C1E58-0x0C1E5A */
                wr8(m, a6 + 0x63u, 0u);        /* 0x0C1E6A */
                break;
            }
            d4 = (uint16_t)(d4 - 1u);
            r->d[4] = set_word(r->d[4], d4);
            d1 = (uint16_t)(d1 - 1u);
            r->d[1] = set_word(r->d[1], d1);
            if (d1 == 0xFFFFu) {               /* 0x0C1E5E */
                wr8(m, a6 + 0x63u, 2u);        /* 0x0C1E62 */
                break;
            }
        }
    }
    r->a[7] += 4u;                             /* rts */
}

/* ROM 0x0C1DC4: load half horizontal speed D5 from table 0x01BCE0[+0x4C]. */
static void h_0C1DC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = rd16(m, a6 + 0x4Cu);         /* 0x0C1DC4 move.w $4c(a6),d0 */

    r->d[0] = set_word(r->d[0], d0);
    r->d[5] = (uint32_t)((int32_t)rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)d0 * 4u) >> 1); /* 0x0C1DC8-0x0C1DD0 */
    r->a[7] += 4u;                             /* 0x0C1DD2 rts */
}

/* ROM 0x0C1DD4: step right by D5 (+6) and clear bit 0 of +3, or flip +0x60 = 1 on right wall. */
static void h_0C1DD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 4u) {                /* 0x0C1DD4 */
        wr8(m, a6 + 0x60u, 1u);                /* 0x0C1DDC */
    } else {
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0C1DE4 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0C1DE8 */
    }
    r->a[7] += 4u;                             /* 0x0C1DEE rts */
}

/* ROM 0x0C1DF0 (internal): step left by D5 (+6) and set bit 0 of +3, or flip +0x60 = 0 on left wall. */
static void h_0C1DF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 8u) {                /* 0x0C1DF0 */
        wr8(m, a6 + 0x60u, 0u);                /* 0x0C1DF8 */
    } else {
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0C1DFE */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0C1E02 */
    }
    r->a[7] += 4u;                             /* 0x0C1E08 rts */
}

/* ROM 0x01C1A6: initialize vertical movement state (velocity SP+4, direction SP+8, object SP+10). */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 10u);
    uint16_t dir = rd16(m, sp + 8u);

    push_movem(m, r, 0x4001u);                 /* 0x01C1A6 */
    r->a[6] = enemy;                           /* 0x01C1AA */
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));  /* 0x01C1B4 */
    push_long(m, r, enemy);                    /* 0x01C1BA */
    push_word(m, r, 2u);                       /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au)); /* 0x01C1C8 */
    wr8(m, enemy + 0x52u, (uint8_t)dir);       /* 0x01C1CE-0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)dir);       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                /* 0x01C1DA */
    r->d[0] = saved_d0;                        /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 */
    return 0;
}

/* ROM 0x0C1EB2: look up direction (+0x60) and vertical jump velocity (+0x63) and call 0x01C1A6. */
static int h_0C1EB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = rd16(m, 0x000C1F06u + (uint32_t)rd8(m, a6 + 0x60u) * 2u); /* 0x0C1EB2-0x0C1EB8 */
    int32_t d1 = (int32_t)rd32(m, 0x000C1EF2u + (uint32_t)rd8(m, a6 + 0x63u) * 4u); /* 0x0C1EC0-0x0C1EC6 */

    if ((int16_t)rd16(m, a6 + 0x4Cu) < 0)      /* 0x0C1ECE */
        d1 >>= 1;
    if (rd8(m, a6 + 0x0Eu) == 0x98u)           /* 0x0C1ED6 */
        d1 <<= 1;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    push_long(m, r, a6);                       /* 0x0C1EE0 */
    push_word(m, r, d0);                       /* 0x0C1EE2 */
    push_long(m, r, (uint32_t)d1);             /* 0x0C1EE4 */
    push_long(m, r, 0x000C1EECu);              /* 0x0C1EE6 */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x0C1EEC */
    r->a[7] += 4u;                             /* 0x0C1EF0 rts */
    return 0;
}

int Bb_0C1D82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t dir_idx;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x10u)); /* 0x0C1D82 bclr #4,$2(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x08u)); /* 0x0C1D88 bclr #3,$2(a6) */
    wr8(m, a6 + 0x68u, (uint8_t)(rd8(m, a6 + 0x68u) & ~1u)); /* 0x0C1D8E bclr #0,$68(a6) */
    if ((int8_t)rd8(m, a5 + 0x6E86u) > 1)      /* 0x0C1D94-0x0C1D9A cmpi.b #1,$6e86(a5) ; ble */
        wr8(m, a5 + 0x6E86u, 0u);              /* 0x0C1D9C clr.b $6e86(a5) */
    push_long(m, r, 0x000C1DA4u);              /* 0x0C1DA0 bsr.w $c1e0a */
    h_0C1E0A(m, r);
    push_long(m, r, 0x000C1DA8u);              /* 0x0C1DA4 bsr.w $c1dc4 */
    h_0C1DC4(m, r);
    dir_idx = rd8(m, a6 + 0x60u);              /* 0x0C1DA8-0x0C1DAA moveq #0,d0 ; move.b $60(a6),d0 */
    r->d[0] = (uint32_t)dir_idx;
    push_long(m, r, 0x000C1DB4u);              /* 0x0C1DAE jsr ([$c1dbc,pc,d0.w*4]) */
    if (dir_idx == 0u)
        h_0C1DD4(m, r);
    else if (dir_idx == 1u)
        h_0C1DF0(m, r);
    else
        return -1;
    push_long(m, r, 0x000C1DBAu);              /* 0x0C1DB6 bsr.w $c1eb2 */
    if (h_0C1EB2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C1DBA rts */
    return 0;
}
