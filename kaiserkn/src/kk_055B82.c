/* ROM 0x055B82: wait for the end of the picture, then clear the screen */
#include "kk_auto.h"



int Kk_055B82(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00055B82u: goto L_055B82;
    case 0x00055B86u: goto L_055B86;
    case 0x00055B9Au: goto L_055B9A;
    case 0x00055BAAu: goto L_055BAA;
    case 0x00055BBAu: goto L_055BBA;
    case 0x00055BC2u: goto L_055BC2;
    case 0x00055BC8u: goto L_055BC8;
    case 0x00055BCEu: goto L_055BCE;
    case 0x00055BDCu: goto L_055BDC;
    default: return -1;
    }

L_055B82:
    push_long(m, r, 0x00055B86u);                                      /* 0x055B82 jsr $5697e(pc) */
    r->pc = 0x0005697Eu;
    return 0;
L_055B86:
    wr16(m, a5 + 0x6352u, 0x00EAu);                                    /* 0x055B86 move.w #$ea, $6352(a5) */
    wr16(m, a5 + 0x6350u, 0x0070u);                                    /* 0x055B8C move.w #$70, $6350(a5) */
L_055B92:
    push_word(m, r, 0x0001u);                                          /* 0x055B92 move.w #$1, -(a7) */
    push_long(m, r, 0x00055B9Au);                                      /* 0x055B96 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055B9A:
    r->a[7] += 2u;                                                     /* 0x055B9A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x1u) == 0u) goto L_055B92;            /* 0x055B9C..0x055BA2 btst.b #$0, $6316(a5) ; beq.w $55b92 */
    push_long(m, r, 0x00055BAAu);                                      /* 0x055BA6 jsr $5581c(pc) */
    r->pc = 0x0005581Cu;
    return 0;
L_055BAA:
    wr32(m, a5 + 0x616Au, 0u);                                         /* 0x055BAA clr.l $616a(a5) */
    wr32(m, a5 + 0x616Eu, 0u);                                         /* 0x055BAE clr.l $616e(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x055BB2 move.w #$1, -(a7) */
    push_long(m, r, 0x00055BBAu);                                      /* 0x055BB6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055BBA:
    r->a[7] += 2u;                                                     /* 0x055BBA addq.l #$2, a7 */
    push_long(m, r, 0x00055BC2u);                                      /* 0x055BBC jsr $553b6.l */
    r->pc = 0x000553B6u;
    return 0;
L_055BC2:
    push_long(m, r, 0x00055BC8u);                                      /* 0x055BC2 jsr $553f6.l */
    r->pc = 0x000553F6u;
    return 0;
L_055BC8:
    push_long(m, r, 0x00055BCEu);                                      /* 0x055BC8 jsr $5542e.l */
    r->pc = 0x0005542Eu;
    return 0;
L_055BCE:
    push_long(m, r, 0x00055BD4u);                                      /* 0x055BCE jsr $55444.l */
    if (Kk_055444(m, r) < 0) return -1;
    r->d[0] = 0x6Bu;                                                   /* 0x055BD4 moveq #$6b, d0 */
    push_long(m, r, 0x00055BDCu);                                      /* 0x055BD6 jsr $5edce.l */
    r->pc = 0x0005EDCEu;
    return 0;
L_055BDC:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x055BDC rts  */
    return 0;
}
