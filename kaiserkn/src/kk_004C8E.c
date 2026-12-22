/* ROM 0x004C8E: after a round: clear the effects, wait 10 frames, stop task 0x4B and go on at 0x004CB6. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_004C8E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x004CA8u: goto L_004CA8;
    default: break;
    }
    CALL(Kk_050AB4, 0x050AB4u, 0x004C94u);                           /* 0x004C8E jsr $50ab4.l */
    wr16(m, r->a[5] - 0x1E96u, 0u);                                  /* 0x004C94 clr.w -$1e96(a5) */
    wr16(m, r->a[5] - 0x1E90u, 0u);                                  /* 0x004C98 clr.w -$1e90(a5) */
    wr8(m, r->a[5] + 0x6177u, 0xFFu);                                /* 0x004C9C st.b $6177(a5) */
    push_word(m, r, 0xAu);                                           /* 0x004CA0 move.w #$a, -(a7) */
    push_long(m, r, 0x004CA8u);                                      /* 0x004CA4 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_004CA8:
    r->a[7] += 2u;                                                   /* 0x004CA8 addq.l #$2, a7 */
    wr8(m, r->a[5] + 0x6177u, 0u);                                   /* 0x004CAA sf.b $6177(a5) */
    push_word(m, r, 0x4Bu);                                          /* 0x004CAE move.w #$4b, -(a7) */
    CALL(Kk_000B56, 0x000B56u, 0x004CB6u);                           /* 0x004CB2 jsr $b56.w */
    r->pc = 0x004CB6u; return 0;
}
