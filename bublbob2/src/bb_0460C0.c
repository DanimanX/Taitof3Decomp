/* ROM 0x0460C0: draw digit record via Bb_0062D4_draw using value in D0, set
 * A5+0x2200=1 and A5+0x2202=3, and update the bounce/hold attachment sprite. */
#include "bb_auto.h"

int Bb_0460C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t d0;

    r->a[7] -= 4u; wr32(m, r->a[7], 0x004065BCu); /* 0x0460C0 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0000620Cu); /* 0x0460C6 */
    push_word(m, r, 8u);                       /* 0x0460CC */
    r->a[7] -= 4u; wr32(m, r->a[7], r->d[0]);  /* 0x0460D0 */
    push_word(m, r, 0x001Cu);                  /* 0x0460D2 */
    push_long(m, r, 0x000460DCu);              /* 0x0460D6 jsr 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                            /* 0x0460DC lea $10(a7),a7 */
    wr8(m, a5 + 0x2200u, 1u);                  /* 0x0460E0 */
    wr8(m, a5 + 0x2202u, 3u);                  /* 0x0460E6 */

    if (rd8(m, a5 + 0x2200u) == 2u) {          /* 0x0460EC -> 0x046182 (no capture reaches it yet, not counted) */
        wr8(m, a4, 0x84u);                     /* 0x046182 */
        wr16(m, a4 + 6u, (uint16_t)(rd16(m, a3 + 6u) - 0x3Cu)); /* 0x046186-0x04618C */
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a3 + 0x0Au) - 0x10u)); /* 0x046192-0x046198 */
        wr16(m, a4 + 4u, 0x1170u);             /* 0x04619E */
        wr8(m, a4 + 0x0Eu, 0u);                /* 0x0461A4 */
        wr16(m, a6 + 0x10u, 0u);               /* 0x0461AA */
        wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 1u)); /* 0x0461B0-0x0461B6 */
        d0 = (rd8(m, a3) & 0x02u) ? 0xFFFFFFFFu : 0u; /* 0x0461BA */
        d0 = set_word(d0, (uint16_t)(rd16(m, 0x00046180u + (uint32_t)(int32_t)(int16_t)d0 * 2u) + 4u)); /* 0x0461BE-0x0461C2 */
        r->d[0] = d0;
        wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + (uint16_t)d0)); /* 0x0461C4 */
        {
            uint8_t c = (uint8_t)(rd8(m, a5 + 0x2201u) - 1u); /* 0x0461C8 */
            wr8(m, a5 + 0x2201u, c);
            if (c == 0u)                       /* 0x0461CC */
                wr8(m, a5 + 0x2200u, 0xFFu);   /* 0x0461CE */
        }
        r->a[7] += 4u;                         /* 0x0461D4 rts */
        return 0;
    }

    wr8(m, a4, 0x84u);                         /* 0x0460F6 */
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a3 + 6u) - 0x3Cu)); /* 0x0460FA-0x046100 */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a3 + 0x0Au) - 0x10u)); /* 0x046106-0x04610C */
    wr16(m, a4 + 4u, 0x1170u);                 /* 0x046112 */
    wr8(m, a4 + 0x0Eu, 0u);                    /* 0x046118 */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x04611E */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 1u)); /* 0x046124-0x04612A */
    {
        uint16_t v = (uint16_t)(rd16(m, a5 + 0x21FCu) + 0x80u); /* 0x04612E */
        uint16_t w0;

        wr16(m, a5 + 0x21FCu, v);
        w0 = (uint16_t)(v + rd16(m, a5 + 0x21FEu)); /* 0x046134-0x046138 */
        d0 = set_word(r->d[0], w0);
        if ((w0 & 0x8000u) == 0u) {            /* 0x04613C bmi $46164 */
            uint16_t w1 = (uint16_t)((int16_t)(uint16_t)(-(int16_t)v) >> 1); /* 0x046142-0x046148 */
            uint8_t b = (uint8_t)(rd8(m, a5 + 0x2202u) - 1u); /* 0x04614A */
            int reload = 0;

            w0 = (uint16_t)((int16_t)(uint16_t)(-(int16_t)w0) >> 1); /* 0x04613E-0x046140 */
            d0 = set_word(d0, w0);
            r->d[1] = set_word(r->d[1], w1);
            wr8(m, a5 + 0x2202u, b);
            if ((b & 0x80u) != 0u) {           /* 0x04614E bmi $46156 */
                reload = 1;
            } else {
                wr16(m, a5 + 0x21FCu, w1);     /* 0x046150 */
                if (w1 == 0u)                  /* 0x046154 bne $46164 */
                    reload = 1;
            }
            if (reload) {
                d0 = 0u;                       /* 0x046156 moveq #0,d0 */
                wr8(m, a5 + 0x2200u, 2u);      /* 0x046158 */
                wr8(m, a5 + 0x2201u, 0x78u);   /* 0x04615E */
            }
        }
        wr16(m, a5 + 0x21FEu, (uint16_t)d0);   /* 0x046164 */
        d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x046168 */
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + (uint16_t)d0)); /* 0x04616A */
    }
    d0 = (rd8(m, a3) & 0x02u) ? 0xFFFFFFFFu : 0u; /* 0x04616E */
    d0 = set_word(d0, (uint16_t)(rd16(m, 0x00046180u + (uint32_t)(int32_t)(int16_t)d0 * 2u) + 4u)); /* 0x046172-0x046176 */
    r->d[0] = d0;
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + (uint16_t)d0)); /* 0x046178 */
    r->a[7] += 4u;                             /* 0x0461D4 rts */
    return 0;
}
