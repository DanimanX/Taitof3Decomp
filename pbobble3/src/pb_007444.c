/* ROM 0x007444: display 8 switch entries from A5-0x538 onto text tilemap RAM via 006F62, 005688, and 005702. */
#include "pb_auto.h"

int Pb_007444(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7] - 28u;
    uint32_t coord_ptr;
    uint16_t d5_w, d6_w, d7_w;

    r->a[7] = save_sp;                              /* 0x007444 movem.l d0-d1/d5-d7/a0/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[5]);
    wr32(m, save_sp + 12u, r->d[6]);
    wr32(m, save_sp + 16u, r->d[7]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[4]);

    r->a[4] = a5 - 0x0538u;                         /* 0x007448 lea.l -$538(a5), a4 */
    coord_ptr = rd32(m, a5 - 0x0562u);              /* 0x00744C movea.l -$562(a5), a0 */
    d5_w = (uint16_t)(rd16(m, coord_ptr) + 2u);     /* 0x007450, 0x007454 */
    d6_w = (uint16_t)(rd16(m, coord_ptr + 2u) + 1u);/* 0x007452, 0x007456 */
    r->a[0] = coord_ptr + 4u;
    r->d[5] = set_word(r->d[5], d5_w);
    r->d[6] = set_word(r->d[6], d6_w);
    d7_w = 7u;                                      /* 0x007458 move.w #$7, d7 */
    r->d[7] = set_word(r->d[7], d7_w);

    do {
        uint32_t tile_addr;
        uint16_t val_w;

        push_long(m, r, 0x00007460u);               /* 0x00745C bsr.w $6f62 */
        if (Pb_006F62(m, r) < 0) {
            return -1;
        }

        r->a[7] -= 8u;                              /* 0x007460 movem.l d5-d6, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[5]);
        wr32(m, r->a[7] + 4u, r->d[6]);

        push_word(m, r, 8u);                        /* 0x007464 move.w #$8, -(a7) */
        d6_w = (uint16_t)(d6_w << 7);               /* 0x007468 lsl.w #$7, d6 */
        d5_w = (uint16_t)((d5_w << 1) + d6_w);      /* 0x00746A..0x00746C */
        tile_addr = (uint32_t)(int32_t)(int16_t)d5_w + 0x0061C000u; /* 0x00746E..0x007470 */
        r->d[5] = tile_addr;
        r->d[6] = set_word(r->d[6], d6_w);
        push_long(m, r, tile_addr);                 /* 0x007476 move.l d5, -(a7) */
        push_long(m, r, rd32(m, r->a[0] + 8u));     /* 0x007478 move.l $8(a0), -(a7) */
        push_long(m, r, 0x00007482u);               /* 0x00747C jsr $5688.l */
        if (Pb_005688(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x007482 lea.l $a(a7), a7 */

        r->d[5] = rd32(m, r->a[7] + 0u);            /* 0x007486 movem.l (a7)+, d5-d6 */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        r->d[0] += 2u;                              /* 0x00748A addq.l #$2, d0 */
        val_w = rd16(m, r->a[4] + 6u);              /* 0x00748C move.w $6(a4), d1 */
        r->d[1] = set_word(r->d[1], val_w);
        if ((int16_t)val_w < 0) {                   /* 0x007490 bpl.w $7496 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((uint8_t)~(uint8_t)val_w); /* 0x007494 not.b d1 */
        }

        push_word(m, r, 8u);                        /* 0x007496 move.w #$8, -(a7) */
        push_long(m, r, r->d[0]);                   /* 0x00749A move.l d0, -(a7) */
        push_word(m, r, 8u);                        /* 0x00749C move.w #$8, -(a7) */
        push_long(m, r, r->d[1]);                   /* 0x0074A0 move.l d1, -(a7) */
        push_long(m, r, 0x000074A8u);               /* 0x0074A2 jsr $5702.l */
        if (Pb_005702(m, r) < 0) {
            return -1;
        }
        r->a[7] += 12u;                             /* 0x0074A8 lea.l $c(a7), a7 */

        r->d[0] += 2u;                              /* 0x0074AC addq.l #$2, d0 */
        d5_w = (uint16_t)r->d[5];
        d6_w = (uint16_t)(r->d[6] + 1u);            /* 0x0074AE addq.w #$1, d6 */
        r->d[6] = set_word(r->d[6], d6_w);
        r->a[4] += 0x10u;                           /* 0x0074B0 lea.l $10(a4), a4 */
        d7_w = (uint16_t)(d7_w - 1u);               /* 0x0074B4 dbra d7, $745c */
        r->d[7] = set_word(r->d[7], d7_w);
    } while (d7_w != 0xFFFFu);

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0074B8 movem.l (a7)+, d0-d1/d5-d7/a0/a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[5] = rd32(m, save_sp + 8u);
    r->d[6] = rd32(m, save_sp + 12u);
    r->d[7] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[4] = rd32(m, save_sp + 24u);
    r->a[7] = save_sp + 28u + 4u;                   /* 0x0074BC rts */
    return 0;
}
