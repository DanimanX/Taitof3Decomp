/* ROM 0x016A4C: fighter move code reached through the jump table at 0x0153B2: 0x016A4C (animation 0x64/0x65, sound
 * 0xC0/0x8E). */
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

int Kk_016A4C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016B06u: goto L_016B06;
    case 0x016B20u: goto L_016B20;
    default: goto L_016A4C;
    }
L_016A4C:
    wr16(m, a2 + 0x5Au, 0x0064u);                                      /* 0x016A4C move.w #$64, $5a(a2) */
    push_long(m, r, 0x016A56u);                                        /* 0x016A52 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0xC0u, 0x016A64u) < 0) return -1;             /* 0x016A56..0x016A64 jsr $7c16.l, sound 0xC0 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x016A68 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x016A6C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x016A70 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x016A74 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x016A78 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x016A7C clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                                      /* 0x016A80 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x016A86 move.w #$b, $10(a2) */
    push_long(m, r, 0x016A90u);                                        /* 0x016A8C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], 0x003Cu);                              /* 0x016A90 move.w #$3c, d7 */
L_016A94:
    if ((rd8(m, a2 + 0x02u) & 0x08u) != 0u) goto L_016AFE;             /* 0x016A94..0x016A9A btst.b #$3, $2(a2) ; bne.b $16afe */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_016B02;                  /* 0x016A9C..0x016AA0 tst.b $6(a4) ; beq.b $16b02 */
    r->a[0] = rd32(m, a2 + 0x2Cu);                                     /* 0x016AA2 movea.l $2c(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, a2);                                      /* 0x016AA6 move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 0x01u, 0x80u);                                    /* 0x016AAA move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_016ABE;                 /* 0x016AB0..0x016AB6 cmpi.w #$6, $14(a2) ; beq.b $16abe */
    wr8(m, r->a[0] + 0x01u, (uint8_t)(rd8(m, r->a[0] + 0x01u) | 0x40u)); /* 0x016AB8 bset.b #$6, $1(a0) */
L_016ABE:
    wr16(m, r->a[0] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x016ABE move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x016AC4 move.w $c(a2), $c(a0) */
    wr16(m, r->a[0] + 0x12u, rd16(m, a2 + 0x12u));                     /* 0x016ACA move.w $12(a2), $12(a0) */
    wr16(m, r->a[0] + 0x14u, 0x0055u);                                 /* 0x016AD0 move.w #$55, $14(a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                      /* 0x016AD6 clr.w $1a(a0) */
    push_long(m, r, r->a[0]);                                          /* 0x016ADA move.l a0, -(a7) */
    push_word(m, r, 0x0055u);                                          /* 0x016ADC move.w #$55, -(a7) */
    push_long(m, r, 0x016AE4u);                                        /* 0x016AE0 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x016AE4 addq.l #$6, a7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x08u));         /* 0x016AE6 bset.b #$3, $2(a2) */
    if (play_sound(m, r, 0x8Eu, 0x016AFAu) < 0) return -1;             /* 0x016AEC..0x016AFA jsr $7c16.l, sound 0x8E */
L_016AFE:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x016AFE subq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_016B08;                 /* 0x016B00 bmi.b $16b08 */
L_016B02:
    push_long(m, r, 0x016B06u);                                        /* 0x016B02 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_016B06:
    goto L_016A94;                                                     /* 0x016B06 bra.b $16a94 */
L_016B08:
    wr16(m, a2 + 0x5Au, 0x0065u);                                      /* 0x016B08 move.w #$65, $5a(a2) */
    push_long(m, r, 0x016B12u);                                        /* 0x016B0E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x016B12 clr.w $62(a2) */
L_016B16:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_016B22;                      /* 0x016B16..0x016B1A tst.w $5e(a2) ; bne.b $16b22 */
    push_long(m, r, 0x016B20u);                                        /* 0x016B1C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_016B20:
    goto L_016B16;                                                     /* 0x016B20 bra.b $16b16 */
L_016B22:
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xF7u));         /* 0x016B22 bclr.b #$3, $2(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x016B28 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x016B2C..0x016B30 clr.w $5e(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
}
