/* ROM 0x02BF50: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02BF50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002BF90u: goto L_02BF90;   /* other entry of this span */
    case 0x0002BF6Eu: goto L_02BF6E;
    case 0x0002BF8Cu: goto L_02BF8C;
    case 0x0002BFBCu: goto L_02BFBC;
    case 0x0002BFD6u: goto L_02BFD6;
    default: goto L_02BF50;
    }

L_02BF50:
    push_long(m, r, 0x0002BF56u);                                        /* 0x02BF50 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BF56 beq.w $2c01a */
    push_long(m, r, 0x0002BF5Eu);                                        /* 0x02BF5A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02BF5E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02BF72;                        /* 0x02BF62 beq.b $2bf72 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x02BF64 move.w #$3d, d0 */
    push_long(m, r, 0x0002BF6Eu);                                        /* 0x02BF68 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BF6E:
    return leave(r, 0x0002AE64u);                                        /* 0x02BF6E bra.w $2ae64 */
L_02BF72:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0002AE64u);     /* 0x02BF72 btst.b #$1d, d6; 0x02BF76 beq.w $2ae64 */
    push_long(m, r, 0x0002BF80u);                                        /* 0x02BF7A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0xCu);                                    /* 0x02BF80 move.w #$c, $58(a2) */
    push_long(m, r, 0x0002BF8Cu);                                        /* 0x02BF86 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BF8C:
    return leave(r, 0x0002BBECu);                                        /* 0x02BF8C bra.w $2bbec */
L_02BF90:
    push_long(m, r, 0x0002BF96u);                                        /* 0x02BF90 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BF96 beq.w $2c01a */
L_02BF9A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x02BF9A move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xEAu));          /* 0x02BF9E addi.w #$ea, d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_02BFBE; /* 0x02BFA2 cmp.w $18(a3), d0; 0x02BFA6 ble.b $2bfbe */
L_02BFA8:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) return leave(r, 0x0002AE64u);  /* 0x02BFA8 cmpi.w #$f, $5c(a3); 0x02BFAE bne.w $2ae64 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02BFB2 clr.w $58(a2) */
    push_long(m, r, 0x0002BFBCu);                                        /* 0x02BFB6 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BFBC:
    goto L_02BF9A;                                                     /* 0x02BFBC bra.b $2bf9a */
L_02BFBE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x02BFBE move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));          /* 0x02BFC2 addi.w #$ec, d0 */
    if ((int16_t)r->d[0] < (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_02BFA8; /* 0x02BFC6 cmp.w $18(a3), d0; 0x02BFCA blt.b $2bfa8 */
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x02BFCC move.w #$34, d0 */
    push_long(m, r, 0x0002BFD6u);                                        /* 0x02BFD0 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BFD6:
    return leave(r, 0x0002AE64u);                                        /* 0x02BFD6 bra.w $2ae64 */
}
