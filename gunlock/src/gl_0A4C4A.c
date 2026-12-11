/* ROM 0x0A4C4A: erase a 2x2-tile space glyph at *(uint32_t *)A1 - 0x100 via Gl_00252A. */
#include "gl_auto.h"

int Gl_0A4C4A(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x0020u);           /* 0x0A4C4A move.w #$20,d1 */
    r->a[0] = rd32(m, r->a[1]) - 0x00000100u;       /* 0x0A4C4E movea.l (a1),a0 ; 0x0A4C50 suba.l #$100,a0 */
    push_long(m, r, 0x000A4C5Cu);                   /* 0x0A4C56 jsr $252a.l */
    if (Gl_00252A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x0A4C5C rts */
    return 0;
}
