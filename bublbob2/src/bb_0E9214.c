/* ROM 0x0E9214: load the initial palette from ROM. */
#include "bb_auto.h"

/* ROM 0x0EDE8A: copy 0x2000 longwords into palette RAM. */
static void copy_palette(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0F505Au;             /* 0x0EDE8A lea */
    r->a[1] = 0x440000u;             /* 0x0EDE90 lea */
    for (unsigned count = 0x2000u; count != 0u; --count) { /* 0x0EDE96 / 0x0EDE9E */
        r->d[1] = rd32(m, r->a[0]);  /* 0x0EDE9A move.l */
        r->a[0] += 4u;
        wr32(m, r->a[1], r->d[1]);   /* 0x0EDE9C move.l */
        r->a[1] += 4u;
    }
    r->d[0] |= 0xFFFFu;              /* 0x0EDE9E dbra ends with D0.w = -1 */
    r->a[7] += 4u;                   /* 0x0EDEA2 rts */
}

/* ROM 0x0EDE84: call the palette copier. */
static void load_palette(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000EDE88u);    /* 0x0EDE84 bsr.w */
    copy_palette(m, r);
    r->a[7] += 4u;                   /* 0x0EDE88 rts */
}

int Bb_0E9214(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E921Au);    /* 0x0E9214 jsr */
    load_palette(m, r);
    r->pc = rd32(m, r->a[7]);        /* 0x0E921A rts */
    r->a[7] += 4u;
    return 0;
}
