/* ROM 0x06BE72: spawn up to 4 type-0x62 projectiles/bits from active,
 * undamaged slots at A4+0x140 that are within the visible playfield bounds,
 * returning D0 = 0 on completion or 1 if paused/pool full. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a full-size 0x180-byte object slot from 0x414208..0x418A08. */
static void alloc_object(const f3mem_t *m, f3regs_t *r)
{
    uint32_t toggle = r->a[5] + 0x6209u;
    uint8_t dir;

    push_long(m, r, r->d[7]);                       /* 0x03A3B8 move.l d7,-(a7) */
    dir = (uint8_t)~rd8(m, toggle);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, toggle, dir);
    r->a[1] = 0u;
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = 0x414208u + 0x180u * ((dir & 0x80u) != 0u ? 47u - i : i);
        if (rd16(m, slot) != 0u)
            continue;
        r->a[1] = slot;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x03904Cu + 4u * (uint32_t)(int16_t)r->d[3]));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x7FFu);
        wr16(m, slot + 0x26u, 0x7FFu);
        break;
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                  /* 0x03A42C rts */
}

int Gl_06BE72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d0b;
    uint32_t d6, a3;
    uint16_t d7w;

    /* 0x06BE72..0x06BE7A move.b -$34ef(a5),d0 ; andi.b #$3,d0 ; beq.w $6bf12 */
    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 3u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {
        r->d[0] = 1u;                               /* 0x06BF12 moveq #1,d0 */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06BE7E..0x06BE84 */
    d6 = rd32(m, a5 - 0x7F0Au);
    d7w = 3u;
    r->d[7] = 3u;
    a3 = a4 + 0x140u;

    for (;;) {
        /* 0x06BE88..0x06BE90 */
        if (rd16(m, a3) != 0u && rd16(m, a3 + 0x22u) == 0u) {
            uint32_t d0 = rd32(m, a3 + 8u);
            uint32_t d1 = rd32(m, a3 + 0xCu);
            uint32_t d2 = 0u;
            uint32_t d3 = 0x62u;
            uint32_t d4;

            /* 0x06BE9E..0x06BEB8 */
            if ((d7w & 1u) != 0u) {
                d4 = 0x00F00000u;
                d0 += 0x00000F00u;
            } else {
                d4 = 0x00900000u;
                d0 -= 0x00000F00u;
            }

            /* 0x06BEBE..0x06BED0 */
            d6 = (d6 >> 3) | (d6 << 29);
            d2 = ((uint8_t)((d6 & 7u) - 4u));
            d2 = (uint32_t)(uint16_t)(int16_t)(int8_t)d2 << 16;
            d4 = (d4 + d2) & 0x00FF0000u;

            /* 0x06BED6..0x06BEFC */
            r->a[0] = a3 + 8u;
            d2 = d0 - rd32(m, a5 - 0x2968u) + 0x7000u;
            if (d2 <= 0xE000u) {
                d2 = d1 + 0xA000u;
                if (d2 <= 0x14000u) {
                    r->d[0] = d0;
                    r->d[1] = d1;
                    r->d[2] = d2;
                    r->d[3] = d3;
                    r->d[4] = d4;
                    r->d[6] = d6;
                    r->d[7] = set_word(r->d[7], d7w);
                    r->a[3] = a3;
                    push_long(m, r, 0x0006BF04u);   /* 0x06BEFE jsr $3a3b8.l */
                    alloc_object(m, r);
                    if (r->a[1] == 0u) {            /* 0x06BF04 beq.b $6bf12 */
                        r->d[0] = 1u;
                        r->a[7] = sp + 4u;
                        return 0;
                    }
                    goto next_slot;
                }
            }
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
        }
    next_slot:
        a3 += 0x30u;                                /* 0x06BF06 */
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)                         /* 0x06BF0A dbra d7,$6be88 */
            break;
    }

    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[3] = a3;
    r->d[0] = 0u;                                   /* 0x06BF0E moveq #0,d0 */
    r->a[7] = sp + 4u;                              /* 0x06BF10 rts */
    return 0;
}
