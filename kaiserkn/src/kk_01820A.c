/* ROM 0x01820A: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x016B4C: 0x01820A (move 43); other entries 0x0182BE. */
#include "kk_auto.h"

int Kk_01820A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0182BEu: goto L_0182BE;
    case 0x0182BCu: goto L_0182BC;
    default: goto L_01820A;
    }
L_01820A:
    wr16(m, a2 + 0x5Au, 0x0063u);                                      /* 0x01820A move.w #$63, $5a(a2) */
    push_long(m, r, 0x018214u);                                        /* 0x018210 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x018214 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x018218 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01821C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x018220 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x018224 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x018228 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01822C move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x182CAu);                                     /* 0x018232 move.l #$182ca, $b8(a2) */
    push_long(m, r, 0x01823Eu);                                        /* 0x01823A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01823E:
    if (rd16(m, a2 + 0x54u) != 0u) { r->pc = 0x0182D8u; return 0; }    /* 0x01823E..0x018242 tst.w $54(a2) ; bne.w $182d8 */
    if (rd8(m, a2 + 0x5Eu) != 0u) goto L_0182BE;                       /* 0x018246..0x01824A tst.b $5e(a2) ; bne.b $182be */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018272;                      /* 0x01824C..0x018250 tst.l $34(a2) ; bne.b $18272 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_0182B4;                  /* 0x018252..0x018256 tst.b $6(a4) ; beq.b $182b4 */
    wr16(m, a2 + 0x5Cu, 0x0004u);                                      /* 0x018258 move.w #$4, $5c(a2) */
    wr32(m, a2 + 0x34u, 0x70000u);                                     /* 0x01825E move.l #$70000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_018272;             /* 0x018266..0x01826C btst.b #$0, $c(a2) ; beq.b $18272 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01826E neg.l $34(a2) */
L_018272:
    if (rd8(m, r->a[5] + 0x6175u) != 0u) goto L_0182BE;                /* 0x018272..0x018276 tst.b $6175(a5) ; bne.w $182be */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x01827A move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x01827E andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x018282 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x018284 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x018286 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x018288 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x01828C andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x018290 eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_0182BE;                      /* 0x018292..0x018296 cmpi.b #$2, d0 ; beq.w $182be */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01829A move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01829E andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_0182B4;                        /* 0x0182A2 bne.b $182b4 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x0182A4 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x0182A8 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x0182AA move.w #$26, -(a7) */
    push_long(m, r, 0x0182B2u);                                        /* 0x0182AE jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0182B2 addq.l #$6, a7 */
L_0182B4:
    push_long(m, r, 0x0182B8u);                                        /* 0x0182B4 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x0182BCu);                                        /* 0x0182B8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0182BC:
    goto L_01823E;                                                     /* 0x0182BC bra.b $1823e */
L_0182BE:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0182BE clr.w $5e(a2) */
    wr16(m, a2 + 0x34u, 0u);                                           /* 0x0182C2..0x0182C6 clr.w $34(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
}
