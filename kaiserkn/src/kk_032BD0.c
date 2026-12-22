/* ROM 0x032BD0: AI handlers 0x032BD0-0x032BE1 (reached by call 0x032BD4), ending in 0x032B90 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_032BD0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032BDAu: goto L_032BDA;
    default: goto L_032BD0;
    }

L_032BD0:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x032BD0 move.w #$6, d0 */
    push_long(m, r, 0x032BDAu);                                        /* 0x032BD4 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_032BDA:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032BDA clr.w $138(a2) */
    return leave(r, 0x032B90u);                                        /* 0x032BDE bra.w $32b90 */
}
