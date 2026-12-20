/* ROM 0x063B8A: initialize ending/cutscene display, load two objects, update helpers, and yield one frame via 0x000A86 (later task segments not yet captured). */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, next);
    return routine(m, r);
}

/* ROM 0x048196: initialize the low nibble in four video line blocks. */
static int fill_line_attributes(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[4]);                       /* 0x048196 movem.l */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->a[0] = 0x62B000u + (int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C..0x0481A2 */
    uint16_t attributes = (uint16_t)r->d[0];
    for (unsigned block = 0; block < 4; block++) { /* 0x04819A / 0x0481C6 / 0x0481D4 */
        attributes = (uint16_t)((attributes << 4) | (attributes >> 12)); /* 0x0481A6 */
        uint16_t nibble = attributes & 0xFu;        /* 0x0481A8..0x0481AA */
        if (nibble != 0u) {                        /* 0x0481AE */
            nibble |= rd16(m, r->a[0]) & 0xFFF0u;  /* 0x0481B0..0x0481B6 */
            for (unsigned line = 0; line < 0xE0u; line++) /* 0x0481B8..0x0481BE */
                wr16(m, r->a[0] + 2u * line, nibble);
        }
        r->d[1] = set_word(r->d[1], nibble);
        r->a[0] += 0x200u;                         /* 0x0481C2 / 0x0481D0 */
    }
    r->d[0] = set_word(r->d[0], attributes);
    r->a[7] += 16u;                                /* 0x0481CA..0x0481CE / 0x0481D8..0x0481DC */
    return 0;
}

int Kk_063B8A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x00063B8Au) {
        /* 0x063BF6..0x063D1E (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0x1245u);          /* 0x063B8A move.w #$1245, d0 */
    if (call(m, r, 0x00063B94u, fill_line_attributes) < 0) /* 0x063B8E jsr $48196.l */
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);          /* 0x063B94 move.w #$3, d0 */
    if (call(m, r, 0x00063B9Eu, Kk_05FD28) < 0)    /* 0x063B98 jsr $5fd28.l */
        return -1;

    r->d[0] = set_word(r->d[0], 0x30E0u);          /* 0x063B9E move.w #$30e0, d0 */
    if (call(m, r, 0x00063BA8u, Kk_04817C) < 0)    /* 0x063BA2 jsr $4817c.l */
        return -1;

    r->a[0] = 0x000653C0u;                         /* 0x063BA8 lea.l $653c0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);          /* 0x063BAE move.w #$0, d0 */
    if (call(m, r, 0x00063BB8u, Kk_065640) < 0)    /* 0x063BB2 jsr $65640.l */
        return -1;

    r->d[0] = set_word(r->d[0], 0x0002u);          /* 0x063BB8 move.w #$2, d0 */
    if (call(m, r, 0x00063BC2u, Kk_065640) < 0)    /* 0x063BBC jsr $65640.l */
        return -1;

    r->d[0] = 0x8000004Eu;                         /* 0x063BC2 move.l #$8000004e, d0 */
    r->d[4] = 0x00000000u;                         /* 0x063BC8 moveq #$0, d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;     /* 0x063BCA move.b #$ff, d1 */
    if (call(m, r, 0x00063BD4u, Kk_05FB48) < 0)    /* 0x063BCE jsr $5fb48.l */
        return -1;

    r->d[0] = 0x8001004Fu;                         /* 0x063BD4 move.l #$8001004f, d0 */
    r->d[4] = 0x00000001u;                         /* 0x063BDA moveq #$1, d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;     /* 0x063BDC move.b #$ff, d1 */
    if (call(m, r, 0x00063BE6u, Kk_05FB48) < 0)    /* 0x063BE0 jsr $5fb48.l */
        return -1;

    if (call(m, r, 0x00063BEAu, Kk_063F4A) < 0)    /* 0x063BE6 jsr $63f4a(pc) */
        return -1;
    if (call(m, r, 0x00063BEEu, Kk_063F5E) < 0)    /* 0x063BEA jsr $63f5e(pc) */
        return -1;

    push_word(m, r, 0x0001u);                      /* 0x063BEE move.w #$1, -(a7) */
    push_long(m, r, 0x00063BF6u);                  /* 0x063BF2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
