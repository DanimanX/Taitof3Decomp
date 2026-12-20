/* ROM 0x054920: start the post-match presentation via 0x055870 (yields at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x055870: position the presentation graphics and queue the first palette. */
static int begin_presentation(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    /* 0x055870, 0x055874, 0x055878, 0x05587C */
    r->d[2] = set_word(r->d[2], rd16(m, base + 0x31D0u) - rd16(m, base + 0x616Au));
    r->d[3] = set_word(r->d[3], rd16(m, base + 0x31D4u) - rd16(m, base + 0x616Eu));
    /* 0x055880, 0x055884, 0x055888, 0x05588C */
    wr16(m, base + 0x632Cu, r->d[2]);
    wr16(m, base + 0x633Au, r->d[2]);
    wr16(m, base + 0x6330u, r->d[3]);
    wr16(m, base + 0x633Eu, r->d[3]);
    /* 0x055890, 0x055894 */
    r->a[1] = base + 0x33CCu;
    push_long(m, r, 0x00055898u);
    if (Kk_056A52(m, r) < 0)
        return -1;
    /* 0x055898, 0x05589C */
    push_word(m, r, 1u);
    push_long(m, r, 0x000558A0u);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_054920(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00054924u);                  /* 0x054920 jsr $55870(pc) */
    return begin_presentation(m, r);
    /* 0x054924 bra.w $5492c (no capture reaches it yet, not counted) */
}
