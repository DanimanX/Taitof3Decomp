/* ROM 0x0A55D0: finish the credit timer animation and arm the falling sprite.
 *
 * Fixed (stack check): the move.l a2,-(a7) save at SP-4, its pop and the
 * routine's normal rts (SP += 8 total) are now modelled. */
#include "bb_auto.h"

int Bb_0A55D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_a2 = r->a[2];
    uint32_t state = a5 + 0x698Bu;
    uint32_t sprite = a5 - 0x6B58u;           /* 0x0A55DA */

    r->a[7] -= 4u;                            /* 0x0A55D0 move.l a2,-(a7) */
    wr32(m, r->a[7], sv_a2);

    if (rd8(m, state) == 1u) {                /* 0x0A55D2 / 0x0A55D8 */
        uint8_t timer = (uint8_t)(rd8(m, sprite + 0x14u) - 1u);

        wr8(m, sprite, 0x84u);                /* 0x0A55DE */
        wr8(m, sprite + 0x14u, timer);         /* 0x0A55E2 */
        if (timer == 0u) {                    /* 0x0A55E6 */
            uint32_t flags = a5 + 0x698Cu;
            uint16_t version = rd16(m, 0x0FFFFEu);
            uint16_t tile = 0xE0Fu;           /* 0x0A560C */

            wr16(m, sprite, 0u);              /* 0x0A55FA */
            wr8(m, state, 2u);                /* 0x0A55FC */
            sprite -= 0x20u;                  /* 0x0A5602 */
            wr8(m, flags, (uint8_t)(rd8(m, flags) & ~2u)); /* 0x0A5606 */
            if (version == 2u || (version == 3u && rd32(m, 0x33Cu) == 0u))
                tile = 0xE12u;               /* 0x0A5612 / 0x0A561A / 0x0A565A / 0x0A5662 */
            else if (version == 3u)
                tile = 0xE15u;               /* 0x0A561C / 0x0A5624 / 0x0A566E */
            wr16(m, sprite + 4u, tile);
            wr16(m, sprite + 6u, 0xA0u);      /* 0x0A5626 */
            wr16(m, sprite + 0xAu, 0xFFE0u);  /* 0x0A562C */
            wr8(m, sprite + 0xEu, rd8(m, a5 + 0x697Au)); /* 0x0A5632 */
            wr16(m, sprite + 0x12u, 0xAu);    /* 0x0A5638 */
            wr8(m, sprite + 0x18u, 1u);       /* 0x0A563E */
            wr16(m, a5 + 0x698Eu, 0x78u);    /* 0x0A5644 */
            wr8(m, flags, (uint8_t)(rd8(m, flags) | 8u)); /* 0x0A564A */
            wr16(m, sprite + 0x1Cu, 0xD0u);   /* 0x0A5650 */
        } else if (timer == 3u) {             /* 0x0A55E8 / 0x0A55EE */
            wr16(m, sprite + 4u, 0xE25u);     /* 0x0A55F0 */
        }
    }
    r->a[2] = sv_a2;                          /* 0x0A5658 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                            /* 0x0A5658 rts */
    return 0;
}
