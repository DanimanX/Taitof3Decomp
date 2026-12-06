/* ROM 0x0A5D38: set ending scroll and sprite offsets, then load the fifth scene's sprites and text.
 * Fix: 0x0A5E3A's movem.l (a7)+ pops from the frame base, not past it. */
#include "bb_auto.h"

/* ROM 0x0A5ED0: load 8-byte sprite records from A1 into entries at A2
 * spaced 0x20 apart. A tile word of 0xFFFF terminates the list. */
static void load_sprites(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = r->a[1], dst = r->a[2];
    uint16_t palette;

    for (;;) {                                    /* 0x0A5EF8 */
        wr8(m, dst, 0x84u);                        /* 0x0A5ED0 */
        wr16(m, dst + 4u, rd16(m, src));           /* 0x0A5ED4 */
        src += 2u;
        wr16(m, dst + 6u, rd16(m, src));           /* 0x0A5ED8 */
        src += 2u;
        wr16(m, dst + 0x0Au, rd16(m, src));        /* 0x0A5EDC */
        src += 2u;
        r->a[3] = 0x40E990u;                      /* 0x0A5EE0 */
        palette = rd16(m, src);                    /* 0x0A5EE6 */
        src += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | palette;
        wr8(m, dst + 0x0Eu,
            rd8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)palette)); /* 0x0A5EE8 */
        if (rd16(m, src) == 0xFFFFu)                /* 0x0A5EEE-0x0A5EF2 */
            break;
        dst += 0x20u;                              /* 0x0A5EF4 */
    }

    r->a[1] = src;
    r->a[2] = dst;
    r->a[7] += 4u;                                 /* 0x0A5EFA */
}

/* ROM 0x0A5E28: draw the text overlay and load the scene's sprites. */
static int draw_scene(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A5E28 movem.l d0-d7/a0-a6,-(a7): D0 at SP-60 ... A6 at SP-4. */
    push_movem(m, r, 0x7FFFu);
    push_long(m, r, 0x0A6060u);                  /* 0x0A5E2C */
    push_long(m, r, 0x0A5E36u);                     /* 0x0A5E30 */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A5E36 */
    /* 0x0A5E3A movem.l (a7)+,d0-d7/a0-a6: pop from the frame base (the old
     * code added 60 first, so it restored the words ABOVE the frame). */
    for (unsigned i = 0; i < 8; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
    for (unsigned i = 0; i < 7; ++i, r->a[7] += 4u)
        r->a[i] = rd32(m, r->a[7]);

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5E3E */
    r->a[1] = 0x0A670Cu;                         /* 0x0A5E42 */
    /* 0x0A5E46: nop. */
    push_long(m, r, 0x0A5E4Cu);                   /* 0x0A5E48 */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5E4C */
    return 0;
}

int Bb_0A5D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7D6Cu, 0x100u);                  /* 0x0A5D38 */
    wr16(m, a5 - 0x7D68u, 0x100u);                  /* 0x0A5D3E */
    r->a[2] = a5 - 0x6B78u;                         /* 0x0A5D44 */
    wr16(m, r->a[2] + 0x12u, 0xFFFBu);             /* 0x0A5D48 */
    r->a[2] += 0x20u;                               /* 0x0A5D4E */
    wr16(m, r->a[2] + 0x12u, 0xFFFBu);             /* 0x0A5D52 */
    if (rd16(m, 0x0FFFFEu) != 1u)                   /* 0x0A5D58-0x0A5D60 */
        return draw_scene(m, r);

    /* 0x0A5D64 (no capture reaches it yet, not counted). */
    r->a[2] = a5 - 0x6B78u;                        /* 0x0A5D64 */
    r->a[1] = 0x0A663Au;                         /* 0x0A5D68 */
    /* 0x0A5D6C: nop. */
    push_long(m, r, 0x0A5D72u);                   /* 0x0A5D6E */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5D72 */
    return 0;
}
