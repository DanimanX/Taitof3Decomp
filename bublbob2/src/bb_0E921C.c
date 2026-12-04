/* ROM 0x0E921C: initialize both sprite RAM pages and their write pointers. */
#include "bb_auto.h"

/* ROM 0x0EF1DC: fill the initial sprite records on both pages from one ROM record. */
static void fill_sprite_records(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x600030u;                                /* 0x0EF1DC lea */
    r->a[1] = 0x608030u;                                /* 0x0EF1E2 lea */
    for (unsigned i = 0; i < 4u; ++i)                  /* 0x0EF1E8 movem.l */
        r->d[1u + i] = rd32(m, 0x0EF1ECu + 0xBAu + 4u * i);

    for (unsigned count = 0x2Eu; count != 0u; --count) { /* 0x0EF1F0 / 0x0EF204 */
        for (unsigned i = 0; i < 4u; ++i)
            wr32(m, r->a[0] + 4u * i, r->d[1u + i]);   /* 0x0EF1F4 movem.l */
        for (unsigned i = 0; i < 4u; ++i)
            wr32(m, r->a[1] + 4u * i, r->d[1u + i]);   /* 0x0EF1F8 movem.l */
        r->a[0] += 0x10u;                               /* 0x0EF1FC adda.w */
        r->a[1] += 0x10u;                               /* 0x0EF200 adda.w */
    }
    r->d[0] |= 0xFFFFu;                                 /* 0x0EF204 dbra */
    r->a[7] += 4u;                                     /* 0x0EF208 rts */
}

/* ROM 0x0EF20A: select a header and copy it to both sprite RAM pages. */
static void load_sprite_headers(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0EF246u;                               /* 0x0EF20A lea */
    if (rd16(m, r->a[5] - 0x8000u) != 0u)             /* 0x0EF20E tst.w / 0x0EF212 beq */
        r->a[0] = 0x0EF276u;                           /* 0x0EF214 lea */
    r->a[1] = 0x600000u;                               /* 0x0EF218 lea */
    r->a[2] = 0x608000u;                               /* 0x0EF21E lea */

    for (unsigned count = 12u; count != 0u; --count) {  /* 0x0EF224 / 0x0EF22A */
        uint32_t word = rd32(m, r->a[0]);

        wr32(m, r->a[1], word);                        /* 0x0EF226 move.l */
        r->a[1] += 4u;
        wr32(m, r->a[2], word);                        /* 0x0EF228 move.l */
        r->a[0] += 4u;
        r->a[2] += 4u;
    }
    r->d[0] = 0xFFFFu;                                 /* 0x0EF22A dbra after moveq */
    r->a[7] += 4u;                                     /* 0x0EF22E rts */
}

/* ROM 0x0EF19E: clear sprite RAM, then reset the page headers and records. */
static int initialize_sprite_ram(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x600000u;                               /* 0x0EF19E lea */
    for (unsigned count = 0x8000u; count != 0u; --count) { /* 0x0EF1A4 / 0x0EF1AA */
        wr16(m, r->a[0], 0u);                          /* 0x0EF1A8 clr.w */
        r->a[0] += 2u;
    }
    r->d[0] |= 0xFFFFu;                                 /* 0x0EF1AA dbra */

    push_long(m, r, 0x000EF1B2u);                      /* 0x0EF1AE bsr.w */
    load_sprite_headers(m, r);
    push_long(m, r, 0x000EF1B6u);                      /* 0x0EF1B2 bsr.w */
    if (Bb_0EF230(m, r) < 0)
        return -1;
    push_long(m, r, 0x000EF1BAu);                      /* 0x0EF1B6 bsr.w */
    fill_sprite_records(m, r);

    wr16(m, 0x60002Au, rd16(m, r->a[5] - 0x7388u));    /* 0x0EF1BA move.w */
    wr16(m, 0x60802Au, rd16(m, r->a[5] - 0x7388u));    /* 0x0EF1C2 move.w */
    wr32(m, r->a[5] - 0x7390u, 0x603420u);             /* 0x0EF1CA move.l */
    wr32(m, r->a[5] - 0x738Cu, 0x60B420u);             /* 0x0EF1D2 move.l */
    r->a[7] += 4u;                                     /* 0x0EF1DA rts */
    return 0;
}

int Bb_0E921C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E9222u);                      /* 0x0E921C jsr */
    if (initialize_sprite_ram(m, r) < 0)
        return -1;
    r->pc = rd32(m, r->a[7]);                          /* 0x0E9222 rts */
    r->a[7] += 4u;
    return 0;
}
