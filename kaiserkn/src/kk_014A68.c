/* ROM 0x014A68: start fighter state 0x4D (D6=4, SFX 0x13, clear velocities/timers, state 0x5C=1, prio 0x0B, face opponent); spawn child task 0x1C if A4+6!=0 (SFX 0x87) and advance Kk_0066DE until yield at 0x000A86, or clear state and exit to 0x013A98 if A2+0x5E!=0. */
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

int Kk_014A68(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x014A70u: goto L_014A70;
    case 0x014B2Au: goto L_014B2A;
    default: goto L_014A68;
    }
L_014A68:
    r->d[6] = 0x4u;                                                    /* 0x014A68 moveq #$4, d6 */
    wr16(m, a2 + 0x5Au, 0x004Du);                                      /* 0x014A6A move.w #$4d, $5a(a2) */
L_014A70:
    push_long(m, r, 0x014A74u);                                        /* 0x014A70 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x13u, 0x014A82u) < 0) return -1;             /* 0x014A74..0x014A82 jsr $7c16.l, sound 0x13 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x014A86 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x014A8A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x014A8E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x014A92 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x014A96 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x014A9A clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                                      /* 0x014A9E move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x014AA4 move.w #$b, $10(a2) */
    push_long(m, r, 0x014AAEu);                                        /* 0x014AAA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_014AAE:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_014B32;                      /* 0x014AAE..0x014AB2 tst.w $5e(a2) ; bne.b $14b32 */
    if ((rd8(m, a2 + 0x02u) & 0x08u) != 0u) goto L_014B22;             /* 0x014AB4..0x014ABA btst.b #$3, $2(a2) ; bne.b $14b22 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_014B22;                  /* 0x014ABC..0x014AC0 tst.b $6(a4) ; beq.b $14b22 */
    r->a[0] = rd32(m, a2 + 0x2Cu);                                     /* 0x014AC2 movea.l $2c(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, a2);                                      /* 0x014AC6 move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 0x01u, 0x80u);                                    /* 0x014ACA move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_014ADE;                 /* 0x014AD0..0x014AD6 cmpi.w #$6, $14(a2) ; beq.b $14ade */
    wr8(m, r->a[0] + 0x01u, (uint8_t)(rd8(m, r->a[0] + 0x01u) | 0x40u)); /* 0x014AD8 bset.b #$6, $1(a0) */
L_014ADE:
    wr16(m, r->a[0] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x014ADE move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x014AE4 move.w $c(a2), $c(a0) */
    wr16(m, r->a[0] + 0x12u, rd16(m, a2 + 0x12u));                     /* 0x014AEA move.w $12(a2), $12(a0) */
    wr16(m, r->a[0] + 0x56u, (uint16_t)r->d[6]);                       /* 0x014AF0 move.w d6, $56(a0) */
    wr16(m, r->a[0] + 0x14u, 0x001Cu);                                 /* 0x014AF4 move.w #$1c, $14(a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                      /* 0x014AFA clr.w $1a(a0) */
    push_long(m, r, r->a[0]);                                          /* 0x014AFE move.l a0, -(a7) */
    push_word(m, r, 0x001Cu);                                          /* 0x014B00 move.w #$1c, -(a7) */
    push_long(m, r, 0x014B08u);                                        /* 0x014B04 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x014B08 addq.l #$6, a7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x08u));         /* 0x014B0A bset.b #$3, $2(a2) */
    if (play_sound(m, r, 0x87u, 0x014B1Eu) < 0) return -1;             /* 0x014B10..0x014B1E jsr $7c16.l, sound 0x87 */
L_014B22:
    push_long(m, r, r->d[6]);                                          /* 0x014B22 movem.l d6, -(a7) */
    push_long(m, r, 0x014B2Au);                                        /* 0x014B26 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_014B2A:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x014B2A movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_014AAE;                                                     /* 0x014B2E bra.w $14aae */
L_014B32:
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xF7u));         /* 0x014B32 bclr.b #$3, $2(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x014B38 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x014B3C..0x014B40 clr.w $5e(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
}
