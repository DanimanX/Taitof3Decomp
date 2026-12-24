/* ROM 0x053588: task segment calling Kk_056C4C, Kk_0055B2, and 0x00A974 (which steps line-RAM banks at 0x626200 and yields at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x00A974: first of its 32 fade passes, then the yield at 0x00A9DE: the shared code is in kk_004CD4.c */
static int helper_00A974(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x00A974u;
    return Kk_004CD4(m, r);
}

int Kk_053588(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x053958u) {
        /* The second fade caller resumes here after the display reset. */
        push_long(m, r, 0x05395Eu);                                /* 0x053958 jsr $a974.l */
        r->pc = 0x00A974u;
        return 0;
    }

    if (r->pc == 0x053598u) {
        push_word(m, r, 0x3Bu);                                    /* 0x053598 */
        push_long(m, r, 0x0535A0u);                                /* 0x05359C */
        r->pc = 0x000B56u;
        return 0;
    }

    push_long(m, r, 0x0005358Cu);                                  /* 0x053588 jsr $56c4c(pc) */
    if (Kk_056C4C(m, r) < 0)
        return -1;

    push_long(m, r, 0x00053592u);                                  /* 0x05358C jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0)
        return -1;

    push_long(m, r, 0x00053598u);                                  /* 0x053592 jsr $a974.l */
    return helper_00A974(m, r);                                    /* yields at 0x000A86 */
}
