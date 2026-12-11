/* ROM 0x0794BA: Spawn a symmetric pair of projectile objects up to 3 times. */
#include "gl_auto.h"

/* ROM 0x03A3B8: Allocate an object slot from alternating scan directions. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);

    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x002Fu;
        do {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
        } while (--d7 != 0xFFFFu);
    } else {
        a1 = 0x00414208u;
        d7 = 0x002Fu;
        do {
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x180u;
        } while (--d7 != 0xFFFFu);
    }

    if (found) {
        wr16(m, a1, d3);
        wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    } else {
        a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    r->a[1] = a1;
}

int Gl_0794BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t count = rd8(m, a4 + 0x76u);

    if (count < 3u) {                              /* 0x0794BA cmpi.b #$3, $76(a4); bcc.w $7951a */
        uint16_t w74 = rd16(m, a4 + 0x74u);
        uint8_t b;

        r->d[0] = rd32(m, a4 + 8u) + 0xFFFFF400u;  /* 0x0794C4..0x0794C8 */
        r->d[1] = rd32(m, a4 + 0xCu);              /* 0x0794CE */
        r->d[3] = set_word(r->d[3], 0x2Au);        /* 0x0794D2 */
        b = (uint8_t)(((uint8_t)w74 << 1) + 0x20u); /* 0x0794D6..0x0794DC */
        r->d[4] = ((((w74 & 0xFF00u) | b) << 16) & 0xFFFF0000u) | 2u; /* 0x0794E0..0x0794E2 */
        push_long(m, r, 0x000794ECu);              /* 0x0794E6 jsr $3a3b8.l */
        sub_03A3B8(m, r);

        r->d[0] = rd32(m, a4 + 8u) + 0xC00u;       /* 0x0794EC..0x0794F0 */
        r->d[1] = rd32(m, a4 + 0xCu);              /* 0x0794F6 */
        r->d[3] = set_word(r->d[3], 0x2Au);        /* 0x0794FA */
        b = (uint8_t)((uint8_t)(-(int8_t)((uint8_t)w74 << 1)) + 0x60u); /* 0x0794FE..0x079506 */
        r->d[4] = ((((w74 & 0xFF00u) | b) << 16) & 0xFFFF0000u) | 2u; /* 0x07950A..0x07950C */
        push_long(m, r, 0x00079516u);              /* 0x079510 jsr $3a3b8.l */
        sub_03A3B8(m, r);

        wr8(m, a4 + 0x76u, (uint8_t)(count + 1u)); /* 0x079516 addq.b #$1, $76(a4) */
    }

    wr8(m, a4 + 0x77u, 8u);                        /* 0x07951A move.b #$8, $77(a4) */
    r->a[7] += 4u;                                 /* 0x079520 rts */
    return 0;
}
