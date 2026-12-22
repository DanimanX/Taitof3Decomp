/* ROM 0x03539E: AI handlers 0x03539E-0x0353AF (reached by call 0x0353A6), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03539E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0353ACu: goto L_0353AC;
    default: goto L_03539E;
    }

L_03539E:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03539E andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Fu));          /* 0x0353A2 addi.w #$2f, d0 */
    push_long(m, r, 0x0353ACu);                                        /* 0x0353A6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0353AC:
    return leave(r, 0x0337C8u);                                        /* 0x0353AC bra.w $337c8 */
}
