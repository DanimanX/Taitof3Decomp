/* ROM 0x08D1D2: return prompt string pointer in A0 (or NULL) based on player credits and game state. */
#include "pb_auto.h"

/* 0x00280C (no capture reaches it yet, not counted) */
static int sub_00280C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x240Eu);             /* 0x00280C move.w -$240e(a5), d0 */

    if (d0 == 0u) {                                 /* 0x002810 beq.b $2822 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  ((rd16(m, a5 - 0x2420u) == 0u) ? 0x00FFu : 0x0000u); /* 0x002822..0x002826 */
        r->a[7] += 4u;                              /* 0x002828 rts */
        return 0;
    }

    d0 = (uint16_t)(d0 - rd16(m, a5 - 0x241Eu));    /* 0x002812 sub.w -$241e(a5), d0 */
    if ((int16_t)d0 <= 0) {                         /* 0x002816 ble.b $281e */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    } else if (rd16(m, a5 - 0x2420u) != 0u) {       /* 0x002818..0x00281C */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    } else {
        r->d[0] = set_word(r->d[0], d0);
    }
    r->a[7] += 4u;                                  /* 0x002828 rts */
    return 0;
}

/* 0x08D24A (no capture reaches it yet, not counted) */
static int sub_08D24A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0;

    if (d0 == 0u) {                                 /* 0x08D24A..0x08D24C tst.w d0 ; beq.b $8d27a */
        r->a[0] = 0x0008D488u;                      /* 0x08D27A movea.l #$8d488, a0 */
        r->a[7] += 4u;                              /* 0x08D280 rts */
        return 0;
    }
    if ((int16_t)d0 < 0) {                          /* 0x08D24E bpl.b $8d262 */
        d0 = d1;                                    /* 0x08D250 move.w d1, d0 */
        r->d[0] = set_word(r->d[0], d0);
        if (rd16(m, 0x001FFFFEu) != 2u) {           /* 0x08D252..0x08D25A cmpi.w #$2, $1ffffe.l ; beq.b $8d262 */
            r->a[0] = 0x0008D464u;                  /* 0x08D25C lea.l $8d464(pc), a0 */
            r->a[7] += 4u;                          /* 0x08D280 rts */
            return 0;
        }
    }

    a0 = 0x00080890u;                               /* 0x08D262 lea.l $80890.l, a0 */
    if (d0 == d1) {                                 /* 0x08D268..0x08D26A cmp.w d1, d0 ; bne.b $8d272 */
        a0 = 0x000808B4u;                           /* 0x08D26C lea.l $808b4.l, a0 */
    }
    d0 = (uint16_t)(d0 - 1u);                       /* 0x08D272 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x08D274 movea.l (a0, d0.w*4), a0 */
    r->a[7] += 4u;                                  /* 0x08D280 rts */
    return 0;
}

/* 0x08D226 (no capture reaches it yet, not counted) */
static int sub_08D226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D22Cu);                   /* 0x08D226 jsr $27e2.l */
    Pb_0027E2(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x08D22C ext.w d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x240Cu)); /* 0x08D22E move.w -$240c(a5), d1 */
    push_long(m, r, 0x0008D236u);                   /* 0x08D232 bsr.w $8d24a */
    sub_08D24A(m, r);
    r->a[7] += 4u;                                  /* 0x08D236 rts */
    return 0;
}

/* 0x08D238 (no capture reaches it yet, not counted) */
static int sub_08D238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D23Eu);                   /* 0x08D238 jsr $280c.l */
    sub_00280C(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x08D23E ext.w d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x2408u)); /* 0x08D240 move.w -$2408(a5), d1 */
    push_long(m, r, 0x0008D248u);                   /* 0x08D244 bsr.w $8d24a */
    sub_08D24A(m, r);
    r->a[7] += 4u;                                  /* 0x08D248 rts */
    return 0;
}

int Pb_08D1D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint8_t d1b;

    r->a[7] = save_sp;                              /* 0x08D1D2 movem.l d0-d2/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[0] = 0u;                                   /* 0x08D1D6 suba.l a0, a0 */
    d1b = (uint8_t)(rd8(m, a5 + 0x2FE4u) | rd8(m, a5 + 0x2FE5u)); /* 0x08D1D8..0x08D1DC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;

    if (d1b != 0u) {                                /* 0x08D1E0 bne.w $8d21a */
        if (rd8(m, a5 - 0x0690u) != 0u) {           /* 0x08D21A..0x08D21E */
            r->a[0] = 0x0008D488u;                  /* 0x08D214 lea.l $8d488(pc), a0 */
        } else {
            r->a[0] = 0x0008D464u;                  /* 0x08D220 lea.l $8d464(pc), a0 */
        }
    } else if (rd16(m, 0x0041F772u) == 0x000Au) {   /* 0x08D1E4..0x08D1EC */
        if (rd8(m, a5 - 0x0690u) != 0u) {           /* 0x08D204..0x08D208 */
            r->a[0] = 0x0008D488u;                  /* 0x08D214 */
        } else {
            push_long(m, r, 0x0008D20Eu);           /* 0x08D20A bsr.w $8d238 */
            sub_08D238(m, r);
        }
    } else if ((rd8(m, 0x0041F85Eu) & (uint8_t)(1u << (r->d[0] & 7u))) == 0u) { /* 0x08D1F0..0x08D1F6 */
        if (rd8(m, a5 - 0x0690u) != 0u) {           /* 0x08D1F8..0x08D1FC */
            r->a[0] = 0x0008D488u;                  /* 0x08D214 */
        } else {
            push_long(m, r, 0x0008D202u);           /* 0x08D1FE bsr.w $8d226 */
            sub_08D226(m, r);
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D20E movem.l (a7)+, d0-d2/a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08D212 rts */
    return 0;
}
