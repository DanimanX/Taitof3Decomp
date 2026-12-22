/* ROM 0x02D4A2: AI task entry; pop actor A2, init via Kk_02A522, install callbacks, enter 0x02A596/0x02A8A2 and yield at 0x000A86 */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D4A2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D4D4u: goto L_02D4D4;
    default: break;
    }
    r->a[2] = rd32(m, r->a[7]);                                      /* 0x02D4A2 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    CALL(Kk_02A522, 0x02A522u, 0x02D4AAu);                           /* 0x02D4A4 jsr $2a522.l */
    wr32(m, r->a[2] + 0x100u, 0x2DAD0u);                             /* 0x02D4AA move.l #$2dad0, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x2DA8Au);                             /* 0x02D4B2 move.l #$2da8a, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x2D91Au);                             /* 0x02D4BA move.l #$2d91a, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x2D91Au);                             /* 0x02D4C2 move.l #$2d91a, $10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                   /* 0x02D4CA clr.w $11e(a2) */
    CALL(Kk_02A596, 0x02A596u, 0x02D4D4u);                           /* 0x02D4CE jsr $2a596.l */
L_02D4D4:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                              /* 0x02D4D4 move.l a7, $120(a2) */
    r->pc = 0x02D4D8u; return 0;
}
