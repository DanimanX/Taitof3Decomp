/* ROM 0x002716: task 0x42: one frame later clear the sprites again, end. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_002716(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00271Eu: goto L_00271E;
    default: break;
    }
    push_word(m, r, 1u);                                             /* 0x002716 move.w #$1, -(a7) */
    push_long(m, r, 0x00271Eu);                                      /* 0x00271A jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00271E:
    r->a[7] += 2u;                                                   /* 0x00271E addq.l #$2, a7 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);          /* 0x002720 movem.w (a7)+, d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    CALL(Kk_0026FA, 0x0026FAu, 0x002728u);                           /* 0x002724 jsr $26fa(pc) */
    push_long(m, r, 0x00272Cu);                                      /* 0x002728 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
