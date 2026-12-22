/* ROM 0x03615E: AI handlers 0x03615E-0x03616B (reached by call 0x036162), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03615E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036168u: goto L_036168;
    default: goto L_03615E;
    }

L_03615E:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x03615E move.w #$1f, d0 */
    push_long(m, r, 0x036168u);                                        /* 0x036162 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036168:
    return leave(r, 0x0337C8u);                                        /* 0x036168 bra.w $337c8 */
}
