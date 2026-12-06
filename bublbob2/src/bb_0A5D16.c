/* ROM 0x0A5D16: reset the ending scroll position and load the fourth scene's sprites and text.
 * Fixed (round 3): 0x0A5E14 movem.l (a7)+,d0-d7/a0-a6 now reads the saved
 * block at the current SP before popping it (was read after the pop). */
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

/* ROM 0x0A5E02: draw the text overlay and load the scene's sprites. */
static int draw_scene(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A5E02 movem.l d0-d7/a0-a6,-(a7): D0 at SP-60 ... A6 at SP-4. */
    push_movem(m, r, 0x7FFFu);
    push_long(m, r, 0x0A6012u);                  /* 0x0A5E06 */
    push_long(m, r, 0x0A5E10u);                     /* 0x0A5E0A */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A5E10 adda.w #4,a7 */
    /* 0x0A5E14 movem.l (a7)+,d0-d7/a0-a6: read the saved block from the
     * current SP (D0 at the lowest address), then pop it. */
    for (unsigned i = 0; i < 8; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 7; ++i)
        r->a[i] = rd32(m, r->a[7] + 32u + 4u * i);
    r->a[7] += 60u;

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5E18 */
    r->a[1] = 0x0A65D4u;                         /* 0x0A5E1C */
    /* 0x0A5E20: nop. */
    push_long(m, r, 0x0A5E26u);                   /* 0x0A5E22 */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5E26 */
    return 0;
}

int Bb_0A5D16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7D6Cu, 0u);                      /* 0x0A5D16 */
    if (rd16(m, 0x0FFFFEu) != 1u)                   /* 0x0A5D1C-0x0A5D24 */
        return draw_scene(m, r);

    /* 0x0A5D28 (no capture reaches it yet, not counted). */
    r->a[2] = a5 - 0x6B78u;                        /* 0x0A5D28 */
    r->a[1] = 0x0A64D2u;                         /* 0x0A5D2C */
    /* 0x0A5D30: nop. */
    push_long(m, r, 0x0A5D36u);                   /* 0x0A5D32 */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5D36 */
    return 0;
}
