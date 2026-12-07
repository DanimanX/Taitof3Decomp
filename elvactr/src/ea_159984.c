/* ROM 0x159984: start the "laser sensor" chain hanging off A2 (the three
 * 0x24-byte sub-records at A2+2), pull the tile under the object to snap
 * A4+0x4A to it, copy the ROM template at 0x159BDA (or 0x159B04 when the snap
 * happened) into the first sub-record, then run the 0x159E44 effects. */
#include "ea_auto.h"

/* ROM 0x0BD9F2 off-map exit (0x0BD9BC): move.w #$7FFF,d0 / movea.l
 * #$0BD5AE,a0. The accepted Ea_0BD9F2 uses 0x8000 there, a path its own
 * capture never reached, so detect the two bound checks here and only
 * delegate the in-map probe. */
static void h_bd9f2(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    const uint32_t a5 = r->a[5];
    uint16_t x = (uint16_t)r->d[0], y = (uint16_t)r->d[1];
    uint16_t row = (uint16_t)((int16_t)(uint16_t)(y - rd16(m, a5 + 0x099Au)) >> 1);
    int off = row >= rd16(m, a5 + 0x099Eu);

    if (!off) {
        uint16_t col = (uint16_t)((int16_t)(uint16_t)(x - rd16(m, a5 + 0x0998u)) >> 2);

        off = col >= rd16(m, a5 + 0x099Cu);
    }
    if (off) {
        r->d[0] = set_word(r->d[0], 0x7FFFu);           /* 0x0BD9BC */
        r->a[0] = 0x000BD5AEu;                          /* 0x0BD9C0 */
        return;
    }
    push_long(m, r, ret);
    Ea_0BD9F2(m, r);
}

int Ea_159984(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a2 = r->a[2], a4 = r->a[4];
    uint32_t a1, a3;
    uint16_t d0, d1;

    d1 = 0u;                                             /* 0x159984 move.w #0 */
    a1 = a2 + 2u;                                        /* 0x159988 */
    r->a[1] = a1;
    do {                                                 /* 0x15998C..0x1599A2 */
        wr16(m, a1 + 0u, 0u);
        wr16(m, a1 + 2u, 0u);
        wr16(m, a1 + 6u, 0u);
        a1 += 0x24u;
        d1 = (uint16_t)(d1 - 1u);                        /* dbra d1 */
    } while (d1 != 0xFFFFu);

    a3 = 0x00159BDAu;                                    /* 0x1599A6 lea */
    r->a[3] = a3;
    d1 = rd16(m, a4 + 0x4Au);                            /* 0x1599AA */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));    /* 0x1599AE */
    r->d[1] = set_word(r->d[1], d1);
    h_bd9f2(m, r, 0x001599B8u);                          /* 0x1599B2 jsr */
    d0 = (uint16_t)((uint16_t)r->d[0] - 4u);             /* 0x1599B8 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x4Au))      /* 0x1599BA bgt */
        goto L_1599CC;
    d0 = (uint16_t)(d0 + 4u);                            /* 0x1599C2 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 0x4Au, d0);                             /* 0x1599C4 */
    a3 = 0x00159B04u;                                    /* 0x1599C8 lea */
    r->a[3] = a3;

L_1599CC:
    a1 = 0x001595E8u;                                    /* 0x1599CC */
    wr16(m, a2 + 0x5B0u, rd16(m, a1));
    wr16(m, a2 + 0x5A6u, 0u);
    wr16(m, a2 + 0x5A8u, 0u);
    wr16(m, a2 + 0x5AEu, 0u);
    a1 = a2 + 2u;                                        /* 0x1599E6 */
    r->a[1] = a1;
    wr32(m, a2 + 0x5AAu, a1);
    wr16(m, a1 + 2u, 0u);                                /* 0x1599EE */
    wr16(m, a1 + 6u, 0u);                                /* 0x1599F4 */
    wr16(m, a1 + 0u, 0xFFFFu);                           /* 0x1599FA */
    wr16(m, a1 + 0x12u, 0u);                             /* 0x1599FE */
    wr16(m, a1 + 0x16u, rd16(m, a3));                    /* 0x159A04 */
    wr32(m, a1 + 0x0Eu, rd32(m, a3 + 2u));               /* 0x159A08 */
    wr16(m, a1 + 0x0Au, rd16(m, a3 + 6u));               /* 0x159A0E */
    wr16(m, a1 + 0x0Cu, rd16(m, a3 + 8u));               /* 0x159A14 */
    a3 += 0x10u;                                         /* 0x159A1A */
    r->a[3] = a3;
    wr32(m, a2 + 0x5A2u, a3);                            /* 0x159A1E */
    wr32(m, a2 + 0x5AAu, rd32(m, a2 + 0x5AAu) + 0x24u);  /* 0x159A22 addi.l */
    wr16(m, a2 + 0x5AEu, (uint16_t)(rd16(m, a2 + 0x5AEu) + 1u)); /* 0x159A2A */
    push_long(m, r, 0x00159A32u);                        /* 0x159A2E bsr */
    if (Ea_159E44(m, r) != 0) return -1;                                     /* 0x159E44 */
    r->a[7] = sp0 + 4u;                                  /* 0x159A32 rts */
    return 0;
}
