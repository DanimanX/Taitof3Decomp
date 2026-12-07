/* ROM 0x0016DE: clear all secondary task slots (0x410200..0x412E00) and mark the current task status word 0xFFFF */
#include "gl_auto.h"

int Gl_0016DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t slot;
    uint32_t a6;

    /* 0x0016DE ori.w #$700,sr ; 0x0016E2 move.l a6,-(a7) */
    push_long(m, r, r->a[6]);

    for (slot = 0x410200u; slot < 0x413000u; slot += 0x200u) { /* 0x0016E4..0x0016F6 */
        wr16(m, slot, 0u);                      /* 0x0016EA clr.w (a6) */
    }

    a6 = rd32(m, 0x413000u);                    /* 0x0016F8 movea.l $413000,a6 */
    wr16(m, a6 - 2u, 0xFFFFu);                  /* 0x0016FE move.w #$ffff,-$2(a6) */

    r->a[6] = rd32(m, r->a[7]);                 /* 0x001704 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                          /* 0x001706 andi.w #$f0ff,sr ; 0x00170A rts */
    return 0;
}
