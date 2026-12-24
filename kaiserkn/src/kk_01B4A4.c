/* ROM 0x01B4A4: start fighter move 0x5C (vel 0x60000/-0x2000, lookup script A4, face target, SFX 0x47, optional SFX 0x96D0A, advance 0x0066DE until yield at 0x000A86). */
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

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
}

int Kk_01B4A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01B4B2u: goto L_01B4B2;
    case 0x01B58Au: goto L_01B58A;
    default: goto L_01B4A4;
    }
L_01B4A4:
    wr16(m, a2 + 0x5Au, 0x005Cu);                                      /* 0x01B4A4 move.w #$5c, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x60000u);                                     /* 0x01B4AA move.l #$60000, $34(a2) */
L_01B4B2:
    push_long(m, r, 0x01B4B6u);                                        /* 0x01B4B2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01B4BAu);                                        /* 0x01B4B6 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x47u, 0x01B4C8u) < 0) return -1;             /* 0x01B4BA..0x01B4C8 jsr $7c16.l, sound 0x47 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01B4CC bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Eu);                                      /* 0x01B4D2 move.w #$e, $5c(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                                  /* 0x01B4D8 move.l #$ffffe000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01B4E0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01B4E4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B4E8 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01B4EC clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01B4F0 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01B4F6 clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0x00A3u);                                      /* 0x01B4FA move.w #$a3, $6a(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01B500 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01B512;             /* 0x01B502..0x01B508 btst.b #$0, $c(a2) ; beq.b $1b512 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01B50A neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01B50E neg.l $38(a2) */
L_01B512:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01B58C;                      /* 0x01B512..0x01B516 tst.w $5e(a2) ; bne.b $1b58c */
    if (rd32(m, a2 + 0x38u) == 0u) goto L_01B528;                      /* 0x01B518..0x01B51C tst.l $38(a2) ; beq.b $1b528 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01B528;                      /* 0x01B51E..0x01B522 tst.l $34(a2) ; bne.b $1b528 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01B524 clr.l $38(a2) */
L_01B528:
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01B552;               /* 0x01B528..0x01B52E cmpi.b #$1, $6(a4) ; bne.b $1b552 */
    if ((rd8(m, a2 + 0x03u) & 0x08u) != 0u) goto L_01B558;             /* 0x01B530..0x01B536 btst.b #$3, $3(a2) ; bne.b $1b558 */
    if (play_sound(m, r, 0x9Fu, 0x01B546u) < 0) return -1;             /* 0x01B538..0x01B546 jsr $7c16.l, sound 0x9F */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x01B54A..0x01B550 bset.b #$3, $3(a2) ; bra.b $1b558 */
    goto L_01B558;
L_01B552:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01B552 bclr.b #$3, $3(a2) */
L_01B558:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_01B586;               /* 0x01B558..0x01B55E cmpi.b #$2, $6(a4) ; beq.b $1b586 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01B560 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01B564 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01B586;                        /* 0x01B568 bne.b $1b586 */
    r->d[0] = set_word(r->d[0], 0x0096u);                              /* 0x01B56A move.w #$96, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x01B56E add.w d7, d0 */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_01B57C;                 /* 0x01B570..0x01B576 cmpi.w #$6, $14(a2) ; beq.b $1b57c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x01B578 addi.w #$f0, d0 */
L_01B57C:
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x01B57C move.w d0, -(a7) */
    push_long(m, r, 0x01B584u);                                        /* 0x01B57E jsr $96d0a.l */
    if (sound_arg(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x01B584 addq.l #$2, a7 */
L_01B586:
    push_long(m, r, 0x01B58Au);                                        /* 0x01B586 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B58A:
    goto L_01B512;                                                     /* 0x01B58A bra.b $1b512 */
L_01B58C:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01B58C clr.w $5e(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01B590..0x01B594 clr.w $5c(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
}
