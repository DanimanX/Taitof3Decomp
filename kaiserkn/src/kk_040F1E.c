/* ROM 0x040F1E: tasks started at 0x040EF8 (entry 0x040F1E) and 0x040F0A (entry 0x040F24): run the script A4 six times as task 0x14, play sound 0x1F5/0x1F6 and hold the player's $62 at 0 for 8 frames */
/* DATA 0x040FBA-0x040FF9: 8 records of 4 words, read through lea $40fba(pc),a3 at 0x04104C; the jsr $cfe at 0x040FB6 never returns */
#include "kk_auto.h"

/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

int Kk_040F1E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040F1Eu: goto L_040F1E;
    case 0x00040F24u: goto L_040F24;
    case 0x00040F4Cu: goto L_040F4C;
    case 0x00040FACu: goto L_040FAC;
    default: return -1;
    }
L_040F1E:
    r->a[4] = 0x00040FFAu;                                              /* 0x040F1E lea $40ffa(pc),a4 */
    goto L_040F28;                                                      /* 0x040F22 bra $40f28 */
L_040F24:
    r->a[4] = 0x0004100Au;                                              /* 0x040F24 lea $4100a(pc),a4 */
L_040F28:
    push_word(m, r, 0x0014u);                                           /* 0x040F28 move.w #$14,-(a7) */
    push_long(m, r, 0x00040F30u);   /* 0x040F2C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x040F30 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4566u, 0u);                                      /* 0x040F32 sf $4566(a5) */
    r->d[7] = 5u;                                                       /* 0x040F36 moveq #$5,d7 */
L_040F38:
    push_long(m, r, r->a[4]);                                           /* 0x040F38 move.l a4,-(a7) */
    push_word(m, r, 0x0014u);                                           /* 0x040F3A move.w #$14,-(a7) */
    push_long(m, r, 0x00040F42u); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x040F3E jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x040F42 addq.l #6,a7 */
    push_word(m, r, 0x0001u);                                           /* 0x040F44 move.w #$1,-(a7) */
    push_long(m, r, 0x00040F4Cu); r->pc = 0x00000A86u; return 0;        /* 0x040F48 jsr $a86.w */
L_040F4C:
    r->a[7] += 2u;                                                      /* 0x040F4C addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x040F4E dbra d7,$40f38 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_040F38;                    /* dbra taken */
    if (r->a[4] == 0x0004100Au) goto L_040F7C;                          /* 0x040F52 cmpa.l #$4100a,a4; 0x040F58 beq $40f7c */
    push_word(m, r, 0x01F5u);                                           /* 0x040F5A move.w #$1f5,-(a7) */
    push_long(m, r, 0x00040F64u); if (sKk_096D0A(m, r) < 0) return -1;  /* 0x040F5E jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x040F64 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4562u, 0x10u);                                   /* 0x040F66 move.b #$10,$4562(a5) */
    push_word(m, r, 0x0006u);                                           /* 0x040F6C move.w #$6,-(a7) */
    push_long(m, r, 0x00040F74u); if (Kk_000BEA(m, r) < 0) return -1;   /* 0x040F70 jsr $bea.w */
    r->a[7] += 2u;                                                      /* 0x040F74 addq.l #2,a7 */
    r->a[4] = r->a[5] + 0x31CCu;                                        /* 0x040F76 lea $31cc(a5),a4 */
    goto L_040F9C;                                                      /* 0x040F7A bra $40f9c */
L_040F7C:
    push_word(m, r, 0x01F6u);                                           /* 0x040F7C move.w #$1f6,-(a7) */
    push_long(m, r, 0x00040F86u); if (sKk_096D0A(m, r) < 0) return -1;  /* 0x040F80 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x040F86 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x4562u, 0x11u);                                   /* 0x040F88 move.b #$11,$4562(a5) */
    push_word(m, r, 0x0007u);                                           /* 0x040F8E move.w #$7,-(a7) */
    push_long(m, r, 0x00040F96u); if (Kk_000BEA(m, r) < 0) return -1;   /* 0x040F92 jsr $bea.w */
    r->a[7] += 2u;                                                      /* 0x040F96 addq.l #2,a7 */
    r->a[4] = r->a[5] + 0x33CCu;                                        /* 0x040F98 lea $33cc(a5),a4 */
L_040F9C:
    r->d[7] = set_word(r->d[7], 0x0007u);                               /* 0x040F9C move.w #$7,d7 */
L_040FA0:
    wr16(m, r->a[4] + 0x62u, 0u);                                       /* 0x040FA0 clr.w $62(a4) */
    push_word(m, r, 0x0001u);                                           /* 0x040FA4 move.w #$1,-(a7) */
    push_long(m, r, 0x00040FACu); r->pc = 0x00000A86u; return 0;        /* 0x040FA8 jsr $a86.w */
L_040FAC:
    r->a[7] += 2u;                                                      /* 0x040FAC addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x040FAE dbra d7,$40fa0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_040FA0;                    /* dbra taken */
    wr16(m, r->a[4] + 0x58u, 0u);                                       /* 0x040FB2 clr.w $58(a4) */
    push_long(m, r, 0x00040FBAu); r->pc = 0x00000CFEu; return 0;        /* 0x040FB6 jsr $cfe.w */
}
