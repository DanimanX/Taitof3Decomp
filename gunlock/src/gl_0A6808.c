/* ROM 0x0A6808: Queue palette copy command (start 0x4804, count 0x1E) from ROM 0x000A69BE via Gl_002C50. */
#include "gl_auto.h"

int Gl_0A6808(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x4804u);           /* 0x0A6808 move.w #$4804, d0 */
    r->d[1] = 0x1Eu;                                /* 0x0A680C moveq #$1e, d1 */
    r->a[0] = 0x000A69BEu;                          /* 0x0A680E lea.l $a69be.l, a0 */
    push_long(m, r, 0x000A681Au);                   /* 0x0A6814 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                  /* 0x0A681A rts */
    return 0;
}
