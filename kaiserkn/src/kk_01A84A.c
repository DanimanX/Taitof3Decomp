/* ROM 0x01A84A: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A84A (move 1E), 0x01A874 (move 1F). */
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

int Kk_01A84A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A874u: goto L_01A874;
    case 0x01A924u: goto L_01A924;
    default: goto L_01A84A;
    }
L_01A84A:
    if (play_sound(m, r, 0x40u, 0x01A858u) < 0) return -1;             /* 0x01A84A..0x01A858 jsr $7c16.l, sound 0x40 */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x01A85C move.w #$31, $5a(a2) */
    wr32(m, a2 + 0x34u, 0xFFFC0000u);                                  /* 0x01A862 move.l #$fffc0000, $34(a2) */
    wr32(m, a2 + 0x38u, 0x2000u);                                      /* 0x01A86A..0x01A872 move.l #$2000, $38(a2) ; bra.b $1a89c */
    goto L_01A89C;
L_01A874:
    if (play_sound(m, r, 0x41u, 0x01A882u) < 0) return -1;             /* 0x01A874..0x01A882 jsr $7c16.l, sound 0x41 */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x01A886 move.w #$32, $5a(a2) */
    wr32(m, a2 + 0x34u, 0xFFFB0000u);                                  /* 0x01A88C move.l #$fffb0000, $34(a2) */
    wr32(m, a2 + 0x38u, 0x2800u);                                      /* 0x01A894 move.l #$2800, $38(a2) */
L_01A89C:
    push_long(m, r, 0x01A8A0u);                                        /* 0x01A89C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01A8A4u);                                        /* 0x01A8A0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x98u, 0x01A8B2u) < 0) return -1;             /* 0x01A8A4..0x01A8B2 jsr $7c16.l, sound 0x98 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01A8B6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01A8BA clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                      /* 0x01A8BE move.w #$3, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01A8C4 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01A8C8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01A8CE clr.w $54(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01A8D2 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01A8E4;             /* 0x01A8D4..0x01A8DA btst.b #$0, $c(a2) ; bne.b $1a8e4 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01A8DC neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01A8E0 neg.l $38(a2) */
L_01A8E4:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x01A8E4 addq.w #$1, d7 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01A8FA;                      /* 0x01A8E6..0x01A8EA tst.w $5e(a2) ; beq.b $1a8fa */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01A8EC clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01A8F0 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01A8F4 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01A8F8 jmp (a0) */
    return 0;
L_01A8FA:
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A906;                      /* 0x01A8FA..0x01A8FE tst.l $34(a2) ; bne.b $1a906 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01A900..0x01A904 clr.l $38(a2) ; bra.b $1a920 */
    goto L_01A920;
L_01A906:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01A906 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01A90A andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01A920;                        /* 0x01A90E bne.b $1a920 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x01A910 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x01A914 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x01A916 move.w #$26, -(a7) */
    push_long(m, r, 0x01A91Eu);                                        /* 0x01A91A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01A91E addq.l #$6, a7 */
L_01A920:
    push_long(m, r, 0x01A924u);                                        /* 0x01A920 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01A924:
    goto L_01A8E4;                                                     /* 0x01A924 bra.b $1a8e4 */
}
