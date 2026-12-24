/* ROM 0x01E226: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E270 (move 7), 0x01E284 (move 8), 0x01E298 (move 9), 0x01E30C (move A), 0x01E35E (move B), 0x01E36A (move C),
 * 0x01E372 (move D), 0x01E394 (move E), 0x01E3C8 (move F/10), 0x01E3F6 (move 11/12/13), 0x01E486 (move 14/15), 0x01E4CA (move
 * 16/17); other entries 0x01E226. */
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

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_01E226(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E280u: goto L_01E280;
    case 0x01E294u: goto L_01E294;
    case 0x01E2A8u: goto L_01E2A8;
    case 0x01E370u: goto L_01E370;
    case 0x01E378u: goto L_01E378;
    case 0x01E39Au: goto L_01E39A;
    case 0x01E270u: goto L_01E270;
    case 0x01E284u: goto L_01E284;
    case 0x01E298u: goto L_01E298;
    case 0x01E30Cu: goto L_01E30C;
    case 0x01E35Eu: goto L_01E35E;
    case 0x01E36Au: goto L_01E36A;
    case 0x01E372u: goto L_01E372;
    case 0x01E394u: goto L_01E394;
    case 0x01E3C8u: goto L_01E3C8;
    case 0x01E3F6u: goto L_01E3F6;
    case 0x01E486u: goto L_01E486;
    case 0x01E4CAu: goto L_01E4CA;
    default: goto L_01E226;
    }
L_01E226:
    r->a[0] = 0x01E1FCu;                                               /* 0x01E226 lea.l $1e1fc(pc), a0 */
    r->a[1] = 0x01E202u;                                               /* 0x01E22A lea.l $1e202(pc), a1 */
    push_long(m, r, 0x01E232u);                                        /* 0x01E22E jsr $77f0.w */
    if (Kk_0077F0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_01E23E;                 /* 0x01E232..0x01E234 tst.w d0 ; bmi.b $1e23e */
    r->a[7] += 0x4u;                                                   /* 0x01E236 addq.l #$4, a7 */
    r->pc = rd32(m, 0x01E1E8u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01E238 jmp ([$2e1e8, pc, d7.w * 4]) */
    return 0;
L_01E23E:
    r->a[0] = 0x01E21Cu;                                               /* 0x01E23E lea.l $1e21c(pc), a0 */
    r->a[1] = 0x01E221u;                                               /* 0x01E242 lea.l $1e221(pc), a1 */
    push_long(m, r, 0x01E24Au);                                        /* 0x01E246 jsr $77f0.w */
    if (Kk_0077F0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_01E256;                 /* 0x01E24A..0x01E24C tst.w d0 ; bmi.b $1e256 */
    r->a[7] += 0x4u;                                                   /* 0x01E24E addq.l #$4, a7 */
    r->pc = rd32(m, 0x01E208u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01E250 jmp ([$2e208, pc, d7.w * 4]) */
    return 0;
L_01E256:
    r->a[0] = 0x01E1E0u;                                               /* 0x01E256 lea.l $1e1e0(pc), a0 */
    r->a[1] = 0x01E1E4u;                                               /* 0x01E25A lea.l $1e1e4(pc), a1 */
    push_long(m, r, 0x01E262u);                                        /* 0x01E25E jsr $77f0.w */
    if (Kk_0077F0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_01E26E;                 /* 0x01E262..0x01E264 tst.w d0 ; bmi.b $1e26e */
    r->a[7] += 0x4u;                                                   /* 0x01E266 addq.l #$4, a7 */
    r->pc = rd32(m, 0x01E1CCu + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01E268 jmp ([$2e1cc, pc, d7.w * 4]) */
    return 0;
L_01E26E:
    r->pc = rd32(m, r->a[7]);                                          /* 0x01E26E rts */
    r->a[7] += 4u;
    if (r->pc == 0x01E280u) goto L_01E280;
    if (r->pc == 0x01E294u) goto L_01E294;
    if (r->pc == 0x01E2A8u) goto L_01E2A8;
    if (r->pc == 0x01E370u) goto L_01E370;
    if (r->pc == 0x01E378u) goto L_01E378;
    if (r->pc == 0x01E39Au) goto L_01E39A;
    return 0;
L_01E270:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E3F6;                     /* 0x01E270..0x01E276 btst.b #$7, $0(a2) ; bne.w $1e3f6 */
    r->d[7] = 0x0u;                                                    /* 0x01E27A moveq #$0, d7 */
    push_long(m, r, 0x01E280u);                                        /* 0x01E27C jsr $1e226(pc) */
    goto L_01E226;
L_01E280:
    goto L_01E2A8;                                                     /* 0x01E280 bra.w $1e2a8 */
L_01E284:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E3F6;                     /* 0x01E284..0x01E28A btst.b #$7, $0(a2) ; bne.w $1e3f6 */
    r->d[7] = 0x1u;                                                    /* 0x01E28E moveq #$1, d7 */
    push_long(m, r, 0x01E294u);                                        /* 0x01E290 jsr $1e226(pc) */
    goto L_01E226;
L_01E294:
    goto L_01E2A8;                                                     /* 0x01E294 bra.w $1e2a8 */
L_01E298:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E3F6;                     /* 0x01E298..0x01E29E btst.b #$7, $0(a2) ; bne.w $1e3f6 */
    r->d[7] = 0x2u;                                                    /* 0x01E2A2 moveq #$2, d7 */
    push_long(m, r, 0x01E2A8u);                                        /* 0x01E2A4 jsr $1e226(pc) */
    goto L_01E226;
L_01E2A8:
    push_long(m, r, 0x01E2AEu);                                        /* 0x01E2A8 jsr $76f0.l */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01E2B4u);                                        /* 0x01E2AE jsr $7722.l */
    if (Kk_007722(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] > 0x004Eu) goto L_01E2CA;                    /* 0x01E2B4..0x01E2B8 cmpi.w #$4e, d0 ; bhi.b $1e2ca */
    r->d[0] = set_word(r->d[0], 0x0021u);                              /* 0x01E2BA move.w #$21, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01E2BE moveq #$1, d1 */
    push_long(m, r, 0x01E2C4u);                                        /* 0x01E2C0 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01E9C8u; return 0; } /* 0x01E2C4..0x01E2C6 tst.w d0 ; bpl.w $1e9c8 */
L_01E2CA:
    if (play_sound(m, r, 0xADu, 0x01E2D8u) < 0) return -1;             /* 0x01E2CA..0x01E2D8 jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x62u, 0x01E2EAu) < 0) return -1;             /* 0x01E2DC..0x01E2EA jsr $7c16.l, sound 0x62 */
    push_long(m, r, 0x01E2F2u);                                        /* 0x01E2EE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x42) goto L_01E302;             /* 0x01E2F2..0x01E2F6 cmpi.w #$42, d0 ; ble.b $1e302 */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x01E2F8..0x01E2FE move.w #$1f, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01E302:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01E302..0x01E308 move.w #$15, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01E30C:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E486;                     /* 0x01E30C..0x01E312 btst.b #$7, $0(a2) ; bne.w $1e486 */
L_01E316:
    if (play_sound(m, r, 0xAEu, 0x01E324u) < 0) return -1;             /* 0x01E316..0x01E324 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E336u) < 0) return -1;             /* 0x01E328..0x01E336 jsr $7c16.l, sound 0x63 */
    push_long(m, r, 0x01E340u);                                        /* 0x01E33A jsr $76f0.l */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01E344u);                                        /* 0x01E340 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x44) goto L_01E354;             /* 0x01E344..0x01E348 cmpi.w #$44, d0 ; ble.b $1e354 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01E34A..0x01E350 move.w #$20, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01E354:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x01E354..0x01E35A move.w #$16, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01E35E:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E486;                     /* 0x01E35E..0x01E364 btst.b #$7, $0(a2) ; bne.w $1e486 */
    goto L_01E316;                                                     /* 0x01E368 bra.b $1e316 */
L_01E36A:
    r->d[7] = 0x0u;                                                    /* 0x01E36A moveq #$0, d7 */
    push_long(m, r, 0x01E370u);                                        /* 0x01E36C jsr $1e226(pc) */
    goto L_01E226;
L_01E370:
    goto L_01E378;                                                     /* 0x01E370 bra.b $1e378 */
L_01E372:
    r->d[7] = 0x1u;                                                    /* 0x01E372 moveq #$1, d7 */
    push_long(m, r, 0x01E378u);                                        /* 0x01E374 jsr $1e226(pc) */
    goto L_01E226;
L_01E378:
    if (play_sound(m, r, 0xACu, 0x01E386u) < 0) return -1;             /* 0x01E378..0x01E386 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x01E38A..0x01E390 move.w #$29, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01E394:
    r->d[7] = 0x2u;                                                    /* 0x01E394 moveq #$2, d7 */
    push_long(m, r, 0x01E39Au);                                        /* 0x01E396 jsr $1e226(pc) */
    goto L_01E226;
L_01E39A:
    if (play_sound(m, r, 0xADu, 0x01E3A8u) < 0) return -1;             /* 0x01E39A..0x01E3A8 jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x62u, 0x01E3BAu) < 0) return -1;             /* 0x01E3AC..0x01E3BA jsr $7c16.l, sound 0x62 */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x01E3BE..0x01E3C4 move.w #$2a, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01E3C8:
    if (play_sound(m, r, 0xAEu, 0x01E3D6u) < 0) return -1;             /* 0x01E3C8..0x01E3D6 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E3E8u) < 0) return -1;             /* 0x01E3DA..0x01E3E8 jsr $7c16.l, sound 0x63 */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x01E3EC..0x01E3F2 move.w #$2b, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01E3F6:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01E270;                        /* 0x01E3F6..0x01E3F8 tst.b (a2) ; bpl.w $1e270 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01E3FC move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01E400 not.b d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_01E448;                         /* 0x01E402 beq.b $1e448 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01E404 andi.b #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x01E408 subq.w #$1, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_01E448;                        /* 0x01E40A beq.w $1e448 */
    push_long(m, r, 0x01E414u);                                        /* 0x01E40E jsr $7722.l */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0x58) goto L_01E448;              /* 0x01E414..0x01E418 cmpi.w #$58, d0 ; blt.b $1e448 */
    if ((int16_t)(uint16_t)r->d[0] > 0x80) goto L_01E448;              /* 0x01E41A..0x01E41E cmpi.w #$80, d0 ; bgt.b $1e448 */
    r->d[1] = set_word(r->d[1], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x01E420 move.w ([$6c, a2], $8), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a2 + 0x08u))); /* 0x01E428 sub.w $8(a2), d1 */
    if ((int16_t)(uint16_t)r->d[1] < -0x20) goto L_01E448;             /* 0x01E42C..0x01E430 cmpi.w #$ffe0, d1 ; blt.b $1e448 */
    if ((int16_t)(uint16_t)r->d[1] > 0x20) goto L_01E448;              /* 0x01E432..0x01E436 cmpi.w #$20, d1 ; bgt.b $1e448 */
    r->d[0] = set_word(r->d[0], 0x0024u);                              /* 0x01E438 move.w #$24, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01E43C moveq #$1, d1 */
    push_long(m, r, 0x01E442u);                                        /* 0x01E43E jsr $7b0c.w */
    if (Kk_007B0C(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01EB78u; return 0; } /* 0x01E442..0x01E444 tst.w d0 ; bpl.w $1eb78 */
L_01E448:
    if (play_sound(m, r, 0xADu, 0x01E456u) < 0) return -1;             /* 0x01E448..0x01E456 jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x62u, 0x01E468u) < 0) return -1;             /* 0x01E45A..0x01E468 jsr $7c16.l, sound 0x62 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01E47C;                      /* 0x01E46C..0x01E470 tst.l $34(a2) ; bne.b $1e47c */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01E472..0x01E478 move.w #$33, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01E47C:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x01E47C..0x01E482 move.w #$3d, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01E486:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01E30C;                        /* 0x01E486..0x01E488 tst.b (a2) ; bpl.w $1e30c */
    if (play_sound(m, r, 0xAEu, 0x01E49Au) < 0) return -1;             /* 0x01E48C..0x01E49A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E4ACu) < 0) return -1;             /* 0x01E49E..0x01E4AC jsr $7c16.l, sound 0x63 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01E4C0;                      /* 0x01E4B0..0x01E4B4 tst.l $34(a2) ; bne.b $1e4c0 */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x01E4B6..0x01E4BC move.w #$34, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01E4C0:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x01E4C0..0x01E4C6 move.w #$3e, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01E4CA:
    if (play_sound(m, r, 0xACu, 0x01E4D8u) < 0) return -1;             /* 0x01E4CA..0x01E4D8 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x01E4DC..0x01E4E2 move.w #$24, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}
