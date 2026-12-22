/* ROM 0x02E856: CPU-fighter AI task entry: pop the fighter object into A2, init it (0x02A522), install the
 * AI handler vectors 0x02EF0C/0x02EEC6/0x02ED6C/0x02ED6C at A2+0x100..0x10C, clear A2+0x11E, then wait
 * frames (0x02A596 -> 0x02A8A2 -> jsr $A86) until the round-start flag A5+0x13A2 is set; afterwards saves
 * SP at A2+0x120 and falls into the AI loop 0x02E88C. The verified segment ends at the first frame yield. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E856(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02E888u: goto L_02E888;
    default: break;
    }
    r->a[2] = rd32(m, r->a[7]);                                      /* 0x02E856 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    CALL(Kk_02A522, 0x02A522u, 0x02E85Eu);                           /* 0x02E858 jsr $2a522.l */
    wr32(m, r->a[2] + 0x100u, 0x2EF0Cu);                             /* 0x02E85E move.l #$2ef0c, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x2EEC6u);                             /* 0x02E866 move.l #$2eec6, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x2ED6Cu);                             /* 0x02E86E move.l #$2ed6c, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x2ED6Cu);                             /* 0x02E876 move.l #$2ed6c, $10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                   /* 0x02E87E clr.w $11e(a2) */
    CALL(Kk_02A596, 0x02A596u, 0x02E888u);                           /* 0x02E882 jsr $2a596.l */
L_02E888:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                              /* 0x02E888 move.l a7, $120(a2) */
    r->pc = 0x02E88Cu; return 0;
}
