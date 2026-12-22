/* ROM 0x02EA00: AI range-approach check via Kk_02AC20 (0x003C00E0) and aggressiveness check via Kk_02AE04, exiting to 0x02E88C. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EA00(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EA10u: goto L_02EA10;
    case 0x02EA22u: goto L_02EA22;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02EA00 move.w #$3c, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02EA04 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                              /* 0x02EA06 move.w #$e0, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02EA10u);                           /* 0x02EA0A jsr $2ac20.l */
L_02EA10:
    if (r->d[0] == 0u) { r->pc = 0x02E88Cu; return 0; }              /* 0x02EA10 beq.w $2e88c */
    CALL(Kk_02AE04, 0x02AE04u, 0x02EA1Au);                           /* 0x02EA14 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E88Cu; return 0; }    /* 0x02EA1A beq.w $2e88c */
    CALL(Kk_02EC32, 0x02EC32u, 0x02EA22u);                           /* 0x02EA1E jsr $2ec32(pc) */
L_02EA22:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EA22 bra.w $2e88c */
}
