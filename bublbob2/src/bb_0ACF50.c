/* ROM 0x0ACF50: item state 0x0E: animate palette/DMA via 0x0AF680 and 0x0AF716,
 * count down byte +0x27 (reloading 0x13 and incrementing +0x26), update target
 * player's sprite (+4) from table 0x0AD058, and at +0x26 >= 0x0A dispatch via
 * jump table 0x0AD048[(A4+0x22 - 0xFA) & 3] (0x0ACFB6, 0x0ACFE6, 0x0AD010). */
#include "bb_auto.h"

static int line_a_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                                       /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                              /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                       /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                               /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                        /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);                    /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);                         /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                            /* 0x0EA2E2 rte */
    return 0;
}

/* ROM 0x0AF680: every 4th frame (A5-0x7FFE & 3 == 0), cycle A5+0x6CDF (0..3)
 * and queue a 4-word palette DMA copy to 0x4461E0 via Line-A 0xA01F. */
static int h_0AF680(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x7FFEu) & 3u); /* 0x0AF680..0x0AF684 */

    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u) {                                      /* 0x0AF688 bne */
        uint8_t idx = (uint8_t)(rd8(m, a5 + 0x6CDFu) + 1u);
        uint32_t a1;

        if ((int8_t)idx > 3)
            idx = 0u;
        wr8(m, a5 + 0x6CDFu, idx);
        d0 = idx;
        r->d[0] = set_word(r->d[0], d0);
        a1 = rd32(m, 0x000AF6C6u + (uint32_t)d0 * 4u);   /* 0x0AF69E */
        r->a[1] = a1;
        push_long(m, r, a1);
        push_long(m, r, 0x004461E0u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (line_a_a01f(m, r, 0x000AF6C0u) < 0)
            return -1;
        r->a[7] += 0x10u;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AF716: every 4th frame cycle A5+0x6CE1 (0..8) -> 0x446E44 (9 words),
 * and every 16th frame cycle A5+0x6CE0 (0..2) -> 0x446E38 (3 words) via 0xA01F. */
static int h_0AF716(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x7FFEu) & 3u);

    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u) {
        uint8_t idx = (uint8_t)(rd8(m, a5 + 0x6CE1u) + 1u);
        uint32_t a1;

        if ((int8_t)idx > 8)
            idx = 0u;
        wr8(m, a5 + 0x6CE1u, idx);
        d0 = idx;
        r->d[0] = set_word(r->d[0], d0);
        a1 = rd32(m, 0x000AF7A0u + (uint32_t)d0 * 4u);   /* 0x0AF734 */
        r->a[1] = a1;
        push_long(m, r, a1);
        push_long(m, r, 0x00446E44u);
        push_word(m, r, 9u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (line_a_a01f(m, r, 0x000AF756u) < 0)
            return -1;
        r->a[7] += 0x10u;
    }
    d0 = (uint16_t)(rd16(m, a5 - 0x7FFEu) & 0x0Fu);
    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u) {
        uint8_t idx = (uint8_t)(rd8(m, a5 + 0x6CE0u) + 1u);
        uint32_t a1;

        if ((int8_t)idx > 2)
            idx = 0u;
        wr8(m, a5 + 0x6CE0u, idx);
        d0 = idx;
        r->d[0] = set_word(r->d[0], d0);
        a1 = rd32(m, 0x000AF7C4u + (uint32_t)d0 * 4u);   /* 0x0AF778 */
        r->a[1] = a1;
        push_long(m, r, a1);
        push_long(m, r, 0x00446E38u);
        push_word(m, r, 3u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (line_a_a01f(m, r, 0x000AF79Au) < 0)
            return -1;
        r->a[7] += 0x10u;
    }
    r->a[7] += 4u;
    return 0;
}

int Bb_0ACF50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t b27;

    push_long(m, r, 0x000ACF54u);                        /* 0x0ACF50 bsr 0x0AF680 */
    if (h_0AF680(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ACF58u);                        /* 0x0ACF54 bsr 0x0AF716 */
    if (h_0AF716(m, r) < 0)
        return -1;
    b27 = rd8(m, a4 + 0x27u);                            /* 0x0ACF58 subq.b #1,$27(a4) */
    wr8(m, a4 + 0x27u, (uint8_t)(b27 - 1u));
    if (b27 == 0u) {                                     /* 0x0ACF5C bcc */
        uint8_t b26;

        wr8(m, a4 + 0x27u, 0x13u);                       /* 0x0ACF5E */
        b26 = (uint8_t)(rd8(m, a4 + 0x26u) + 1u);        /* 0x0ACF64 */
        wr8(m, a4 + 0x26u, b26);
        if ((int8_t)b26 < 0x0A) {                        /* 0x0ACF68 cmpi.b #$a ; bge */
            uint16_t d0, d1;
            uint32_t a1, a2;

            d0 = (uint16_t)(rd8(m, a5 + 0x6CE7u) & 1u);  /* 0x0ACF70..0x0ACF74 (high byte of d0.w is 0 from h_0AF716) */
            r->d[0] = set_word(r->d[0], d0);
            a1 = rd32(m, 0x000AC7C0u + (uint32_t)d0 * 4u); /* 0x0ACF78 */
            r->a[1] = a1;
            d1 = (uint16_t)((rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)) & 0x0Fu); /* 0x0ACF7E..0x0ACF86 */
            r->d[1] = set_word(r->d[1], d1);
            d0 = (uint16_t)(b26 & 0x0Fu);                /* 0x0ACF8A..0x0ACF8E */
            r->d[0] = set_word(r->d[0], d0);
            a2 = rd32(m, 0x000AD058u + (uint32_t)d0 * 4u); /* 0x0ACF92 */
            r->a[2] = a2;
            wr16(m, a1 + 4u, rd16(m, a2 + (uint32_t)d1 * 2u)); /* 0x0ACF98 */
        } else {
            uint16_t d3;
            uint32_t target;

            wr8(m, a5 + 0x6CF3u, 0u);                    /* 0x0ACFA0 */
            d3 = (uint16_t)((rd16(m, a4 + 0x22u) - 0x00FAu) & 3u); /* 0x0ACFA4..0x0ACFAC */
            r->d[3] = set_word(r->d[3], d3);
            target = rd32(m, 0x000AD048u + (uint32_t)d3 * 4u); /* 0x0ACFB0 */
            if (target == 0x000ACFB6u) {
                uint32_t d1 = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x00F6u) - 1u));
                uint32_t d0;

                d1 <<= 2;                                /* 0x0ACFBC lsl.l #2,d1 */
                d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x28u); /* 0x0ACFBE */
                d0 = set_word(d0, (uint16_t)((d0 & 3u) + (d1 & 0xFFFFu))); /* 0x0ACFC2..0x0ACFC6 */
                r->d[1] = d1;
                r->d[0] = d0;
                wr16(m, a5 + 0x0102u,
                     rd16(m, 0x000469F6u + (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 2))); /* 0x0ACFC8 */
                wr8(m, a5 + 0x01F6u, 1u);                /* 0x0ACFD2 */
                wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0ACFD8 */
                wr8(m, a4 + 0x24u, 0x1Bu);               /* 0x0ACFDE */
            } else if (target == 0x000ACFE6u) {
                uint16_t d1 = (uint16_t)((rd16(m, a5 + 0x00F6u) - 1u) & 0x1Fu); /* 0x0ACFE6..0x0ACFEC */

                r->d[1] = set_word(r->d[1], d1);
                wr16(m, a5 + 0x0104u, rd16(m, 0x000AD118u + (uint32_t)d1 * 2u)); /* 0x0ACFF0 */
                wr8(m, a5 - 0x326Eu, 0xFFu);             /* 0x0ACFF8 */
                wr8(m, a5 + 0x01F6u, 1u);                /* 0x0ACFFC */
                wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0AD002 */
                wr8(m, a4 + 0x24u, 0x1Bu);               /* 0x0AD008 */
            } else {
                uint32_t d1 = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x00F6u) - 1u));
                uint32_t d0;

                d1 <<= 2;                                /* 0x0AD016 lsl.l #2,d1 */
                d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x28u); /* 0x0AD018 */
                d0 = set_word(d0, (uint16_t)((d0 & 3u) + (d1 & 0xFFFFu))); /* 0x0AD01C..0x0AD020 */
                r->d[1] = d1;
                r->d[0] = d0;
                wr16(m, a5 + 0x0102u,
                     rd16(m, 0x000469F6u + (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 2))); /* 0x0AD022 */
                wr16(m, a5 + 0x0104u, 0u);               /* 0x0AD02C */
                wr8(m, a5 - 0x326Eu, 0u);                /* 0x0AD030 */
                wr8(m, a5 + 0x01F6u, 1u);                /* 0x0AD034 */
                wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0AD03A */
                wr8(m, a4 + 0x24u, 0x1Bu);               /* 0x0AD040 */
            }
        }
    }
    r->a[7] += 4u;                                       /* 0x0ACF9E/0x0ACFE4/0x0AD00E/0x0AD046 rts */
    return 0;
}
