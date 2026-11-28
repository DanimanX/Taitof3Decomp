/* ROM 0x1332BA: repaint the playfield/text/char layers of one screen. Eleven
 * shared word-fill blocks (A5-0x7EC2 picks the value set and the fill
 * direction), then the stage at A5-0x6104 selects one of three four-block
 * groups that rewrite the row of A5-0x62B030..0x62B7D0 tile entries. */
#include "ea_auto.h"

/* One `lea up|down,a0 / move.w #n,d0 / move.w #v,d1 / move.w d1,(a0)+|-(a0) /
 * dbra d0` group. */
typedef struct { uint32_t up, down; uint16_t n, v; } ea_fill_t;

static const ea_fill_t fill_head[] = {
    { 0x620432u, 0x6205CEu, 0xE6u, 0x180Fu },  /* 1332BA */
    { 0x620632u, 0x6207CEu, 0xE6u, 0x1C0Fu },  /* 1332EE */
    { 0x620832u, 0x6209CEu, 0xE6u, 0x200Fu },  /* 133322 */
    { 0x620A32u, 0x620BCEu, 0xE6u, 0x240Fu },  /* 133356 */
    { 0x620C32u, 0x620DCEu, 0xE6u, 0x280Fu },  /* 13338A */
    { 0x620E32u, 0x620FCEu, 0xE6u, 0x2C0Fu },  /* 1333BE */
    { 0x626030u, 0x6260C0u, 0x0u, 0x00FFu },   /* 1333F2 */
    { 0x6260F0u, 0x6261D0u, 0x0u, 0x00FFu },   /* 133426 */
    { 0x626230u, 0x6262C0u, 0x0u, 0xBBBBu },   /* 13345A */
    { 0x6262F0u, 0x6263D0u, 0x0u, 0xBBBBu },   /* 13348E */
    { 0x627430u, 0x6275D0u, 0x0u, 0x0300u },   /* 1334C2 */
};

/* A5-0x6104 == 3 (1335DE) */
static const ea_fill_t fill_case3[] = {
    { 0x62B030u, 0x62B1D0u, 0x0u, 0x3002u },   /* 1335DE */
    { 0x62B230u, 0x62B3D0u, 0x0u, 0x3004u },   /* 133612 */
    { 0x62B430u, 0x62B5D0u, 0x0u, 0x300Du },   /* 133646 */
    { 0x62B630u, 0x62B7D0u, 0x0u, 0x300Bu },   /* 13367A */
};

/* A5-0x6104 == 4 (1336B2) */
static const ea_fill_t fill_case4[] = {
    { 0x62B030u, 0x62B1D0u, 0x0u, 0x3001u },   /* 1336B2 */
    { 0x62B230u, 0x62B3D0u, 0x0u, 0x3004u },   /* 1336E6 */
    { 0x62B430u, 0x62B5D0u, 0x0u, 0x3008u },   /* 13371A */
    { 0x62B630u, 0x62B7D0u, 0x0u, 0x300Cu },   /* 13374E */
};

/* anything else (13350A) */
static const ea_fill_t fill_other[] = {
    { 0x62B030u, 0x62B1D0u, 0x0u, 0x3002u },   /* 13350A */
    { 0x62B230u, 0x62B3D0u, 0x0u, 0x3004u },   /* 13353E */
    { 0x62B430u, 0x62B5D0u, 0x0u, 0x3008u },   /* 133572 */
    { 0x62B630u, 0x62B7D0u, 0x0u, 0x300Cu },   /* 1335A6 */
};

/* 1332C2: move.w d1,(a0)+ / dbra d0 */
static void ea_fill_up(const f3mem_t *m, uint32_t *pa0, uint32_t *pd0, uint32_t *pd1,
                       uint32_t base, uint16_t n, uint16_t v)
{
    uint32_t a0 = base, d0 = set_word(*pd0, n), d1 = set_word(*pd1, v);

    for (;;) {
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }
    *pa0 = a0;
    *pd0 = d0;
    *pd1 = d1;
}

/* 1332E8: move.w d1,-(a0) / dbra d0 */
static void ea_fill_down(const f3mem_t *m, uint32_t *pa0, uint32_t *pd0, uint32_t *pd1,
                         uint32_t base, uint16_t n, uint16_t v)
{
    uint32_t a0 = base, d0 = set_word(*pd0, n), d1 = set_word(*pd1, v);

    for (;;) {
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d1);
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }
    *pa0 = a0;
    *pd0 = d0;
    *pd1 = d1;
}

static void ea_fills(const f3mem_t *m, uint32_t *pa0, uint32_t *pd0, uint32_t *pd1,
                     const ea_fill_t *t, unsigned count, int backward)
{
    for (unsigned i = 0; i < count; ++i) {
        if (backward)
            ea_fill_down(m, pa0, pd0, pd1, t[i].down, t[i].n, t[i].v);
        else
            ea_fill_up(m, pa0, pd0, pd1, t[i].up, t[i].n, t[i].v);
    }
}

int Ea_1332BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint16_t flag = rd16(m, a5 - 0x7EC2u);
    int back = flag != 0u;

    /* 1332BA..1334F6: eleven blocks, each `tst.w -$7ec2(a5) ; bne`; the flag
     * is never written here, so every block takes the same side */
    ea_fills(m, &a0, &d0, &d1, fill_head, 11u, back);

    /* 1334F6: the stage word picks the tile-entry group */
    if (rd16(m, a5 - 0x6104u) == 3u) {             /* 1334FC beq */
        ea_fills(m, &a0, &d0, &d1, fill_case3, 4u, back);   /* 1335DE.. */
    } else if (rd16(m, a5 - 0x6104u) == 4u) {      /* 133506 beq */
        ea_fills(m, &a0, &d0, &d1, fill_case4, 4u, back);   /* 1336B2.. */
    } else {
        ea_fills(m, &a0, &d0, &d1, fill_other, 4u, back);   /* 13350A.. */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* 133782 rts */
    return 0;
}
