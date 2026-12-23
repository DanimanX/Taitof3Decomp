/* ROM 0x020B86: sliding dust effect task (A2 popped from the task stack): offset by type +0x56 and facing; 16 steps of tiles 0x12BB.., or 24
 * steps of tiles 0x1296.. when option bit 2 of 0x3161(a5) is set. Frozen while bit 0 of 0x13A9(a5) is set. */
#include "kk_auto.h"

int Kk_020B86(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00020B86u: goto L_020B86;
    case 0x00020BDEu: goto L_020BDE;
    case 0x00020C18u: goto L_020C18;
    case 0x00020BECu:
        push_long(m, r, 0x00020BF0u);                                  /* 0x020BEC jsr $cfe.w: end the task (does not come back) */
        r->pc = 0x00000CFEu;
        return 0;
    default: return -1;
    }

L_020B86:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020B86 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[7] = 3u;                                                      /* 0x020B88 moveq #$3, d7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x020B8A move.w $56(a2), d0 */
    /* DATA 0x020B56-0x020B67: Beginning of the paired X/Y offsets indexed by fighter type at $20B8E and $20BA2. */
    r->d[2] = set_word(r->d[2], rd16(m, 0x00020B56u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x020B8E move.w $20b56(pc, d0.w), d2 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_020B9E;          /* 0x020B92..0x020B98 btst.b #$0, $c(a2) ; bne.b $20b9e */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));   /* 0x020B9A neg.w d2 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7]));   /* 0x020B9C neg.w d7 */
L_020B9E:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x020B9E add.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, 0x00020B58u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x020BA2 move.w $20b58(pc, d0.w), d3 */
    r->d[4] = 0u;                                                      /* 0x020BA6 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], 0x000Fu);                              /* 0x020BA8 move.w #$f, d4 */
    r->d[5] = set_word(r->d[5], 0x0338u);                              /* 0x020BAC move.w #$338, d5 */
    r->d[6] = 0u;                                                      /* 0x020BB0 moveq #$0, d6 */
    if ((rd8(m, a5 + 0x3161u) & 0x4u) != 0u) goto L_020BF0;            /* 0x020BB2..0x020BB8 btst.b #$2, $3161(a5) ; bne.b $20bf0 */
L_020BBA:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x020BBA addq.w #$1, d6 */
    if ((int16_t)r->d[6] >= 16) goto L_020BEC;                         /* 0x020BBC..0x020BC0 cmpi.w #$10, d6 ; bge.b $20bec */
L_020BC2:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x020BC2 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2));   /* 0x020BC4 lsr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12BBu)); /* 0x020BC6 addi.w #$12bb, d0 */
    push_long(m, r, r->d[6]);                                          /* 0x020BCA movem.l d2-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x00020BD2u);                                      /* 0x020BCE jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020BD2 movem.l (a7)+, d2-d6 */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                          /* 0x020BD6 move.w #$1, -(a7) */
    push_long(m, r, 0x00020BDEu);                                      /* 0x020BDA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020BDE:
    r->a[7] += 2u;                                                     /* 0x020BDE addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_020BC2;            /* 0x020BE0..0x020BE6 btst.b #$0, $13a9(a5) ; bne.b $20bc2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[7])); /* 0x020BE8 add.w d7, d2 */
    goto L_020BBA;                                                     /* 0x020BEA bra.b $20bba */
L_020BEC:
    r->pc = 0x00020BECu;                                               /* end of the task: exit before the jsr */
    return 0;
L_020BF0:
    r->d[5] = set_word(r->d[5], 0x030Eu);                              /* 0x020BF0 move.w #$30e, d5 */
L_020BF4:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x020BF4 addq.w #$1, d6 */
    if ((int16_t)r->d[6] >= 24) goto L_020C26;                         /* 0x020BF6..0x020BFA cmpi.w #$18, d6 ; bge.b $20c26 */
L_020BFC:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x020BFC move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2));   /* 0x020BFE lsr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1296u)); /* 0x020C00 addi.w #$1296, d0 */
    push_long(m, r, r->d[6]);                                          /* 0x020C04 movem.l d2-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x00020C0Cu);                                      /* 0x020C08 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020C0C movem.l (a7)+, d2-d6 */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                          /* 0x020C10 move.w #$1, -(a7) */
    push_long(m, r, 0x00020C18u);                                      /* 0x020C14 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020C18:
    r->a[7] += 2u;                                                     /* 0x020C18 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_020BFC;            /* 0x020C1A..0x020C20 btst.b #$0, $13a9(a5) ; bne.b $20bfc */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[7])); /* 0x020C22 add.w d7, d2 */
    goto L_020BF4;                                                     /* 0x020C24 bra.b $20bf4 */
L_020C26:
    push_long(m, r, 0x00020C2Au);                                      /* 0x020C26 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
