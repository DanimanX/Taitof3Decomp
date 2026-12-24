/* ROM 0x000CD2: deactivate existing task slots matching arg0 via Kk_000B56, then fall through to Kk_000CDC to allocate from the back. */
#include "kk_auto.h"

int Kk_000CD2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);
    const uint32_t pc = r->pc;

    push_word(m, r, id);                                           /* 0x000CD2 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000CDAu);                                  /* 0x000CD6 jsr $b56(pc) */
    r->pc = pc == 0x00000CD2u ? 0x00000B56u : 0u;                  /* callers that do not set r->pc get -1 when the task removes itself */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x00000A86u) {
        return 0;                                                  /* the task removed itself, it never comes back */
    }
    r->pc = pc;
    r->a[7] += 2u;                                                 /* 0x000CDA addq.l #$2,a7 */
    return Kk_000CDC(m, r);                                        /* 0x000CDC fallthrough */
}
