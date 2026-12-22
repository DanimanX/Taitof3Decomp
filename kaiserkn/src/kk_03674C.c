/* ROM 0x03674C: AI handlers 0x03674C-0x036791 (reached by call 0x036750), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03674C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03675Au: goto L_03675A;   /* other entry of this span */
    case 0x036768u: goto L_036768;   /* other entry of this span */
    case 0x036776u: goto L_036776;   /* other entry of this span */
    case 0x036784u: goto L_036784;   /* other entry of this span */
    case 0x036756u: goto L_036756;
    case 0x036764u: goto L_036764;
    case 0x036772u: goto L_036772;
    case 0x036780u: goto L_036780;
    case 0x03678Eu: goto L_03678E;
    default: goto L_03674C;
    }

L_03674C:
    r->d[0] = set_word(r->d[0], 0xBu);                                 /* 0x03674C move.w #$b, d0 */
    push_long(m, r, 0x036756u);                                        /* 0x036750 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036756:
    return leave(r, 0x0337C8u);                                        /* 0x036756 bra.w $337c8 */
L_03675A:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03675A move.w #$9, d0 */
    push_long(m, r, 0x036764u);                                        /* 0x03675E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036764:
    return leave(r, 0x0337C8u);                                        /* 0x036764 bra.w $337c8 */
L_036768:
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x036768 move.w #$8, d0 */
    push_long(m, r, 0x036772u);                                        /* 0x03676C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036772:
    return leave(r, 0x0337C8u);                                        /* 0x036772 bra.w $337c8 */
L_036776:
    r->d[0] = set_word(r->d[0], 0xDu);                                 /* 0x036776 move.w #$d, d0 */
    push_long(m, r, 0x036780u);                                        /* 0x03677A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036780:
    return leave(r, 0x0337C8u);                                        /* 0x036780 bra.w $337c8 */
L_036784:
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x036784 move.w #$f, d0 */
    push_long(m, r, 0x03678Eu);                                        /* 0x036788 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03678E:
    return leave(r, 0x0337C8u);                                        /* 0x03678E bra.w $337c8 */
}
