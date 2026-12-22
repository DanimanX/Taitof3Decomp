/* ROM 0x036714: AI handlers 0x036714-0x03673D (reached by bhi 0x034D9C), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036714(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036722u: goto L_036722;   /* other entry of this span */
    case 0x036730u: goto L_036730;   /* other entry of this span */
    case 0x03671Eu: goto L_03671E;
    case 0x03672Cu: goto L_03672C;
    case 0x03673Au: goto L_03673A;
    default: goto L_036714;
    }

L_036714:
    r->d[0] = set_word(r->d[0], 0x1Bu);                                /* 0x036714 move.w #$1b, d0 */
    push_long(m, r, 0x03671Eu);                                        /* 0x036718 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03671E:
    return leave(r, 0x0337C8u);                                        /* 0x03671E bra.w $337c8 */
L_036722:
    r->d[0] = set_word(r->d[0], 0x1Cu);                                /* 0x036722 move.w #$1c, d0 */
    push_long(m, r, 0x03672Cu);                                        /* 0x036726 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03672C:
    return leave(r, 0x0337C8u);                                        /* 0x03672C bra.w $337c8 */
L_036730:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x036730 move.w #$1f, d0 */
    push_long(m, r, 0x03673Au);                                        /* 0x036734 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03673A:
    return leave(r, 0x0337C8u);                                        /* 0x03673A bra.w $337c8 */
}
