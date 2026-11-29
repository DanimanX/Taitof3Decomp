/* ROM 0x0C934E: the stage-script cue driver for the intro sequence.  It walks
 * the scroll position at A5+0x1BAC against a ladder of thresholds, setting
 * one-shot bits in the byte at A5+0x1C58 and swapping the four palette-animation
 * pointer sets at A5+0x984..0x99E.  Further one-shot blocks at 0x1C4A..0x1C53
 * fire the tile-plane uploads (0xC66BC), the 0x416000 queue records (0xC58),
 * the background strips (0xC8086) and the sound cues (0x2F3A/0x32CA through
 * the 0x7BBC string directory). */
#include "ea_auto.h"

/* ---- shared helpers from the 0x00342E / 0x00311E era --------------------- */

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18.  D0 is preserved by the ROM. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {               /* 0x003710 */
        v = (int16_t)(uint16_t)(d0 - 0x20u);
        if (v >= 0) {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);
        if (v > 0) {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));
}

/* ROM 0x00311E: copy the byte-counted string at A0 into the sound DPRAM ring
 * at A1+D1 (D1 wraps at 0x400). */
static void s_311e(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t count = rd8(m, a0);
    a0++;

    d1 = (uint16_t)(d1 + 1u);                        /* the bra enters at 3124 */
    wr8(m, a1 + (d1 & 0x3FFu), rd8(m, a0));
    a0++;
    for (uint16_t i = count; i != 0u; --i) {         /* 0x00312E dbra d0 */
        d1 = (uint16_t)((d1 + 1u) & 0x3FFu);         /* 0x003128 andi #$3ff */
        wr8(m, a1 + (d1 & 0x3FFu), rd8(m, a0));
        a0++;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
}

/* ---- 0x002F3A: the sound-command dispatcher ----------------------------- */

/* Build one 0x2E8C record from the tag and up to 5 bytes and hand it to the
 * DPRAM copier. */
static void s_rec(const f3mem_t *m, f3regs_t *r, uint16_t tag,
                  const uint8_t *b, unsigned n)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;

    wr16(m, a2, tag);
    a2 += 2u;
    for (unsigned i = 0; i < n; ++i) {
        wr8(m, a2, b[i]);
        a2 += 1u;
    }
    push_long(m, r, 0u);                             /* the bsr return slot */
    Ea_002E8C(m, r);
}

/* 0x002F8E / 0x002FD0 (handler 0, split by the sign of the type byte),
 * 0x003024 (handler 1) and 0x00307A (handler 2) of the 0x2F84 table. */
static void s_2f_cmd(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint8_t idx)
{
    uint32_t a5 = r->a[5];
    uint8_t t = rd8(m, a0);
    uint8_t b[5];

    if (idx == 0u && (int8_t)t < 0)                    /* 0x002F90 bmi */
        idx = 3u;                                      /* the 0x2FD0 arm */

    switch (idx) {
    case 0:                                            /* 0x002F8E */
        wr8(m, a5 - 0x7EACu + t, t);                   /* 0x002F98 */
        b[0] = t;
        s_rec(m, r, 0x0381u, b, 1u);
        wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x002FAA */
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));         /* 0x002FB2 */
        s_3706(m, r);
        b[0] = t;
        b[1] = rd8(m, a5 - 0x7E18u);
        s_rec(m, r, 0x0486u, b, 2u);                   /* 0x002FC0 */
        break;
    case 1:                                            /* 0x003024 */
        b[0] = (uint8_t)(t & 0x7Fu);
        wr8(m, a5 - 0x7EACu + b[0], t);
        b[0] = t;
        s_rec(m, r, 0x0381u, b, 1u);
        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        s_3706(m, r);
        b[0] = t;
        b[1] = rd8(m, a5 - 0x7E18u);
        s_rec(m, r, 0x0486u, b, 2u);                   /* 0x003054 */
        b[0] = t;
        b[1] = rd8(m, a0 + 2u);
        s_rec(m, r, 0x0488u, b, 2u);                   /* 0x003066 */
        break;
    case 2: {                                          /* 0x00307A */
        uint16_t off = (uint16_t)((uint16_t)((uint16_t)(t - 1u) << 3) +
                                  rd8(m, a0 + 2u));
        uint32_t p_voice = a5 + 0x9E8Fu + off;         /* pea $9e8f(a5,d0.w) */
        uint32_t p_flag = a5 + 0x9EAEu + (uint32_t)off * 2u;

        if (rd16(m, p_flag) != 0u && rd8(m, p_voice) != 0u) {
            b[0] = t;
            b[1] = rd8(m, a0 + 2u);
            b[2] = rd8(m, p_voice);
            s_rec(m, r, 0x058Fu, b, 3u);               /* 0x0030A4 */
        }
        b[0] = t;
        b[1] = rd8(m, a0 + 2u);
        b[2] = rd8(m, a0 + 3u);
        b[3] = rd8(m, a0 + 4u);
        s_rec(m, r, 0x068Du, b, 4u);                   /* 0x0030B8 */
        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                /* 0x0030D2 */
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        s_3706(m, r);
        b[0] = t;
        b[1] = rd8(m, a0 + 2u);
        b[2] = rd8(m, a0 + 5u);
        b[3] = rd8(m, a5 - 0x7E18u);
        s_rec(m, r, 0x068Eu, b, 4u);                   /* 0x0030E6 */
        wr8(m, p_voice, rd8(m, a0 + 5u));              /* 0x003102 */
        {
            uint16_t rate = rd8(m, a0 + 6u);           /* 0x00310A */

            if ((int8_t)rate >= 0) {
                if (rate == 0u)
                    rate = 1u;
                wr16(m, p_flag, (uint16_t)((uint16_t)rate * 0x3Cu));
            }
        }
        break;
    }
    default:
        break;
    }
}

/* 0x002F3A: start the sound message whose index is the caller's word (a
 * 0x7BBC string-directory slot).  Nothing happens while A5-0x7EB0 is set or
 * the index is out of range. */
static void s_2f3a(const f3mem_t *m, f3regs_t *r, uint16_t idx)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, a0;
    uint16_t d1;
    uint8_t type;

    if (rd8(m, a5 - 0x7EB0u) != 0u)                  /* 0x002F3E */
        return;
    if ((int16_t)idx < 0)                            /* 0x002F44 bmi */
        return;
    if (idx > rd16(m, 0x8334u))                      /* 0x002F50 bgt */
        return;
    a1 = 0xC00000u;                                  /* 0x002F54 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);      /* 0x002F5A */
    a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x002F60 */
    a0 = rd32(m, a0 + (uint32_t)idx * 4u);
    type = rd8(m, a0);                               /* 0x002F6A */
    a0++;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    switch (type) {                                  /* 0x002F6C jmp table */
    case 0: case 1: case 2:
        s_2f_cmd(m, r, a0, type);                    /* 0x2F8E/3024/307A */
        break;
    case 3:
        push_long(m, r, 0x002F78u);                  /* jsr $311e */
        s_311e(m, r, a0, a1);
        break;
    case 4:
        break;                                       /* 0x003134 bare rts */
    default:
        return;                                      /* outside the table */
    }
    if (type == 0)
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)rd16(m, a5 - 0x7E1Cu);   /* placeholder, unused */
    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                        /* 0x002F78 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                        /* 0x002F7A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
}

/* ---- 0x0032CA: the hooked sound command with two pitch bytes ------------- */

static void s_32ca(const f3mem_t *m, f3regs_t *r, uint16_t idx, uint8_t b1b,
                   uint8_t b19, uint8_t b1f)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, a0, a2;
    uint16_t d1;
    uint8_t idxb;

    a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x0032D2 */
    a0 = rd32(m, a0 + (uint32_t)idx * 4u);
    a0 += 1u;                                        /* 0x0032DA adda.w #1 */
    idxb = (uint8_t)(rd8(m, a0) & 0x7Fu);            /* 0x0032E0 */
    r->a[0] = a0;
    if (rd8(m, a5 - 0x7EACu + idxb) == 0u)           /* 0x0032EA tst.b */
        return;                                      /* 0x00336C */
    a1 = 0xC00000u;                                  /* 0x0032F0 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);      /* 0x0032F6 */
    if ((int8_t)b19 < 0)                             /* 0x0032FC bpl */
        b19 = rd8(m, a0 + 1u);                       /* 0x003302 */
    if ((int8_t)b1f < 0)                             /* 0x003308 */
        b1f = rd8(m, a0 + 1u);
    wr16(m, a5 - 0x7E1Cu, 0u);                       /* 0x003314 */
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, b19);                       /* 0x00331C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)rd16(m, a5 - 0x7F2Au);
    s_3706(m, r);                                    /* 0x003322 */
    b19 = rd8(m, a5 - 0x7E18u);                      /* 0x003326 */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, b1f);                       /* 0x003334 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)rd16(m, a5 - 0x7F2Au);
    s_3706(m, r);                                    /* 0x00333A */
    b1f = rd8(m, a5 - 0x7E18u);                      /* 0x00333E */
    a2 = a5 - 0x7E2Cu;                               /* 0x003344 */
    wr16(m, a2, 0x0789u); a2 += 2u;
    wr8(m, a2, rd8(m, a0)); a2 += 1u;
    wr8(m, a2, b19); a2 += 1u;
    wr8(m, a2, b1f); a2 += 1u;
    wr8(m, a2, b1b); a2 += 1u;
    wr8(m, a2, 0u); a2 += 1u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[1] = a1;
    push_long(m, r, 0x00335Eu);
    Ea_002E8C(m, r);                                 /* 0x00335E */
    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                        /* 0x003362 */
    wr16(m, a1 + 0x480u, d1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
}

/* ---- 0x000C58: append a record to the 0x416000 queue -------------------- */

static void s_c58(const f3mem_t *m, f3regs_t *r, uint32_t src, uint16_t d0v,
                  uint16_t d1v)
{
    uint16_t idx = rd16(m, 0x417240u);
    uint32_t a2;

    if ((int16_t)idx >= 0x30) {                      /* 0x000C76 bge */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00FFu; /* 0x000CAC moveq #$ff */
        return;
    }
    a2 = 0x416000u + (uint32_t)(uint16_t)(idx << 3); /* 0x000C7C */
    wr16(m, a2, d1v);                                /* 0x000C86 */
    wr32(m, a2 + 2u, src);                           /* 0x000C88 */
    wr16(m, a2 + 6u, d0v);                           /* 0x000C8C */
    wr16(m, 0x417242u, 2u);                          /* 0x000C90 */
    wr16(m, 0x417240u, (uint16_t)(idx + 1u));        /* 0x000C98 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0u;          /* 0x000C9E */
}

/* ---- 0x0C66BC: the packed tile-plane blitter ---------------------------- */

static void s_c66bc(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst,
                    uint16_t d0v, uint16_t d1v, uint32_t d6v)
{
    uint32_t a0 = src, a1 = dst;
    uint32_t d0 = d0v, d1 = d1v, d6 = d6v & 0x03FF0000u;
    uint32_t d2, d4, d5;
    uint16_t d3w;

    d3w = rd16(m, a0);                               /* 0x0C66D6 */
    a0 += 2u;
    d2 = rd32(m, a0);
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);           /* 0x0C66D8/DA */
    a0 += 2u;
    d2 -= 0x00010001u;                               /* 0x0C66DC */
    d3w = (uint16_t)(d3w - 1u);                      /* 0x0C66E2 */
    d4 = 0u;
    for (;;) {
        for (;;) {
            /* bfins d1,d4{19:5} / bfins d0,d4{24:6}: bits 12..8 and 7..2 */
            d4 = (d4 & ~0x00001F00u) | ((d1 & 0x1Fu) << 8);
            d4 = (d4 & ~0x000000FCu) | ((d0 & 0x3Fu) << 2);
            d5 = rd32(m, a0);                        /* 0x0C66F2 */
            a0 += 4u;
            d5 ^= d6;                                /* 0x0C66F4 */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)d4, d5);
            d0 = (uint16_t)(d0 + 1u);                /* 0x0C66FA addq.w */
            if ((uint16_t)(d2 - 1u) == 0xFFFFu) {    /* dbra d2 */
                d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;
                break;
            }
            d2 = (uint16_t)(d2 - 1u);
        }
        /* 0x0C6700: the outer count is the high word of the inner counter */
        {
            uint32_t t = (d2 << 16) | (d2 >> 16);    /* move.l d2,d0 ; swap */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)t;
        }
        d1 = (uint16_t)(d1 + 1u);                    /* 0x0C6706 */
        if ((uint16_t)(d3w - 1u) == 0xFFFFu) {       /* dbra d3 */
            d3w = 0xFFFFu;
            break;
        }
        d3w = (uint16_t)(d3w - 1u);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
}

/* ---- 0x0C76EA / 0x00380C / 0x0C8086 ------------------------------------- */

/* 0x0C76EA: claim the next free 4-word slot of the A5+0x1B1C ring.  D0 = 0
 * on failure, A0 = the slot on success. */
static int s_c76ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1 = rd16(m, a5 + 0x1CACu);

    for (int i = 0xF; i >= 0; --i) {                 /* moveq #$f,d0 */
        d1 = (uint16_t)((d1 + 4u) & 0x3Cu);          /* 0x0C76F8 */
        if (rd16(m, a5 + 0x1B1Cu + d1) == 0u) {      /* 0x0C76FE */
            uint16_t n;
            wr16(m, a5 + 0x1CACu, d1);               /* 0x0C7710 */
            r->a[0] = a5 + 0x1B1Cu + d1;             /* 0x0C7714 */
            n = (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u);
            wr16(m, a5 + 0x1CAEu, n);                /* 0x0C7718 */
            wr32(m, a5 + 0x1ADCu + (uint32_t)(uint16_t)(n * 4), r->a[0]);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | n;
            return 1;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0u;          /* 0x0C770C */
    return 0;
}

/* 0x00380C: A0 = directory entry (index-1) + 1, or 0 when out of range. */
static void s_380c(const f3mem_t *m, f3regs_t *r, uint16_t idx)
{
    uint16_t d0 = (uint16_t)(idx - 1u);

    if (d0 < rd16(m, 0x8334u))                       /* 0x00381A bcc */
        r->a[0] = rd32(m, 0x7BC0u + (uint32_t)d0 * 4u) + 1u;
    else
        r->a[0] = 0u;                                /* 0x00382A */
}

/* 0x0C8086: rewrite one 0xE8-word strip of the 0x6244xx tile row. */
static void s_c8086(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d1, d2, d3;

    if (rd16(m, a5 - 0x7EC2u) != 0u) {               /* 0x0C8086 */
        a0 = 0x624400u;                              /* 0x0C8090 */
    } else {
        a0 = 0x624430u;                              /* 0x0C80BA */
    }
    d2 = 0x2469u;
    d1 = d2;
    for (unsigned i = 0; i < 0xE8u; ++i) {           /* dbra #$e7 */
        d3 = d1;
        d3 = d3 << 16 | d3 >> 16;                    /* swap d3 */
        d3 = (uint16_t)(d3 - 0x10u);                 /* subi.w #$10 */
        d3 = (uint16_t)-d3;                          /* neg.w */
        d3 = (uint16_t)(d3 & 0x1FFu);                /* andi.w #$1ff */
        wr16(m, a0, (uint16_t)d3);
        a0 += 2u;
        d1 += d2;                                    /* 0x0C80AE */
    }
}

/* ---- 0x0C9628 / 0x0C95F4: the scroll cue ladders ------------------------ */

static void s_c9628(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t pos = rd16(m, a5 + 0x1BACu);            /* scroll position */

    if (rd8(m, a5 + 0x1C59u) == 0u) {                /* 0x0C9628 */
        wr32(m, a5 - 0x84Eu, rd32(m, a5 - 0x84Eu) & 0xFFFFFE00u);
        wr32(m, a5 - 0x84Au, 0u);
        wr32(m, a5 - 0x846u, 0u);
        if ((int16_t)pos > 0x560) {                  /* 0x0C963E ble */
            wr8(m, a5 + 0x1C59u, 0xFFu);             /* 0x0C9646 */
            wr32(m, a5 - 0x84Eu, rd32(m, a5 - 0x84Eu) | 0x1FFu);
            wr32(m, a5 - 0x84Au, 0xFFFFFFFFu);
            wr32(m, a5 - 0x846u, 0xFFFFFFFFu);
        }
    }
    /* 0x0C9662: bit 7 (0x1D8) */
    if ((int16_t)rd16(m, a5 + 0x1C58u) >= 0) {
        if ((int16_t)pos >= 0x1D8) {                 /* 0x0C9668 blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x80u));
            wr16(m, a5 + 0x1BC2u, 1u);
        }
    }
    /* 0x0C967C: bit 6 (0x350) */
    if ((rd8(m, a5 + 0x1C58u) & 0x40u) == 0u) {
        if ((int16_t)pos >= 0x350) {                 /* 0x0C9684 blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x40u));
            wr16(m, a5 + 0x1BC2u, 1u);
            wr32(m, a5 + 0x984u, 0x00FC0F6u);        /* 0x0C9698 */
            wr32(m, a5 + 0x988u, 0x00FC1C8u);
            wr32(m, a5 + 0x98Cu, 0x00FC2B4u);
            wr32(m, a5 + 0x990u, 0x00FC4DCu);
            wr16(m, a5 + 0x998u, 0u);
            wr16(m, a5 + 0x99Au, 0xFDE0u);
            wr16(m, a5 + 0x99Cu, 0x005Cu);
            wr16(m, a5 + 0x99Eu, 0x0100u);
            wr32(m, a5 + 0x994u, 0x00FCE1Cu);
        }
    }
    /* 0x0C96D8: bit 5 (0x758) */
    if ((rd8(m, a5 + 0x1C58u) & 0x20u) == 0u) {
        if ((int16_t)pos >= 0x758) {                 /* 0x0C96E0 blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x20u));
            wr16(m, a5 + 0x1BC2u, 1u);
        }
    }
    /* 0x0C96F4: bit 4 (0x988) */
    if ((rd8(m, a5 + 0x1C58u) & 0x10u) == 0u) {
        if ((int16_t)pos >= 0x988) {                 /* 0x0C96FC blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x10u));
            wr16(m, a5 + 0x1BC2u, 1u);
        }
    }
    /* 0x0C9710: bit 3 (0x9F8) */
    if ((rd8(m, a5 + 0x1C58u) & 0x08u) == 0u) {
        if ((int16_t)pos >= 0x9F8) {                 /* 0x0C9718 blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x08u));
            wr16(m, a5 + 0x1BC2u, 1u);
        }
    }
    /* 0x0C972C: bit 2 (0xB48) */
    if ((rd8(m, a5 + 0x1C58u) & 0x04u) == 0u) {
        if ((int16_t)pos >= 0xB48) {                 /* 0x0C9734 blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x04u));
            wr16(m, a5 + 0x1BC2u, 1u);
        }
    }
    /* 0x0C9748: bit 1 (0x918) */
    if ((rd8(m, a5 + 0x1C58u) & 0x02u) == 0u) {
        if ((int16_t)pos >= 0x918) {                 /* 0x0C9750 blt */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x02u));
            wr16(m, a5 + 0x1BC2u, 1u);
            wr32(m, a5 + 0x984u, 0x00FD0D4u);        /* 0x0C9764 */
            wr32(m, a5 + 0x988u, 0x00FD19Cu);
            wr32(m, a5 + 0x98Cu, 0x00FD28Eu);
            wr32(m, a5 + 0x990u, 0x00FD670u);
            wr16(m, a5 + 0x998u, 0x0060u);
            wr16(m, a5 + 0x99Au, 0xF740u);
            wr16(m, a5 + 0x99Cu, 0x0050u);
            wr16(m, a5 + 0x99Eu, 0x01C8u);
            wr32(m, a5 + 0x994u, 0x00FEAA8u);
        }
    }
    /* 0x0C97A4: bit 0 (0x420) */
    if ((rd8(m, a5 + 0x1C58u) & 0x01u) == 0u) {
        if ((int16_t)pos > 0x420) {                  /* 0x0C97B2 ble */
            wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x01u));
            wr32(m, a5 + 0x984u, 0x00FEF48u);        /* 0x0C97BA */
            wr32(m, a5 + 0x988u, 0x00FF036u);
            wr32(m, a5 + 0x98Cu, 0x00FF154u);
            wr32(m, a5 + 0x990u, 0x00FF584u);
            wr16(m, a5 + 0x998u, 0u);
            wr16(m, a5 + 0x99Au, 0xFB50u);
            wr16(m, a5 + 0x99Cu, 0x0068u);
            wr16(m, a5 + 0x99Eu, 0x01F0u);
            wr32(m, a5 + 0x994u, 0x0100454u);
        }
    }
}

/* 0x0C95F4: upload the last background strip when the scroll passes 0x870. */
static void s_c95f4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x1C5Au) != 0u)                 /* 0x0C95F4 */
        return;
    if ((int16_t)rd16(m, a5 + 0x1BACu) <= 0x870)     /* 0x0C95FA ble */
        return;
    wr8(m, a5 + 0x1C5Au, 0xFFu);
    s_c66bc(m, r, 0x6B032u, 0x610000u, 6u, 0xFFD5u, 0x02F0u << 16);
}

int Ea_0C934E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0C934E */
    s_c9628(m, r);
    s_c95f4(m, r);

    /* 0x0C9356: first cue (sound + ring slot) once the scroll reaches 0x3E9 */
    if (rd8(m, a5 + 0x1C4Au) == 0u &&
        rd16(m, a5 + 0x1BACu) >= 0x03E9u) {          /* 0x0C935C bcs */
        uint8_t d7;

        wr8(m, a5 + 0x1C4Au, 0xFFu);                 /* 0x0C9364 st.b */
        if ((rd8(m, a5 - 0x7854u) & 0x01u) != 0u) {  /* 0x0C9368 btst.b */
            if (s_c76ea(m, r)) {                     /* 0x0C9370 bsr/beq */
                wr16(m, r->a[0] + 2u, 0x01D0u);      /* 0x0C9376 */
                wr16(m, r->a[0], 0xFF88u);           /* 0x0C937C */
            }
            s_380c(m, r, 0x01D0u);                   /* 0x0C9380 */
            d7 = rd8(m, r->a[0] + 1u);               /* 0x0C938C */
            s_32ca(m, r, 0x01D0u, 0x00u, (uint8_t)(int8_t)(int8_t)d7, 0x00u);
        }
    }

    /* 0x0C93A8: the A5+0x1C56 palette set */
    if (rd16(m, a5 + 0x1C56u) == 0u) {
        if (rd16(m, a5 + 0x1C02u) == 2u) {           /* 0x0C93AE */
            wr8(m, a5 + 0x1C56u, 0xFFu);
            wr32(m, a5 + 0x984u, 0x000FAC38u);       /* 0x0C93BA */
            wr32(m, a5 + 0x988u, 0x000FAD5Cu);
            wr32(m, a5 + 0x98Cu, 0x000FAE94u);
            wr32(m, a5 + 0x990u, 0x000FB0F6u);
            wr16(m, a5 + 0x998u, 0u);
            wr16(m, a5 + 0x99Au, 0xFDE0u);
            wr16(m, a5 + 0x99Cu, 0x0080u);
            wr16(m, a5 + 0x99Eu, 0x0118u);
            wr32(m, a5 + 0x994u, 0x000FBD92u);
        }
    }

    /* 0x0C93FA: second cue at scroll 0x688 */
    if (rd8(m, a5 + 0x1C4Bu) == 0u &&
        rd16(m, a5 + 0x1BACu) >= 0x0688u) {          /* 0x0C9400 bcs */
        wr8(m, a5 + 0x1C4Bu, 0xFFu);
        s_2f3a(m, r, 0x002Au);                       /* 0x0C940C */
        wr16(m, a5 + 0x1BC2u, 1u);                   /* 0x0C9418 */
        wr32(m, a5 + 0x984u, 0x000F8D74u);
        wr32(m, a5 + 0x988u, 0x000F8E6Cu);
        wr32(m, a5 + 0x98Cu, 0x000F8F94u);
        wr32(m, a5 + 0x990u, 0x000F9362u);
        wr16(m, a5 + 0x998u, 0u);
        wr16(m, a5 + 0x99Au, 0xF960u);
        wr16(m, a5 + 0x99Cu, 0x0068u);
        wr16(m, a5 + 0x99Eu, 0x01B8u);
        wr32(m, a5 + 0x994u, 0x000FA72Eu);
    }

    /* 0x0C945E: the 0xB10 cue */
    if (rd8(m, a5 + 0x1C4Cu) == 0u &&
        rd16(m, a5 + 0x1BACu) == 0x0B10u) {          /* 0x0C9464 */
        wr16(m, a5 + 0x1C4Eu, 0x0078u);              /* 0x0C946C */
        wr8(m, a5 + 0x1C4Cu, 0xFFu);
        if ((rd8(m, a5 - 0x7854u) & 0x01u) != 0u) {  /* 0x0C9476 */
            uint8_t d7;

            s_380c(m, r, 0x01C3u);                   /* 0x0C947E */
            d7 = rd8(m, r->a[0] + 1u);               /* 0x0C948A */
            s_32ca(m, r, 0x01C3u, 0x00u, (uint8_t)(int8_t)(int8_t)d7, 0x00u);
            if (s_c76ea(m, r)) {                     /* 0x0C94A6 */
                wr16(m, r->a[0] + 2u, 0x01C3u);      /* 0x0C94AC */
                wr16(m, r->a[0], 0xFF88u);
            }
        }
    }

    /* 0x0C94B6: count down the 0x1C4E timer */
    if (rd8(m, a5 + 0x1C4Cu) != 0u && rd8(m, a5 + 0x1C4Du) == 0u) {
        wr16(m, a5 + 0x1C4Eu, (uint16_t)(rd16(m, a5 + 0x1C4Eu) - 1u));
        if ((int16_t)rd16(m, a5 + 0x1C4Eu) < 0)      /* 0x0C94C6 bpl */
            wr8(m, a5 + 0x1C4Du, 0xFFu);
    }

    /* 0x0C94CC: fill the 0x62B200 strip once the 0x1C50 flag appears */
    if (rd8(m, a5 + 0x1C51u) == 0u && rd8(m, a5 + 0x1C50u) != 0u) {
        wr8(m, a5 + 0x1C51u, 0xFFu);
        for (unsigned i = 0; i < 0x100u; ++i)        /* 0x0C94EA dbra #$ff */
            wr16(m, 0x62B200u + 2u * i, 0x3009u);
    }

    /* 0x0C94F0: the 0x1C50 tile upload */
    if (rd8(m, a5 + 0x1C50u) == 0u &&
        rd16(m, a5 + 0x1C02u) != 0u) {               /* 0x0C94F6 */
        wr8(m, a5 + 0x1C50u, 0xFFu);
        s_c66bc(m, r, 0x66826u, 0x612000u, 0u, 0xFFFDu, 0x02F0u << 16);
    }

    /* 0x0C9520: six 0x416000 queue records at scroll 0x40 */
    if (rd8(m, a5 + 0x1C52u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1BACu) > 0x0040) {   /* 0x0C9528 ble */
        static const struct { uint16_t dst; uint32_t src; } recs[] = {
            { 0x3C00u, 0x001D5F2u }, { 0x3C80u, 0x001B8F2u },
            { 0x3D00u, 0x001A072u }, { 0x3D80u, 0x0019DF2u },
            { 0x3E00u, 0x001D672u }, { 0x3E80u, 0x001A3F2u },
        };

        wr8(m, a5 + 0x1C52u, 0xFFu);
        for (unsigned i = 0; i < sizeof recs / sizeof recs[0]; ++i)
            s_c58(m, r, recs[i].src, recs[i].dst, 0x0020u);
    }

    /* 0x0C95DE: the closing strip rewrite */
    if (rd8(m, a5 + 0x1C53u) == 0u && rd8(m, a5 + 0x1C51u) != 0u) {
        wr8(m, a5 + 0x1C53u, 0xFFu);
        s_c8086(m, r);                               /* 0x0C95EE */
    }

    r->a[7] += 4u;                                   /* 0x0C95F2 rts */
    return 0;
}
