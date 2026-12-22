/* ROM 0x035F80: AI handlers 0x035F80-0x035FA1 (ptr targets of the jump table 0x035F42), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035F80(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035F8Au: goto L_035F8A;
    case 0x035F9Eu: goto L_035F9E;
    default: goto L_035F80;
    }

L_035F80:
    r->d[0] = set_word(r->d[0], 0x41u);                                /* 0x035F80 move.w #$41, d0 */
    push_long(m, r, 0x035F8Au);                                        /* 0x035F84 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035F8A:
    push_long(m, r, 0x035F90u);                                        /* 0x035F8A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x035F90 beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0xCu);                                 /* 0x035F94 move.w #$c, d0 */
    push_long(m, r, 0x035F9Eu);                                        /* 0x035F98 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035F9E:
    return leave(r, 0x0337C8u);                                        /* 0x035F9E bra.w $337c8 */
}
