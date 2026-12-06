/* ROM 0x0A5CD8: draw the second ending scene's text and load its sprite list. */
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

/* ROM 0x0A5DB6: draw the text overlay and load the scene's sprites. */
static int draw_scene(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A5DB6 movem.l d0-d7/a0-a6,-(a7): D0 at SP-60 ... A6 at SP-4. */
    push_movem(m, r, 0x7FFFu);
    push_long(m, r, 0x0A5F76u);                  /* 0x0A5DBA */
    push_long(m, r, 0x0A5DC4u);                     /* 0x0A5DBE */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A5DC4 adda.w #$4,a7 */
    /* 0x0A5DC8 movem.l (a7)+,d0-d7/a0-a6 restores from the frame base
     * (SP before the 60-byte pop), D0 at the lowest address. */
    {
        uint32_t fb = r->a[7];

        for (unsigned i = 0; i < 8; ++i)
            r->d[i] = rd32(m, fb + 4u * i);
        for (unsigned i = 0; i < 7; ++i)
            r->a[i] = rd32(m, fb + 32u + 4u * i);
        r->a[7] = fb + 60u;
    }

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5DCC */
    r->a[1] = 0x0A63ACu;                         /* 0x0A5DD0 */
    /* 0x0A5DD4: nop. */
    push_long(m, r, 0x0A5DDAu);                   /* 0x0A5DD6 */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5DDA */
    return 0;
}

int Bb_0A5CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, 0x0FFFFEu) != 1u)                   /* 0x0A5CD8-0x0A5CE0 */
        return draw_scene(m, r);

    /* 0x0A5CE4 (no capture reaches it yet, not counted). */
    r->a[2] = a5 - 0x6B78u;                        /* 0x0A5CE4 */
    r->a[1] = 0x0A62A2u;                         /* 0x0A5CE8 */
    /* 0x0A5CEC: nop. */
    push_long(m, r, 0x0A5CF2u);                   /* 0x0A5CEE */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5CF2 */
    return 0;
}
