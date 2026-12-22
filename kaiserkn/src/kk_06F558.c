/* ROM 0x06F558: palette list and fade tasks. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_06F558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x06F558u: goto L_06F558;
    case 0x06F56Au: goto L_06F56A;
    case 0x06F57Cu: goto L_06F57C;
    case 0x06F582u: goto L_06F582;
    case 0x06F59Au: goto L_06F59A;
    case 0x06F5ACu: goto L_06F5AC;
    default: return -1;
    }
L_06F558:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x06F558 bset.b #$5, $67c2(a5) */
    r->a[0] = 0x0006F5B2u;                                       /* 0x06F55E lea.l $6f5b2.l, a0 */
    push_long(m, r, 0x0006F56Au);                                /* 0x06F564 jsr $6a782.l */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06F56A:
    wr8(m, a5 + 0x6AAAu, 0u);                                    /* 0x06F56A clr.b $6aaa(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06F56E bclr.b #$5, $67c2(a5) */
    push_word(m, r, 0x00000001u);                                /* 0x06F574 move.w #$1, -(a7) */
    push_long(m, r, 0x0006F57Cu);                                /* 0x06F578 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06F57C:
    r->a[7] += 2u;                                               /* 0x06F57C addq.l #$2, a7 */
    push_long(m, r, 0x0006F582u);                                /* 0x06F57E jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06F582:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x06F582 bset.b #$5, $67c2(a5) */
    r->d[0] = 0x04600020u;                                       /* 0x06F588 move.l #$4600020, d0 */
    push_long(m, r, 0x0006F594u);                                /* 0x06F58E jsr $290a.l */
    if (Kk_00290A(m, r) < 0) return -1;
    push_long(m, r, 0x0006F59Au);                                /* 0x06F594 jsr $28a2.l */
    r->pc = 0x000028A2u;
    return 0;
L_06F59A:
    wr8(m, a5 + 0x6AAAu, 0u);                                    /* 0x06F59A clr.b $6aaa(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06F59E bclr.b #$5, $67c2(a5) */
    push_word(m, r, 0x00000001u);                                /* 0x06F5A4 move.w #$1, -(a7) */
    push_long(m, r, 0x0006F5ACu);                                /* 0x06F5A8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06F5AC:
    r->a[7] += 2u;                                               /* 0x06F5AC addq.l #$2, a7 */
    push_long(m, r, 0x0006F5B2u);                                /* 0x06F5AE jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
