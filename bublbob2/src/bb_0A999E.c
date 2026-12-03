/* ROM 0x0A999E: look up the current stage's bonus sparkle point-list pointer
 * from tables at 0x046A9E / 0x046D68 into A5+0x6A48 and initialize the
 * stage-clear bonus value via 0x0AB8F4. */
#include "bb_auto.h"

/* ROM 0x0AB8F4: compute stage-clear bonus value into A5+0x6CA8 from the
 * remaining stage timer A5+0x1A6 (or random table if A5+0x6EC2 / A5+0x6A63
 * is set) and clear those flags. */
static int h_0AB8F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d0, d1;

    wr32(m, a5 + 0x6CA8u, 0u);                          /* 0x0AB8F4 */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) & ~0x01u)); /* 0x0AB8F8 */
    if (rd8(m, a5 + 0x6EC2u) != 0u) {                   /* 0x0AB8FE */
        /* 0x0AB930 (no capture reaches it yet, not counted) */
        a1 = 0x000AB9C0u;
    } else if (rd8(m, a5 + 0x6A63u) != 0u) {            /* 0x0AB904 */
        /* 0x0AB936 (no capture reaches it yet, not counted) */
        a1 = 0x000AB9A8u;
    } else {
        a1 = 0x000AB958u;                               /* 0x0AB90A */
        d1 = rd16(m, a5 + 0x01A6u);                     /* 0x0AB90E-0x0AB910 */
        if (d1 > 0x0708u)                               /* 0x0AB914-0x0AB918 */
            d1 = 0x0708u;                               /* 0x0AB91A */
        d0 = 0x0708u - d1;                              /* 0x0AB91E-0x0AB924 */
        d1 = d0 % 0x3Cu;                                /* 0x0AB926 divu.l #$3c,d1:d0 */
        d0 = d0 / 0x3Cu;
        goto store;                                     /* 0x0AB92E */
    }
    /* 0x0AB93A dc.w $a014 -> 0x0EA2BC -> 0x0E9B1E (no capture reaches it yet, not counted) */
    {
        uint32_t sv_a6 = r->a[6];
        uint32_t frame_a6;
        uint32_t sp0 = r->a[7];
        r->a[7] -= 8u;
        wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
        wr32(m, r->a[7] + 2u, 0x000AB93Eu);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, sv_a6);
        frame_a6 = r->a[7];
        r->a[6] = frame_a6;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->d[0] = 0x00000014u;
        push_long(m, r, 0x000EA2DAu);
        if (Bb_0E9B1E(m, r) < 0)
            return -1;
        d0 = rd32(m, frame_a6 - 8u);
        r->a[0] = rd32(m, frame_a6 - 4u);
        r->a[6] = rd32(m, frame_a6);
        r->a[7] = sp0;
    }
    d1 = d0 % 10u;                                      /* 0x0AB93E divu.l #$a,d1:d0 */
    d0 = d1;                                            /* 0x0AB946 move.l d1,d0 */

store:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    wr16(m, a5 + 0x6CA8u, rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x0AB948 */
    wr8(m, a5 + 0x6EC2u, 0u);                           /* 0x0AB94E */
    wr8(m, a5 + 0x6A63u, 0u);                           /* 0x0AB952 */
    r->a[7] += 4u;                                      /* 0x0AB956 rts */
    return 0;
}

int Bb_0A999E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1, d2, a0;

    d1 = (uint16_t)(rd16(m, a5 + 0x00F6u) - 1u);        /* 0x0A999E-0x0A99A6 */
    d1 <<= 4;                                           /* 0x0A99A8 lsl.l #4,d1 */
    d2 = (uint16_t)(rd16(m, a5 + 0x00F8u) - 1u);        /* 0x0A99AA-0x0A99AE */
    d2 = (d2 + d1) * 2u;                                /* 0x0A99B0-0x0A99B2 */
    a0 = 0x00046A9Eu + d2;                              /* 0x0A99B4-0x0A99BA */
    d2 = rd16(m, a0);                                   /* 0x0A99BC-0x0A99BE */
    d2 = (uint16_t)((d2 * 0x12u) + 0x0Cu);              /* 0x0A99C4-0x0A99C8 */
    a0 = 0x00046D68u + d2;                              /* 0x0A99CC-0x0A99D2 */
    wr32(m, a5 + 0x6A48u, rd32(m, a0));                 /* 0x0A99D4 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, 0x000A99DEu);                       /* 0x0A99D8 jsr $ab8f4 */
    if (h_0AB8F4(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0A99DE rts */
    return 0;
}
