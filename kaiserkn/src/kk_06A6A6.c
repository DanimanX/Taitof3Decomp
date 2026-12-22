/* ROM 0x06A6A6: three fade tasks, stopping at the fade wait or task exit. The apparent branch at 6A6E2 is the displacement of BSET. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_06A6A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x06A6A6u: goto L_06A6A6;
    case 0x06A6B4u: goto L_06A6B4;
    case 0x06A6C8u: goto L_06A6C8;
    case 0x06A6DEu: goto L_06A6DE;
    case 0x06A6ECu: goto L_06A6EC;
    case 0x06A700u: goto L_06A700;
    case 0x06A716u: goto L_06A716;
    case 0x06A73Au: goto L_06A73A;
    case 0x06A748u: goto L_06A748;
    default: return -1;
    }
L_06A6A6:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x06A6A6 bset.b #$5, $67c2(a5) */
    push_word(m, r, 0x00000001u);                                /* 0x06A6AC move.w #$1, -(a7) */
    push_long(m, r, 0x0006A6B4u);                                /* 0x06A6B0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06A6B4:
    r->a[7] += 2u;                                               /* 0x06A6B4 addq.l #$2, a7 */
    r->d[0] = 0x04C00130u;                                       /* 0x06A6B6 move.l #$4c00130, d0 */
    push_long(m, r, 0x0006A6C2u);                                /* 0x06A6BC jsr $290a.l */
    if (Kk_00290A(m, r) < 0) return -1;
    push_long(m, r, 0x0006A6C8u);                                /* 0x06A6C2 jsr $28a2.l */
    r->pc = 0x000028A2u;
    return 0;
L_06A6C8:
    push_long(m, r, 0x0006A6CEu);                                /* 0x06A6C8 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A6CE bclr.b #$5, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x06A6D4 bclr.b #$6, $67c2(a5) */
    push_long(m, r, 0x0006A6DEu);                                /* 0x06A6DA jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A6DE:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x06A6DE bset.b #$5, $67c2(a5) */
    push_word(m, r, 0x00000001u);                                /* 0x06A6E4 move.w #$1, -(a7) */
    push_long(m, r, 0x0006A6ECu);                                /* 0x06A6E8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06A6EC:
    r->a[7] += 2u;                                               /* 0x06A6EC addq.l #$2, a7 */
    r->d[0] = 0x04C00060u;                                       /* 0x06A6EE move.l #$4c00060, d0 */
    push_long(m, r, 0x0006A6FAu);                                /* 0x06A6F4 jsr $290a.l */
    if (Kk_00290A(m, r) < 0) return -1;
    push_long(m, r, 0x0006A700u);                                /* 0x06A6FA jsr $28a2.l */
    r->pc = 0x000028A2u;
    return 0;
L_06A700:
    push_long(m, r, 0x0006A706u);                                /* 0x06A700 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A706 bclr.b #$5, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x06A70C bclr.b #$6, $67c2(a5) */
    push_long(m, r, 0x0006A716u);                                /* 0x06A712 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A716:
    push_long(m, r, 0x0006A71Cu);                                /* 0x06A716 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u)); /* 0x06A71C bset.b #$6, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x06A722 bset.b #$5, $67c2(a5) */
    r->d[0] = 0x84100010u;                                       /* 0x06A728 move.l #$84100010, d0 */
    push_long(m, r, 0x0006A734u);                                /* 0x06A72E jsr $290a.l */
    if (Kk_00290A(m, r) < 0) return -1;
    push_long(m, r, 0x0006A73Au);                                /* 0x06A734 jsr $28a2.l */
    r->pc = 0x000028A2u;
    return 0;
L_06A73A:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A73A bclr.b #$5, $67c2(a5) */
    push_word(m, r, 0x00000001u);                                /* 0x06A740 move.w #$1, -(a7) */
    push_long(m, r, 0x0006A748u);                                /* 0x06A744 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06A748:
    r->a[7] += 2u;                                               /* 0x06A748 addq.l #$2, a7 */
    push_long(m, r, 0x0006A74Eu);                                /* 0x06A74A jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
