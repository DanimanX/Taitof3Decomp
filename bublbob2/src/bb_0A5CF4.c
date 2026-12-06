/* ROM 0x0A5CF4: set the ending scroll position and load the third scene's sprites and text. */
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

/* ROM 0x0A5DDC: draw the text overlay and load the scene's sprites. */
static int draw_scene(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d[8], sv_a[7], frame;
    int i;

    /* 0x0A5DDC movem.l d0-d7/a0-a6,-(a7): D0 at SP-60 ... A6 at SP-4. */
    for (i = 0; i < 8; i++)
        sv_d[i] = r->d[i];
    for (i = 0; i < 7; i++)
        sv_a[i] = r->a[i];
    r->a[7] -= 60u;
    frame = r->a[7];
    for (i = 0; i < 8; i++)
        wr32(m, frame + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 7; i++)
        wr32(m, frame + 32u + (uint32_t)i * 4u, sv_a[i]);

    push_long(m, r, 0x0A5FC4u);                  /* 0x0A5DE0 */
    push_long(m, r, 0x0A5DEAu);                     /* 0x0A5DE4 */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0A5DEA */
    r->a[7] += 60u;                                /* 0x0A5DEE movem.l (a7)+,d0-d7/a0-a6 */
    for (i = 0; i < 8; i++)
        r->d[i] = sv_d[i];
    for (i = 0; i < 7; i++)
        r->a[i] = sv_a[i];

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5DF2 */
    r->a[1] = 0x0A64C8u;                         /* 0x0A5DF6 */
    /* 0x0A5DFA: nop. */
    push_long(m, r, 0x0A5E00u);                   /* 0x0A5DFC */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5E00 */
    return 0;
}

int Bb_0A5CF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7D6Cu, 0x100u);                  /* 0x0A5CF4 */
    if (rd16(m, 0x0FFFFEu) != 1u)                   /* 0x0A5CFA-0x0A5D02 */
        return draw_scene(m, r);

    /* 0x0A5D06 (no capture reaches it yet, not counted). */
    r->a[2] = a5 - 0x6B78u;                        /* 0x0A5D06 */
    r->a[1] = 0x0A63CEu;                         /* 0x0A5D0A */
    /* 0x0A5D0E: nop. */
    push_long(m, r, 0x0A5D14u);                   /* 0x0A5D10 */
    load_sprites(m, r);
    r->a[7] += 4u;                                 /* 0x0A5D14 */
    return 0;
}
