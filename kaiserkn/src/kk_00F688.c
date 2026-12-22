/* ROM 0x00F688: strong punch: 0x00F476 on the ground; in the air sound 0xAC and action 0x39 (straight) or 0x43 (moving). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00F688(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[2]) >= 0) { r->pc = 0x00F476u; return 0; } /* 0x00F688 tst.b (a2) ; 0x00F68A bpl.w $f476 */
    push_long(m, r, r->d[0]);                                        /* 0x00F68E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xACu);                              /* 0x00F692 move.w #$ac, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00F69Cu);                           /* 0x00F696 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00F69C movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) != 0u) goto L_00F6B0;               /* 0x00F6A0 tst.l $34(a2) ; 0x00F6A4 bne.b $f6b0 */
    wr16(m, r->a[2] + 0x5Au, 0x39u);                                 /* 0x00F6A6 move.w #$39, $5a(a2) */
    r->pc = 0x005CA8u; return 0;                                     /* 0x00F6AC jmp $5ca8.w */
L_00F6B0:
    wr16(m, r->a[2] + 0x5Au, 0x43u);                                 /* 0x00F6B0 move.w #$43, $5a(a2) */
    r->pc = 0x005CA8u; return 0;                                     /* 0x00F6B6 jmp $5ca8.w */
}
