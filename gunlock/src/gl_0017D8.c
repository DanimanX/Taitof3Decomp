/* ROM 0x0017D8: dispatch Work RAM failure or test palette RAM and resume boot via A0. */
#include "gl_auto.h"

int Gl_0017D8(const f3mem_t *m, f3regs_t *r)
{
    if (!(r->sr & 4u)) {                          /* 0x0017D8 bne.w */
        r->pc = 0x0018B2u;
        return 0;
    }
    r->a[7] = 0x41FFFCu;                          /* 0x0017DC */
    r->a[2] = 0x440000u;                          /* 0x0017E2 */
    r->d[0] = 0x8000u;                            /* 0x0017E8 */
    r->a[1] = 0x0017F6u;                          /* 0x0017EE */
    if (Gl_001836(m, r) < 0)                      /* 0x0017F2 bra.w */
        return -1;
    /* A failed compare leaves A2 advanced instead of restoring the base. */
    if (r->a[2] != 0x440000u) {                   /* 0x0017F6 bne.w */
        r->pc = 0x0018DAu;
        return 0;
    }
    r->sr = (r->sr & 0xFFF0u) | 4u;              /* 0x0018AE clr.b d5 */
    r->pc = r->a[0];                              /* 0x0017FA jmp (a0) */
    return 0;
}
