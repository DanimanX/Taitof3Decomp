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
    uint32_t fighter = r->a[2];
    uint32_t target = rd32(m, fighter + 0x6Cu);                /* 0x007A58 */
    uint8_t flags = rd8(m, target);
    r->a[3] = target;
    if ((flags & 0x80u) ||                                    /* 0x007A5C..0x007A62 */
        ((flags & 0x10u) && rd16(m, target + 0x1Au)) ||      /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, target + 1u) & 4u)) || /* 0x007A72..0x007A7E */
        (flags & 4u) || rd16(m, target + 0xA6u))             /* 0x007A80..0x007A8C */
        goto reject;

    uint16_t mode = (uint16_t)r->d[1];
    if ((int16_t)mode < 2) {                                 /* 0x007A8E..0x007A90, 0x007AC8..0x007ACC */
        uint8_t direction = (uint8_t)(~rd8(m, fighter + 0x67u) & 0xFu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | direction;       /* 0x007A92..0x007A98, 0x007ACE..0x007AD4 */
        if (direction != 4u && direction != 8u)              /* 0x007A9C..0x007AA6, 0x007AD8..0x007AE2 */
            goto reject;
    }
    uint8_t facing;
    if (mode == 0u) {
        facing = (uint8_t)r->d[1] == 8u;                     /* 0x007AA0..0x007AA6 */
    } else {
        uint16_t dx = rd16(m, fighter + 4u) - rd16(m, target + 4u);
        r->d[2] = set_word(r->d[2], dx);                     /* 0x007AE6..0x007AEA */
        facing = (int16_t)dx >= 0;                           /* 0x007AEE */
    }
    wr8(m, fighter + 0xCu, (rd8(m, fighter + 0xCu) & 0xFEu) | facing); /* 0x007AA8 / 0x007AB8 / 0x007AF0 */
    wr8(m, target + 0x84u, (rd8(m, target + 0x84u) & 0xFEu) | (facing ^ 1u)); /* 0x007AAE / 0x007ABE / 0x007AF6 */

    push_word(m, r, rd16(m, target + 0x14u));                 /* 0x007B4A */
    push_long(m, r, 0x007B52u);                              /* 0x007B4E */
    if (Kk_000B98(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B52 */
    push_word(m, r, 0x10u);                                  /* 0x007B54 */
    push_long(m, r, 0x007B5Cu);                              /* 0x007B58 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B5C */
    wr8(m, fighter + 2u, rd8(m, fighter + 2u) & 0xEFu);      /* 0x007B5E */
    wr16(m, target + 0x12u, 0x10u);                          /* 0x007B64 */
    if (rd16(m, target + 0x14u) != 6u)                       /* 0x007B6A..0x007B70 */
        wr16(m, target + 0x12u, 0x12u);                      /* 0x007B72 */
    uint32_t scripts = rd32(m, 0x08B250u + (uint32_t)((int16_t)r->d[0] * 4)); /* 0x007B76..0x007B7C */
    uint16_t character = rd16(m, target + 0x56u);             /* 0x007B80 */
    r->d[0] = set_word(r->d[0], character);
    r->a[1] = rd32(m, scripts + (uint32_t)((int16_t)character * 4)); /* 0x007B84 */
    r->a[7] += 4u;                                          /* 0x007B88 */
    return 0;

reject:
    r->d[0] = UINT32_MAX;                                   /* 0x007A54 */
    r->a[7] += 4u;                                          /* 0x007A56 */
    return 0;
}

/* ROM 0x0077F0 */
static int sKk_0077F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                    /* 0x0077F0 move.l ([$6c, a2], $4), d0 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, a2 + 0x04u)) goto L_00780C; /* 0x0077F8..0x0077FC cmp.l $4(a2), d0 ; bgt.b $780c */
    r->a[1] = r->a[0];                                                 /* 0x0077FE..0x007800 movea.l a0, a1 ; bra.b $780c */
    goto L_00780C;
L_00780C:
    r->d[0] = 0x7u;                                                    /* 0x00780C moveq #$7, d0 */
    r->a[0] = rd32(m, a2 + 0x70u);                                     /* 0x00780E movea.l $70(a2), a0 */
    if ((rd8(m, a2) & 0x80u) == 0u) goto L_00781E;                     /* 0x007812..0x007818 btst.b #$7, $0(a2) ; beq.b $781e */
    r->d[0] = set_word(r->d[0], 0x000Bu);                              /* 0x00781A move.w #$b, d0 */
L_00781E:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x00781E move.b (a0), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[1];    /* 0x007820 not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x0Fu); /* 0x007822 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_007834;            /* 0x007826..0x007828 cmp.b (a1), d1 ; beq.b $7834 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x00782A adda.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x00782E dbra d0, $781e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00781E;
    r->pc = rd32(m, r->a[7]);                                          /* 0x007832 rts */
    r->a[7] += 4u;
    return 0;
L_007834:
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007834 adda.w #$1, a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007838 adda.w #$1, a1 */
    r->d[0] = 0x9u;                                                    /* 0x00783C moveq #$9, d0 */
L_00783E:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x00783E move.b (a0), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[1];    /* 0x007840 not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x0Fu); /* 0x007842 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_007854;            /* 0x007846..0x007848 cmp.b (a1), d1 ; beq.b $7854 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x00784A adda.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x00784E dbra d0, $783e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00783E;
    r->pc = rd32(m, r->a[7]);                                          /* 0x007852 rts */
    r->a[7] += 4u;
    return 0;
L_007854:
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007854 adda.w #$1, a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007858 adda.w #$1, a1 */
    r->d[0] = 0x9u;                                                    /* 0x00785C moveq #$9, d0 */
    if ((int8_t)rd8(m, r->a[1]) >= 0) goto L_00783E;                   /* 0x00785E..0x007860 tst.b (a1) ; bpl.b $783e */
    r->pc = rd32(m, r->a[7]);                                          /* 0x007862 rts */
    r->a[7] += 4u;
    return 0;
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
    if (sKk_0077F0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_01E23E;                 /* 0x01E232..0x01E234 tst.w d0 ; bmi.b $1e23e */
    r->a[7] += 0x4u;                                                   /* 0x01E236 addq.l #$4, a7 */
    r->pc = rd32(m, 0x01E1E8u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01E238 jmp ([$2e1e8, pc, d7.w * 4]) */
    return 0;
L_01E23E:
    r->a[0] = 0x01E21Cu;                                               /* 0x01E23E lea.l $1e21c(pc), a0 */
    r->a[1] = 0x01E221u;                                               /* 0x01E242 lea.l $1e221(pc), a1 */
    push_long(m, r, 0x01E24Au);                                        /* 0x01E246 jsr $77f0.w */
    if (sKk_0077F0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_01E256;                 /* 0x01E24A..0x01E24C tst.w d0 ; bmi.b $1e256 */
    r->a[7] += 0x4u;                                                   /* 0x01E24E addq.l #$4, a7 */
    r->pc = rd32(m, 0x01E208u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01E250 jmp ([$2e208, pc, d7.w * 4]) */
    return 0;
L_01E256:
    r->a[0] = 0x01E1E0u;                                               /* 0x01E256 lea.l $1e1e0(pc), a0 */
    r->a[1] = 0x01E1E4u;                                               /* 0x01E25A lea.l $1e1e4(pc), a1 */
    push_long(m, r, 0x01E262u);                                        /* 0x01E25E jsr $77f0.w */
    if (sKk_0077F0(m, r) < 0) return -1;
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
