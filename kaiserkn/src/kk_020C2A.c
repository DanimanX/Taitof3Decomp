/* ROM 0x020C2A: effect task on the object A2: tiles of the table 0x020C78 (+0x16 of the object), one word per frame; ends when bit 2 of +1 is set */
#include "kk_auto.h"

/* DATA 0x020C78-0x020CA1: tile word list read here through A4 (lea at 020C2C), 0000 = blank frame, ends with FFFF */
/* DATA 0x020CA2-0x020CD1: 12 pairs of words (D6, D7) by level, read at 020D38 and 020D3E */
/* DATA 0x020CD2-0x020D01: 12 pairs of words (D6, D7) by level, read by routine 0x020D56 (020D5C and 020D62) */
/* DATA 0x020D02-0x020D31: 12 pairs of words (D6, D7) by level, read by routine 0x020DCC (020DD2 and 020DD8) */

int Kk_020C2A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00020C2Au: goto L_020C2A;
    case 0x00020C60u: goto L_020C60;
    default: return -1;
    }

L_020C2A:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020C2A movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = 0x00020C78u;                                             /* 0x020C2C lea.l $20c78(pc), a4 */
L_020C30:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x020C30..0x020C34 move.w (a4), d0 ; bmi.b $20c74 ; beq.b $20c58 */
    if ((int16_t)r->d[0] < 0) goto L_020C74;
    if ((uint16_t)r->d[0] == 0u) goto L_020C58;
    if ((rd8(m, r->a[2] + 0x1u) & 0x4u) != 0u) goto L_020C74;          /* 0x020C36..0x020C3C btst.b #$2, $1(a2) ; bne.b $20c74 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2] + 0x16u))); /* 0x020C3E add.w $16(a2), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));              /* 0x020C42 move.w $4(a2), d2 */
    r->d[3] = 0u;                                                      /* 0x020C46 moveq #$0, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x10u));             /* 0x020C48 move.w $10(a2), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0001u)); /* 0x020C4C addq.w #$1, d4 */
    r->d[5] = 2u;                                                      /* 0x020C4E moveq #$2, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x020C50 or.w $c(a2), d5 */
    push_long(m, r, 0x00020C58u);                                      /* 0x020C54 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
L_020C58:
    push_word(m, r, 0x0001u);                                          /* 0x020C58 move.w #$1, -(a7) */
    push_long(m, r, 0x00020C60u);                                      /* 0x020C5C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020C60:
    r->a[7] += 2u;                                                     /* 0x020C60 addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) goto L_020C30;                 /* 0x020C62..0x020C66 tst.w $64(a2) ; bne.b $20c30 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_020C30;            /* 0x020C68..0x020C6E btst.b #$0, $13a9(a5) ; bne.b $20c30 */
    r->a[4] += 2u;                                                     /* 0x020C70 addq.w #$2, a4 */
    goto L_020C30;                                                     /* 0x020C72 bra.b $20c30 */
L_020C74:
    push_long(m, r, 0x00020C78u);                                      /* 0x020C74 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
