/* ROM 0x0534E2: start of the versus screen: clears its flags, picks the entry of the table 0x053610 from who plays and who won, prepares the screen and jumps to the entry handler */
#include "kk_auto.h"

/* ROM 0x000C34: kill the task slots of the number in the stack and start it again */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                      /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    return Kk_000C3C(m, r);                                            /* 0x000C3C */
}


int Kk_0534E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000534E2u: goto L_0534E2;
    case 0x0005356Eu: goto L_05356E;
    case 0x00053572u: goto L_053572;
    default: goto L_0534E2;
    }

L_0534E2:
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x0534E2 clr.w -$1e96(a5) */
    wr8(m, a5 + 0x6316u, 0u);                                          /* 0x0534E6 clr.b $6316(a5) */
    wr8(m, a5 + 0x6317u, 0u);                                          /* 0x0534EA clr.b $6317(a5) */
    wr8(m, a5 + 0x6318u, 0u);                                          /* 0x0534EE clr.b $6318(a5) */
    wr8(m, a5 + 0x631Au, 0u);                                          /* 0x0534F2 clr.b $631a(a5) */
    wr16(m, a5 + 0x6364u, 0u);                                         /* 0x0534F6 clr.w $6364(a5) */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x4u));      /* 0x0534FA bset.b #$2, $6316(a5) */
    r->a[2] = a5 + 0x31CCu;                                            /* 0x053500 lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x053504 lea.l $33cc(a5), a3 */
    r->d[0] = 0u;                                                      /* 0x053508 moveq #$0, d0 */
    if ((int8_t)rd8(m, r->a[2] + 0x2u) < 0) goto L_053522;             /* 0x05350A..0x05350E tst.b $2(a2) ; bmi.w $53522 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0018u)); /* 0x053512 addi.w #$18, d0 */
    if ((int8_t)rd8(m, r->a[3] + 0x2u) < 0) goto L_053522;             /* 0x053516..0x05351A tst.b $2(a3) ; bmi.w $53522 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0018u)); /* 0x05351E addi.w #$18, d0 */
L_053522:
    if (rd8(m, r->a[2] + 0xE5u) != 0u) goto L_053536;                  /* 0x053522..0x053526 tst.b $e5(a2) ; bne.w $53536 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x05352A addq.w #$8, d0 */
    if (rd8(m, r->a[3] + 0xE5u) != 0u) goto L_053536;                  /* 0x05352C..0x053530 tst.b $e5(a3) ; bne.w $53536 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x053534 addq.w #$8, d0 */
L_053536:
    r->a[1] = 0x00053610u;                                             /* 0x053536 lea.l $53610(pc), a1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x05353A move.w (a1, d0.w), d1 */
    wr8(m, a5 + 0x631Bu, (uint8_t)r->d[1]);                            /* 0x05353E move.b d1, $631b(a5) */
    if (rd16(m, a5 + 0x45ACu) != 0x000Bu) goto L_05355C;               /* 0x053542..0x053548 cmpi.w #$b, $45ac(a5) ; bne.w $5355c */
    if ((uint8_t)r->d[1] == 0x02u) { r->pc = 0x00053AD2u; return 0; }  /* 0x05354C..0x053550 cmpi.b #$2, d1 ; beq.w $53ad2 */
    if ((uint8_t)r->d[1] == 0x03u) { r->pc = 0x00053AD2u; return 0; }  /* 0x053554..0x053558 cmpi.b #$3, d1 ; beq.w $53ad2 */
L_05355C:
    push_long(m, r, r->a[1]);                                          /* 0x05355C movem.l d0-d1/a1, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->pc = 0x00053560u;                                               /* stops before 0x053560 jsr $64e96.l (0x053560-0x05356A: kk_004CD4.c) */
    return 0;
L_05356E:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05356E movem.l (a7)+, d0-d1/a1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
L_053572:
    push_long(m, r, r->d[1]);                                          /* 0x053572 move.l d1, -(a7) */
    push_word(m, r, 0x003Bu);                                          /* 0x053574 move.w #$3b, -(a7) */
    push_long(m, r, 0x0005357Cu);                                      /* 0x053578 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x05357C addq.l #$6, a7 */
    r->a[0] = rd32(m, r->a[1] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05357E movea.l $2(a1, d0.w), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1] + 0x00000004u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x053582 move.b $4(a1, d0.w), d0 */
    r->pc = r->a[0];                                                   /* 0x053586 jmp (a0) */
    return 0;
}
