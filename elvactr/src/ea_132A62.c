/* ROM 0x132A62: 1/4-rate countdown of the A5+0x34FC timer with the two
 * player "hold both" escape checks, and when A5-0x60FC is armed it repaints
 * the 0x6274/0x62B0 grid with the five 0x100/0x1002/0x1004/0x1008/0x100C words. */
#include "ea_auto.h"

int Ea_132A62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    if ((int16_t)rd16(m, a5 + 0x34FCu) >= 0x003C) {   /* 0x132A62 blt.w */
        if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0) {    /* 0x132A6C btst.b #0 */
            d0 = (r->d[0] & 0xFFFF0000u) |
                 (uint8_t)(~(uint8_t)rd8(m, a5 - 0x7F48u));
            d0 = set_word(d0, (uint16_t)(d0 & 0x0030u)); /* 0x132A7C andi.w */
            r->d[0] = d0;
            if ((d0 & 0xFFFFu) != 0) {                /* 0x132A80 beq */
                wr16(m, a5 + 0x34FCu, 0x7FFEu);       /* 0x132A84 */
                wr16(m, a5 - 0x60FCu, 0x0001u);       /* 0x132A8A */
            }
        }
        if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0) {    /* 0x132A90 btst.b #1 */
            d0 = (r->d[0] & 0xFFFF0000u) |
                 (uint8_t)(~(uint8_t)rd8(m, a5 - 0x7F44u));
            d0 = set_word(d0, (uint16_t)(d0 & 0x0030u)); /* 0x132AA0 andi.w */
            r->d[0] = d0;
            if ((d0 & 0xFFFFu) != 0) {                /* 0x132AA4 beq */
                wr16(m, a5 + 0x34FCu, 0x7FFEu);       /* 0x132AA8 */
                wr16(m, a5 - 0x60FCu, 0x0001u);       /* 0x132AAE */
            }
        }
    }

    d0 = set_word(r->d[0], rd16(m, a5 - 0x6106u));    /* 0x132AB4 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x0003u));      /* 0x132AB8 andi.w #3 */
    r->d[0] = d0;
    if ((d0 & 0xFFFFu) == 0)                          /* 0x132ABC bne.w */
        wr16(m, a5 + 0x34FCu, (uint16_t)(rd16(m, a5 + 0x34FCu) - 1u));

    if (rd16(m, a5 - 0x60FCu) == 0) {                 /* 0x132AC4 beq.w */
        r->a[7] += 4u;                                /* 0x132BD8 rts */
        return 0;
    }

    {
        uint32_t sp = r->a[7] - 12u;                  /* 0x132ACC movem.l */
        uint32_t d1 = r->d[1], a0;

        r->a[7] = sp;
        wr32(m, sp + 0u, r->d[0]);
        wr32(m, sp + 4u, d1);
        wr32(m, sp + 8u, r->a[0]);

        d1 = 0u;
        if (rd16(m, a5 - 0x7EC2u) == 0) {             /* 0x132AD0 bne.w */
            a0 = 0x627430u;                           /* 0x132AD8 */
            wr16(m, a0, 0x0100u); a0 += 2u;           /* 0x132AE6 dbra d0=0 */
            wr16(m, a0, 0x0100u); a0 += 2u;
        } else {
            a0 = 0x6275D0u;                           /* 0x132AF0 */
            a0 -= 2u; wr16(m, a0, 0x0100u);
            a0 -= 2u; wr16(m, a0, 0x0100u);
        }
        if (rd16(m, a5 - 0x7EC2u) == 0) {             /* 0x132B04 */
            a0 = 0x62B030u;                           /* 0x132B0C */
            wr16(m, a0, 0x1002u); a0 += 2u;
            wr16(m, a0, 0x1002u); a0 += 2u;
        } else {
            a0 = 0x62B1D0u;                           /* 0x132B24 */
            a0 -= 2u; wr16(m, a0, 0x1002u);
            a0 -= 2u; wr16(m, a0, 0x1002u);
        }
        if (rd16(m, a5 - 0x7EC2u) == 0) {             /* 0x132B38 */
            a0 = 0x62B230u;                           /* 0x132B40 */
            wr16(m, a0, 0x1004u); a0 += 2u;
            wr16(m, a0, 0x1004u); a0 += 2u;
        } else {
            a0 = 0x62B3D0u;                           /* 0x132B58 */
            a0 -= 2u; wr16(m, a0, 0x1004u);
            a0 -= 2u; wr16(m, a0, 0x1004u);
        }
        if (rd16(m, a5 - 0x7EC2u) == 0) {             /* 0x132B6C */
            a0 = 0x62B430u;                           /* 0x132B74 */
            wr16(m, a0, 0x1008u); a0 += 2u;
            wr16(m, a0, 0x1008u); a0 += 2u;
        } else {
            a0 = 0x62B5D0u;                           /* 0x132B8C */
            a0 -= 2u; wr16(m, a0, 0x1008u);
            a0 -= 2u; wr16(m, a0, 0x1008u);
        }
        if (rd16(m, a5 - 0x7EC2u) == 0) {             /* 0x132BA0 */
            a0 = 0x62B630u;                           /* 0x132BA8 */
            wr16(m, a0, 0x100Cu); a0 += 2u;
            wr16(m, a0, 0x100Cu); a0 += 2u;
        } else {
            a0 = 0x62B7D0u;                           /* 0x132BC0 */
            a0 -= 2u; wr16(m, a0, 0x100Cu);
            a0 -= 2u; wr16(m, a0, 0x100Cu);
        }

        r->d[0] = rd32(m, sp + 0u);                   /* 0x132BD4 movem.l (a7)+ */
        r->d[1] = rd32(m, sp + 4u);
        r->a[0] = rd32(m, sp + 8u);
        r->a[7] = sp + 12u;
    }
    r->a[7] += 4u;                                    /* 0x132BD8 rts */
    return 0;
}
