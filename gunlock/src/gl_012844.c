/* ROM 0x012844: P1 extend/extra-life threshold check using difficulty table at 0x0128A4 */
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

int Gl_012844(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d1, v;

    if (rd16(m, a5 - 0x4730u) >= 0x000Fu) {            /* 0x012844..0x01284A (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x00012850u);                      /* 0x01284C jsr $12a16(pc) */
    sGl_012A16(m, r);

    d0 = (uint16_t)r->d[0];
    d0 = (uint16_t)(d0 + rd16(m, a5 - 0x4734u));       /* 0x012850 add.w -$4734(a5), d0 */
    d0 = (uint16_t)(d0 + d0);                          /* 0x012854 add.w d0, d0 */
    d0 = (uint16_t)(d0 + rd16(m, a5 - 0x472Eu));       /* 0x012856 add.w -$472e(a5), d0 */
    if (rd8(m, a5 - 0x5D1Au) != 0u && rd8(m, a5 - 0x5D18u) != 0u) { /* 0x01285A..0x012864 */
        d0 = (uint16_t)(d0 + 0x0016u);                 /* 0x012866 (no capture reaches it yet, not counted) */
    }
    r->d[0] = set_word(r->d[0], d0);

    d1 = rd16(m, a5 - 0x4732u);                        /* 0x01286A move.w -$4732(a5), d1 */
    d1 = (uint16_t)(d1 - rd16(m, 0x000128A4u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x01286E sub.w $34(pc, d0.w*2), d1 */
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)d1 < 0) {                             /* 0x012874 bmi.b $128a2 */
        r->a[7] += 4u;                                 /* 0x0128A2 rts */
        return 0;
    }

    if (rd16(m, a5 - 0x5CDAu) != 0u) {                 /* 0x012876..0x012886 (no capture reaches it yet, not counted) */
        return -1;                                     /* 0x0B562A (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 - 0x4732u, d1);                         /* 0x012888 (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x4730u, (uint16_t)(rd16(m, a5 - 0x4730u) + 1u)); /* 0x01288C (no capture reaches it yet, not counted) */
    v = (uint16_t)(rd16(m, a5 - 0x472Eu) + 1u);        /* 0x012890 (no capture reaches it yet, not counted) */
    wr16(m, a5 - 0x472Eu, v);
    if (v > 1u) {                                      /* 0x012894..0x01289C (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x472Eu, 1u);
    }

    r->a[7] += 4u;                                     /* 0x0128A2 rts */
    return 0;
}
