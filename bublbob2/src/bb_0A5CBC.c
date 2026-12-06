/* ROM 0x0A5CBC: draw the first ending scene's text and load its sprite list.
 * Fixed: 0x0A5ED0 pops its own return address (no extra pop in the caller) and the
 * 0x0A5D90 movem.l d0-d7/a0-a6 frame is written/restored at its real base. */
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

/* ROM 0x0A5D90: draw the text overlay and load the scene's sprites. */
static int draw_scene(const f3mem_t *m, f3regs_t *r)
{
    uint32_t mv;

    /* 0x0A5D90 movem.l d0-d7/a0-a6,-(a7): D0 at SP-60 ... A6 at SP-4. */
    push_movem(m, r, 0x7FFFu);
    mv = r->a[7];
    push_long(m, r, 0x0A5F28u);                  /* 0x0A5D94 pea */
    push_long(m, r, 0x0A5D9Eu);                  /* 0x0A5D98 jsr 0x005F16 */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0A5D9E adda.w #4,a7 */
    for (unsigned i = 0; i < 15; ++i) {          /* 0x0A5DA2 movem.l (a7)+,d0-d7/a0-a6 */
        uint32_t v = rd32(m, mv + 4u * i);
        if (i < 8)
            r->d[i] = v;
        else
            r->a[i - 8] = v;
    }
    r->a[7] = mv + 60u;

    r->a[2] = r->a[5] - 0x6B78u;                   /* 0x0A5DA6 */
    r->a[1] = 0x0A6280u;                         /* 0x0A5DAA */
    /* 0x0A5DAE: nop. */
    push_long(m, r, 0x0A5DB4u);                   /* 0x0A5DB0 bsr.w 0x0A5ED0 */
    load_sprites(m, r);
    r->a[7] += 4u;                                /* 0x0A5DB4 rts */
    return 0;
}

int Bb_0A5CBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, 0x0FFFFEu) != 1u)                   /* 0x0A5CBC-0x0A5CC4 */
        return draw_scene(m, r);

    /* 0x0A5CC8 (no capture reaches it yet, not counted). */
    r->a[2] = a5 - 0x6B78u;                        /* 0x0A5CC8 */
    r->a[1] = 0x0A6196u;                         /* 0x0A5CCC */
    /* 0x0A5CD0: nop. */
    push_long(m, r, 0x0A5CD6u);                   /* 0x0A5CD2 bsr.w 0x0A5ED0 */
    load_sprites(m, r);
    r->a[7] += 4u;                                /* 0x0A5CD6 rts */
    return 0;
}
