/* ROM 0x134FCE: set the stage timer pair (A5+0x3626 = 2, A5+0x3628 = 0x3C),
 * repaint eight word blocks of the playfield/tile layers (A5-0x7EC2 picks the
 * fill direction and the value set), then if the stage word A5-0x6104 is 5
 * switch the timer to 0xD/0/0 and clear A5+0x3720. */
#include "ea_auto.h"

/* One `lea up|down,a0 / move.w #n,d0 / move.w #v,d1 / move.w d1,(a0)+|-(a0) /
 * dbra d0` group. */
typedef struct { uint32_t up, down; uint16_t n, v; } ea_fill_t;

static const ea_fill_t fill_tbl[] = {
    { 0x627430u, 0x627440u, 0x0u, 0x0300u },   /* 134FDA */
    { 0x627470u, 0x627574u, 0x0u, 0x0320u },   /* 13500E */
    { 0x6275A4u, 0x627594u, 0x0u, 0x0300u },   /* 135042 */
    { 0x6275C4u, 0x6275D0u, 0x0u, 0x0320u },   /* 135076 */
    { 0x62B030u, 0x62B1D0u, 0x0u, 0x3002u },   /* 1350AA */
    { 0x62B230u, 0x62B3D0u, 0x0u, 0x3004u },   /* 1350DE */
    { 0x62B430u, 0x62B5D0u, 0x0u, 0x3108u },   /* 135112 */
    { 0x62B630u, 0x62B7D0u, 0x0u, 0x300Cu },   /* 135146 */
};

/* 134FF0: move.w d1,(a0)+ / dbra d0 */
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

/* 135008: move.w d1,-(a0) / dbra d0 */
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

int Ea_134FCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    int back = rd16(m, a5 - 0x7EC2u) != 0u;

    wr16(m, a5 + 0x3626u, 0x0002u);               /* 134FCE */
    wr16(m, a5 + 0x3628u, 0x003Cu);               /* 134FD4 */

    /* 134FDA..13517A: eight blocks; the flag is never written, so they all
     * take the same side of their tst.w */
    for (unsigned i = 0; i < 8u; ++i) {
        if (back)
            ea_fill_down(m, &a0, &d0, &d1, fill_tbl[i].down, fill_tbl[i].n, fill_tbl[i].v);
        else
            ea_fill_up(m, &a0, &d0, &d1, fill_tbl[i].up, fill_tbl[i].n, fill_tbl[i].v);
    }

    /* 13517A: stage 5 gets a different timer and a cleared word */
    if (rd16(m, a5 - 0x6104u) == 5u) {
        wr16(m, a5 + 0x3626u, 0x000Du);           /* 135184 */
        wr16(m, a5 + 0x3628u, 0x0000u);           /* 13518A */
        wr16(m, a5 + 0x3720u, 0x0000u);           /* 135190 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                            /* 135196 rts */
    return 0;
}
