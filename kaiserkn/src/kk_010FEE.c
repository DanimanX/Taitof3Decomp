/* ROM 0x010FEE: fighter special-move task (action 0x11): 29 frames of a shaking two-part sprite, then hold the next animation forever. */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_010FEE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0110DCu: goto L_0110DC;
    case 0x0110A0u: goto L_0110A0;
    case 0x0110EAu: goto L_0110EA;
    default: goto L_010FEE;
    }
L_010FEE:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x010FEE clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x010FF2 move.w #$11, $5a(a2) */
    push_long(m, r, 0x010FFCu);                                        /* 0x010FF8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x93u, 0x01100Au) < 0) return -1;             /* 0x010FFC..0x01100A jsr $7c16.l, sound 0x93 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01100E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x011012 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011016 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01101A clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01101E clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x011022 move.w #$c, $10(a2) */
    push_long(m, r, 0x01102Cu);                                        /* 0x011028 jsr $76f6.w */
    if (Kk_0076F6(m, r) < 0) return -1;
    r->a[3] = rd32(m, a2 + 0xAAu);                                     /* 0x01102C movea.l $aa(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x011030 adda.w #$a, a3 */
    wr16(m, r->a[3] + 0x0Au, 0u);                                      /* 0x011034 clr.w $a(a3) */
    wr16(m, r->a[3] + 0x02u, 0u);                                      /* 0x011038 clr.w $2(a3) */
    wr16(m, r->a[3] + 0x0Cu, 0u);                                      /* 0x01103C clr.w $c(a3) */
    wr16(m, r->a[3] + 0x04u, 0u);                                      /* 0x011040 clr.w $4(a3) */
    wr16(m, r->a[3] + 0x0Eu, 0u);                                      /* 0x011044 clr.w $e(a3) */
    wr16(m, r->a[3] + 0x06u, rd16(m, a2 + 0x10u));                     /* 0x011048 move.w $10(a2), $6(a3) */
    wr16(m, r->a[3] + 0x10u, rd16(m, a2 + 0x10u));                     /* 0x01104E move.w $10(a2), $10(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x011054 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x011058 or.w $c(a2), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01105C move.w d0, $8(a3) */
    wr16(m, r->a[3] + 0x12u, (uint16_t)r->d[0]);                       /* 0x011060 move.w d0, $12(a3) */
    r->d[7] = 0x0u;                                                    /* 0x011064 moveq #$0, d7 */
L_011066:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x011066 addq.w #$1, d7 */
    if ((uint16_t)r->d[7] == 0x001Eu) goto L_0110BA;                   /* 0x011068..0x01106C cmpi.w #$1e, d7 ; beq.b $110ba */
    wr16(m, r->a[3] + 0x02u, (uint16_t)(rd16(m, r->a[3] + 0x02u) - 0x0002u)); /* 0x01106E subq.w #$2, $2(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) + 0x0002u)); /* 0x011072 addq.w #$2, $c(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x16u));                  /* 0x011076 move.w $16(a2), d0 */
    if ((r->d[7] & 0x01u) == 0u) goto L_01108E;                        /* 0x01107A..0x01107E btst.b #$0, d7 ; beq.b $1108e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x02u));             /* 0x011080 move.w $2(a3), d0 */
    wr16(m, r->a[3] + 0x02u, rd16(m, r->a[3] + 0x0Cu));                /* 0x011084 move.w $c(a3), $2(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)r->d[0]);                       /* 0x01108A move.w d0, $c(a3) */
L_01108E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x01108E move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x011092 add.w $16(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]);                               /* 0x011096 move.w d0, (a3) */
    push_long(m, r, r->a[3]);                                          /* 0x011098 movem.l a3, -(a7) */
    push_long(m, r, 0x0110A0u);                                        /* 0x01109C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0110A0:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x0110A0 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    if ((r->d[7] & 0x01u) == 0u) goto L_011066;                        /* 0x0110A4..0x0110A8 btst.b #$0, d7 ; beq.b $11066 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x02u));             /* 0x0110AA move.w $2(a3), d0 */
    wr16(m, r->a[3] + 0x02u, rd16(m, r->a[3] + 0x0Cu));                /* 0x0110AE move.w $c(a3), $2(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)r->d[0]);                       /* 0x0110B4..0x0110B8 move.w d0, $c(a3) ; bra.b $11066 */
    goto L_011066;
L_0110BA:
    if (play_sound(m, r, 0x38u, 0x0110C8u) < 0) return -1;             /* 0x0110BA..0x0110C8 jsr $7c16.l, sound 0x38 */
    r->a[4] += 0x10u;                                                  /* 0x0110CC lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0110D0 clr.w $62(a2) */
L_0110D4:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x16u));                  /* 0x0110D4 move.w $16(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[4] + 0x02u))); /* 0x0110D8 add.w $2(a4), d0 */
L_0110DC:
    wr16(m, r->a[3], (uint16_t)r->d[0]);                               /* 0x0110DC move.w d0, (a3) */
    wr16(m, r->a[3] + 0x0Au, (uint16_t)r->d[0]);                       /* 0x0110DE move.w d0, $a(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x0110E2 movem.l a3, -(a7) */
    push_long(m, r, 0x0110EAu);                                        /* 0x0110E6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0110EA:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x0110EA movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_0110D4;                                                     /* 0x0110EE bra.b $110d4 */
}
