/* ROM 0x055870: post-match presentation when player 1 won: portrait position, palettes and effect tasks; falls through to 0x0558E8 */
#include "kk_auto.h"

int Kk_055870(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00055870u: goto L_055870;
    case 0x000558A0u: goto L_0558A0;
    case 0x000558DEu: goto L_0558DE;
    default: return -1;
    }

L_055870:
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x31D0u));                /* 0x055870 move.w $31d0(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x616Au))); /* 0x055874 sub.w $616a(a5), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x31D4u));                /* 0x055878 move.w $31d4(a5), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 + 0x616Eu))); /* 0x05587C sub.w $616e(a5), d3 */
    wr16(m, a5 + 0x632Cu, (uint16_t)r->d[2]);                          /* 0x055880 move.w d2, $632c(a5) */
    wr16(m, a5 + 0x633Au, (uint16_t)r->d[2]);                          /* 0x055884 move.w d2, $633a(a5) */
    wr16(m, a5 + 0x6330u, (uint16_t)r->d[3]);                          /* 0x055888 move.w d3, $6330(a5) */
    wr16(m, a5 + 0x633Eu, (uint16_t)r->d[3]);                          /* 0x05588C move.w d3, $633e(a5) */
    r->a[1] = a5 + 0x33CCu;                                            /* 0x055890 lea.l $33cc(a5), a1 */
    push_long(m, r, 0x00055898u);                                      /* 0x055894 jsr $56a52(pc) */
    if (Kk_056A52(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055898 move.w #$1, -(a7) */
    push_long(m, r, 0x000558A0u);                                      /* 0x05589C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0558A0:
    r->a[7] += 2u;                                                     /* 0x0558A0 addq.l #$2, a7 */
    push_long(m, r, 0x000558A6u);                                      /* 0x0558A2 jsr $5696c(pc) */
    if (Kk_05696C(m, r) < 0) return -1;
    r->a[0] = a5 + 0x31CCu;                                            /* 0x0558A6 lea.l $31cc(a5), a0 */
    push_long(m, r, 0x000558B0u);                                      /* 0x0558AA jsr $5625c.l */
    if (Kk_05625C(m, r) < 0) return -1;
    wr16(m, a5 + 0x6352u, 0x00EAu);                                    /* 0x0558B0 move.w #$ea, $6352(a5) */
    r->d[0] = 0x84600010u;                                             /* 0x0558B6 move.l #$84600010, d0 */
    push_long(m, r, 0x000558C2u);                                      /* 0x0558BC jsr $290a.l */
    if (Kk_00290A(m, r) < 0) return -1;
    r->a[0] = r->a[2];                                                 /* 0x0558C2 movea.l a2, a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                         /* 0x0558C4 move.b #$ff, d0 */
    push_long(m, r, 0x000558CCu);                                      /* 0x0558C8 jsr $55468(pc) */
    if (Kk_055468(m, r) < 0) return -1;
    push_long(m, r, 0x000558D2u);                                      /* 0x0558CC jsr $5551c.l */
    if (Kk_05551C(m, r) < 0) return -1;
    wr16(m, a5 + 0x6354u, (uint16_t)r->d[1]);                          /* 0x0558D2 move.w d1, $6354(a5) */
    push_word(m, r, 0x0006u);                                          /* 0x0558D6 move.w #$6, -(a7) */
    push_long(m, r, 0x000558DEu);                                      /* 0x0558DA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0558DE:
    r->a[7] += 2u;                                                     /* 0x0558DE addq.l #$2, a7 */
    push_word(m, r, 0x0006u);                                          /* 0x0558E0 move.w #$6, -(a7) */
    push_long(m, r, 0x000558E8u);                                      /* 0x0558E4 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x000558E8u;
    return Kk_0558E8(m, r);                                            /* falls through */
}
