/* ROM 0x0ACF26: item state 0x0D: animate palette/DMA via 0x0AF680 and 0x0AF716
 * (Line-A 0xA01F -> 0x0ED85C), step object animation via 0x0431AE, and when
 * animation ends (bit 7 of +2) set timer +0x26 = 0x13 and switch to state 0x1A. */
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
        uint8_t idx = (uint8_t)(rd8(m, a5 + 0x6CDFu) + 1u); /* 0x0AF68A */
        uint32_t a1;

        if ((int8_t)idx > 3)                             /* 0x0AF68E..0x0AF694 */
            idx = 0u;                                    /* 0x0AF696 */
        wr8(m, a5 + 0x6CDFu, idx);
        d0 = idx;                                        /* 0x0AF69A (bits 15..8 already 0) */
        r->d[0] = set_word(r->d[0], d0);
        a1 = rd32(m, 0x000AF6C6u + (uint32_t)d0 * 4u);   /* 0x0AF69E */
        r->a[1] = a1;
        push_long(m, r, a1);                             /* 0x0AF6A4 */
        push_long(m, r, 0x004461E0u);                    /* 0x0AF6A6 */
        push_word(m, r, 4u);                             /* 0x0AF6AC */
        push_word(m, r, 4u);                             /* 0x0AF6B0 */
        push_word(m, r, 4u);                             /* 0x0AF6B4 */
        push_word(m, r, 4u);                             /* 0x0AF6B8 */
        if (line_a_a01f(m, r, 0x000AF6C0u) < 0)          /* 0x0AF6BC dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                                /* 0x0AF6C0 */
    }
    r->a[7] += 4u;                                       /* 0x0AF6C4 rts */
    return 0;
}

/* ROM 0x0AF716: every 4th frame cycle A5+0x6CE1 (0..8) -> 0x446E44 (9 words),
 * and every 16th frame cycle A5+0x6CE0 (0..2) -> 0x446E38 (3 words) via 0xA01F. */
static int h_0AF716(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x7FFEu) & 3u); /* 0x0AF716..0x0AF71A */

    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u) {                                      /* 0x0AF71E bne */
        uint8_t idx = (uint8_t)(rd8(m, a5 + 0x6CE1u) + 1u); /* 0x0AF720 */
        uint32_t a1;

        if ((int8_t)idx > 8)                             /* 0x0AF724..0x0AF72A */
            idx = 0u;                                    /* 0x0AF72C */
        wr8(m, a5 + 0x6CE1u, idx);
        d0 = idx;                                        /* 0x0AF730 */
        r->d[0] = set_word(r->d[0], d0);
        a1 = rd32(m, 0x000AF7A0u + (uint32_t)d0 * 4u);   /* 0x0AF734 */
        r->a[1] = a1;
        push_long(m, r, a1);                             /* 0x0AF73A */
        push_long(m, r, 0x00446E44u);                    /* 0x0AF73C */
        push_word(m, r, 9u);                             /* 0x0AF742 */
        push_word(m, r, 4u);                             /* 0x0AF746 */
        push_word(m, r, 4u);                             /* 0x0AF74A */
        push_word(m, r, 4u);                             /* 0x0AF74E */
        if (line_a_a01f(m, r, 0x000AF756u) < 0)          /* 0x0AF752 dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                                /* 0x0AF756 */
    }
    d0 = (uint16_t)(rd16(m, a5 - 0x7FFEu) & 0x0Fu);      /* 0x0AF75A..0x0AF75E */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u) {                                      /* 0x0AF762 bne */
        uint8_t idx = (uint8_t)(rd8(m, a5 + 0x6CE0u) + 1u); /* 0x0AF764 */
        uint32_t a1;

        if ((int8_t)idx > 2)                             /* 0x0AF768..0x0AF76E */
            idx = 0u;                                    /* 0x0AF770 */
        wr8(m, a5 + 0x6CE0u, idx);
        d0 = idx;                                        /* 0x0AF774 */
        r->d[0] = set_word(r->d[0], d0);
        a1 = rd32(m, 0x000AF7C4u + (uint32_t)d0 * 4u);   /* 0x0AF778 */
        r->a[1] = a1;
        push_long(m, r, a1);                             /* 0x0AF77E */
        push_long(m, r, 0x00446E38u);                    /* 0x0AF780 */
        push_word(m, r, 3u);                             /* 0x0AF786 */
        push_word(m, r, 4u);                             /* 0x0AF78A */
        push_word(m, r, 4u);                             /* 0x0AF78E */
        push_word(m, r, 4u);                             /* 0x0AF792 */
        if (line_a_a01f(m, r, 0x000AF79Au) < 0)          /* 0x0AF796 dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                                /* 0x0AF79A */
    }
    r->a[7] += 4u;                                       /* 0x0AF79E rts */
    return 0;
}

int Bb_0ACF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x000ACF2Au);                        /* 0x0ACF26 bsr 0x0AF680 */
    if (h_0AF680(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ACF2Eu);                        /* 0x0ACF2A bsr 0x0AF716 */
    if (h_0AF716(m, r) < 0)
        return -1;
    push_long(m, r, a4);                                 /* 0x0ACF2E pea (a4) */
    push_long(m, r, 0x000ACF36u);                        /* 0x0ACF30 jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0ACF36 */
    if (rd8(m, a4 + 2u) & 0x80u) {                       /* 0x0ACF3A */
        wr16(m, a4 + 0x26u, 0x0013u);                    /* 0x0ACF42 */
        wr8(m, a4 + 0x24u, 0x1Au);                       /* 0x0ACF48 */
    }
    r->a[7] += 4u;                                       /* 0x0ACF4E rts */
    return 0;
}
