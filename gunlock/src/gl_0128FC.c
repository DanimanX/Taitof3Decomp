/* ROM 0x0128FC: P1 bomb/sub-counter threshold check using difficulty table at 0x012966 */
#include "gl_auto.h"

/* ROM 0x012A16: read active difficulty byte via pointer table at 0x012A26 indexed by (A5-0x5CEE)&7 */
static int sGl_012A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = (uint16_t)(rd16(m, a5 - 0x5CEEu) & 7u); /* 0x012A16..0x012A1A move.w -$5cee(a5),d0 ; andi.w #7,d0 */
    uint32_t ptr = rd32(m, 0x00012A26u + (uint32_t)idx * 4u); /* 0x012A1E move.b ([0x12a26,pc,d0.w*4]), d0 */
    uint8_t val = rd8(m, ptr);

    r->d[0] = set_word(r->d[0], (uint16_t)val);
    r->a[7] += 4u;                                     /* 0x012A24 rts */
    return 0;
}

int Gl_0128FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d1, v;

    if ((rd8(m, a5 - 0x473Eu) & 0x80u) != 0u) {        /* 0x0128FC..0x012900 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if (rd16(m, a5 - 0x472Au) >= 0x000Fu) {            /* 0x012902..0x012908 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x472Cu, (uint16_t)(rd16(m, a5 - 0x472Cu) + 1u)); /* 0x01290A addq.w #1, -$472c(a5) */
    push_long(m, r, 0x00012912u);                      /* 0x01290E jsr $12a16(pc) */
    sGl_012A16(m, r);

    d0 = (uint16_t)r->d[0];
    d0 = (uint16_t)(d0 + rd16(m, a5 - 0x4734u));       /* 0x012912 add.w -$4734(a5), d0 */
    d0 = (uint16_t)(d0 << 2);                          /* 0x012916 lsl.w #$2, d0 */
    d0 = (uint16_t)(d0 + rd16(m, a5 - 0x4728u));       /* 0x012918 add.w -$4728(a5), d0 */
    if (rd8(m, a5 - 0x5D1Au) != 0u && rd8(m, a5 - 0x5D18u) != 0u) { /* 0x01291C..0x012926 */
        d0 = (uint16_t)(d0 + 0x002Cu);                 /* 0x012928 (no capture reaches it yet, not counted) */
    }
    r->d[0] = set_word(r->d[0], d0);

    d1 = rd16(m, a5 - 0x472Cu);                        /* 0x01292C move.w -$472c(a5), d1 */
    d1 = (uint16_t)(d1 - rd16(m, 0x00012966u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x012930 sub.w $34(pc, d0.w*2), d1 */
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)d1 < 0) {                             /* 0x012936 bmi.b $12964 */
        r->a[7] += 4u;                                 /* 0x012964 rts */
        return 0;
    }

    if (rd16(m, a5 - 0x5CDAu) != 0u) {                 /* 0x012938..0x012948 (no capture reaches it yet, not counted) */
        return -1;                                     /* 0x0B562A (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 - 0x472Cu, d1);                         /* 0x01294A (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x472Au, (uint16_t)(rd16(m, a5 - 0x472Au) + 1u)); /* 0x01294E (no capture reaches it yet, not counted) */
    v = (uint16_t)(rd16(m, a5 - 0x4728u) + 1u);        /* 0x012952 (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x4728u, v);
    if (v > 3u) {                                      /* 0x012956..0x01295E (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x4728u, 3u);
    }

    r->a[7] += 4u;                                     /* 0x012964 rts */
    return 0;
}
