/* ROM 0x010398: cooperative task body segment; pops prior yield arg, draws string 0x0B4394 via Gl_002C50, and yields 1 frame via Gl_0014F2. */
#include "gl_auto.h"

int Gl_010398(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                      /* 0x010398 addq.l #$2, a7 */
    r->d[1] = 0x0000000Eu;                              /* 0x01039A moveq #$e, d1 */
    r->d[0] = set_word(r->d[0], 0x4404u);               /* 0x01039C move.w #$4404, d0 */
    r->a[0] = 0x000B4394u;                              /* 0x0103A0 lea.l $b4394.l, a0 */
    push_long(m, r, 0x000103AAu);                       /* 0x0103A6 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                /* 0x0103AA move.w #$1, -(a7) */
    push_long(m, r, 0x000103B4u);                       /* 0x0103AE jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000103B4u)                           /* yielded to scheduler */
        return 0;

    return -1;                                          /* 0x0103B4.. (no capture resumes past yield) */
}
