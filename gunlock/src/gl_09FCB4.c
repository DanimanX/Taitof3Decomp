/* ROM 0x09FCB4: release lock-on lasers via Gl_030884, clear longword pointed to by +0x74(A4), and deactivate (A4). */
#include "gl_auto.h"

int Gl_09FCB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = a4 + 0x3Cu;                           /* 0x09FCB4 lea.l $3c(a4),a0 */
    push_long(m, r, 0x0009FCBEu);                   /* 0x09FCB8 jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;

    a4 = r->a[4];
    wr32(m, rd32(m, a4 + 0x74u), 0u);               /* 0x09FCBE clr.l ([$74,a4]) */
    wr16(m, a4, 0u);                                /* 0x09FCC4 clr.w (a4) */
    r->a[7] += 4u;                                  /* 0x09FCC6 rts */
    return 0;
}
