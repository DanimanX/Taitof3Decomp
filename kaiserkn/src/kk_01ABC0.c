/* ROM 0x01ABC0: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01ABC0 (move 26), 0x01AC96 (move 2D); other entries 0x01AC5E. */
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

int Kk_01ABC0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01AC5Eu: goto L_01AC5E;
    case 0x01AC96u: goto L_01AC96;
    case 0x01AC88u: goto L_01AC88;
    case 0x01ACE2u: goto L_01ACE2;
    default: goto L_01ABC0;
    }
L_01ABC0:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01ABC0 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x01ABC4 move.w #$11, $5a(a2) */
    push_long(m, r, 0x01ABCEu);                                        /* 0x01ABCA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_word(m, r, 0x0010u);                                          /* 0x01ABCE move.w #$10, -(a7) */
    push_long(m, r, 0x01ABD6u);                                        /* 0x01ABD2 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 0x2u;                                                   /* 0x01ABD6 addq.l #$2, a7 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01ABD8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01ABDC clr.l $38(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01ABE0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01ABE4 clr.l $38(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01ABE8 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01ABEC move.w #$c, $10(a2) */
    push_long(m, r, 0x01ABF6u);                                        /* 0x01ABF2 jsr $76f6.w */
    if (Kk_0076F6(m, r) < 0) return -1;
    r->d[7] = 0x0u;                                                    /* 0x01ABF6 moveq #$0, d7 */
L_01ABF8:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01AC8C;                      /* 0x01ABF8..0x01ABFC tst.w $5e(a2) ; bne.w $1ac8c */
    if ((uint16_t)r->d[7] != 0u) goto L_01AC1E;                        /* 0x01AC00..0x01AC02 tst.w d7 ; bne.b $1ac1e */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01AC84;                  /* 0x01AC04..0x01AC08 tst.b $6(a4) ; beq.b $1ac84 */
    wr32(m, a2 + 0x3Cu, 0x20000u);                                     /* 0x01AC0A move.l #$20000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFE000u);                                  /* 0x01AC12 move.l #$ffffe000, $40(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01AC1A..0x01AC1C moveq #$ff, d7 ; bra.b $1ac84 */
    goto L_01AC84;
L_01AC1E:
    if ((int16_t)(uint16_t)r->d[7] >= 0) goto L_01AC4C;                /* 0x01AC1E..0x01AC20 tst.w d7 ; bpl.b $1ac4c */
    if (rd32(m, a2 + 0x08u) != 0u) goto L_01AC84;                      /* 0x01AC22..0x01AC26 tst.l $8(a2) ; bne.b $1ac84 */
    if (play_sound(m, r, 0x96u, 0x01AC36u) < 0) return -1;             /* 0x01AC28..0x01AC36 jsr $7c16.l, sound 0x96 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01AC3A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01AC3E clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x01AC42 lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01AC46 clr.w $62(a2) */
    r->d[7] = 0x1u;                                                    /* 0x01AC4A moveq #$1, d7 */
L_01AC4C:
    if (rd16(m, a2 + 0x62u) != 0x0010u) goto L_01AC84;                 /* 0x01AC4C..0x01AC52 cmpi.w #$10, $62(a2) ; bne.b $1ac84 */
    if (rd16(m, 0x1FFFFEu) != 0x0001u) goto L_01AC72;                  /* 0x01AC54..0x01AC5C cmpi.w #$1, $1ffffe.l ; bne.b $1ac72 ; the ROM word is 3, so the game never takes this path (entry 0x01AC5E only for the capture) */
L_01AC5E:
    if (play_sound(m, r, 0x46u, 0x01AC6Cu) < 0) return -1;             /* 0x01AC5E..0x01AC6C jsr $7c16.l, sound 0x46 */
    goto L_01AC84;                                                     /* 0x01AC70 bra.b $1ac84 */
L_01AC72:
    if (play_sound(m, r, 0x0Au, 0x01AC80u) < 0) return -1;             /* 0x01AC72..0x01AC80 jsr $7c16.l, sound 0x0A */
L_01AC84:
    push_long(m, r, 0x01AC88u);                                        /* 0x01AC84 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01AC88:
    goto L_01ABF8;                                                     /* 0x01AC88 bra.w $1abf8 */
L_01AC8C:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01AC8C clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01AC90 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01AC94 jmp (a0) */
    return 0;
L_01AC96:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01AC96 move.w #$14, $5a(a2) */
    push_long(m, r, 0x01ACA0u);                                        /* 0x01AC9C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01ACA0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01ACA4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01ACA8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01ACAC clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01ACB0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01ACB4 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x1ACECu);                                     /* 0x01ACBA move.l #$1acec, $b8(a2) */
    if (rd16(m, 0x1FFFFEu) == 0x0001u) goto L_01ACD4;                  /* 0x01ACC2..0x01ACCA cmpi.w #$1, $1ffffe.l ; beq.b $1acd4 */
    wr32(m, a2 + 0xB8u, 0x1AD02u);                                     /* 0x01ACCC move.l #$1ad02, $b8(a2) */
L_01ACD4:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01ACE4;                      /* 0x01ACD4..0x01ACD8 tst.w $5e(a2) ; bne.b $1ace4 */
    push_long(m, r, 0x01ACDEu);                                        /* 0x01ACDA jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01ACE2u);                                        /* 0x01ACDE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01ACE2:
    goto L_01ACD4;                                                     /* 0x01ACE2 bra.b $1acd4 */
L_01ACE4:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01ACE4..0x01ACE8 clr.w $5e(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
}
