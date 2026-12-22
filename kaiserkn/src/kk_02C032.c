/* ROM 0x02C032: AI task entry; pop actor A2, init via Kk_02A522, install callbacks, enter 0x02A596/0x02A8A2 and yield at 0x000A86 */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C032(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C064u: goto L_02C064;
    default: break;
    }
    r->a[2] = rd32(m, r->a[7]);                                      /* 0x02C032 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    CALL(Kk_02A522, 0x02A522u, 0x02C03Au);                           /* 0x02C034 jsr $2a522.l */
    wr32(m, r->a[2] + 0x100u, 0x2C5EEu);                             /* 0x02C03A move.l #$2c5ee, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x2C5A8u);                             /* 0x02C042 move.l #$2c5a8, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x2C41Eu);                             /* 0x02C04A move.l #$2c41e, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x2C41Eu);                             /* 0x02C052 move.l #$2c41e, $10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                   /* 0x02C05A clr.w $11e(a2) */
    CALL(Kk_02A596, 0x02A596u, 0x02C064u);                           /* 0x02C05E jsr $2a596.l */
L_02C064:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                              /* 0x02C064 move.l a7, $120(a2) */
    r->pc = 0x02C068u; return 0;
}
