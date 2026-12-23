/* ROM 0x0026EA: clear D0 sprites from slot D1 now and, by task 0x42 (0x002716), D1 more times. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_0026EA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 4u;                                                   /* 0x0026EA movem.w d0-d1, -(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    push_word(m, r, 0x42u);                                          /* 0x0026EE move.w #$42, -(a7) */
    CALL(Kk_000CDC, 0x000CDCu, 0x0026F6u);                           /* 0x0026F2 jsr $cdc.w */
    r->a[7] += 2u;                                                   /* 0x0026F6 addq.l #$2, a7 */
    r->a[7] += 4u;                                                   /* 0x0026F8 addq.l #$4, a7 */
    { uint32_t ret = rd32(m, r->a[7]); if (Kk_0026FA(m, r) < 0) return -1; r->pc = ret; }
    return 0;
}
