/* ROM 0x02AB16: set AI state 3 and start the frame countdown in D1.w. */
#include "kk_auto.h"

/* ROM 0x02A8A2: yield for one frame, resuming inside this helper at 0x02A8AA. */
static int wait_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                         /* 0x02A8A2 move.w #1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_02AB16(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02AB16u: goto L_02AB16;
    default: return -1;
    }

L_02AB16:
    wr16(m, r->a[2] + 0x58u, 3u);              /* 0x02AB16 move.w #3,$58(a2) */
    /* 0x02AB1C bra.b 0x02AB48 */
    r->d[1] = set_word(r->d[1], r->d[0]);        /* 0x02AB48 move.w d0,d1 */
    push_long(m, r, 0x0002AB4Eu);                /* 0x02AB4A jsr $2a8a2(pc) */
    return wait_02A8A2(m, r);
}
