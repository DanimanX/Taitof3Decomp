/* ROM 0x01BA14: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01BA14 (move 6), 0x01BA30 (move 7), 0x01BA84 (move 8). */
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

int Kk_01BA14(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01BA20u: goto L_01BA20;
    case 0x01BA30u: goto L_01BA30;
    case 0x01BA84u: goto L_01BA84;
    default: goto L_01BA14;
    }
L_01BA14:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01BA2C;                     /* 0x01BA14..0x01BA1A btst.b #$7, $0(a2) ; bne.b $1ba2c */
    push_long(m, r, 0x01BA20u);                                        /* 0x01BA1C jsr $1b962(pc) */
    if (Kk_01B962(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_01BA20:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01B8B8u; return 0; } /* 0x01BA20..0x01BA22 tst.w d0 ; bpl.w $1b8b8 */
    wr16(m, a2 + 0x58u, 0x0006u);                                      /* 0x01BA26 move.w #$6, $58(a2) */
L_01BA2C:
    r->pc = 0x0058CCu; return 0;                                       /* 0x01BA2C jmp $58cc.w */
L_01BA30:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01BD76u; return 0; }   /* 0x01BA30..0x01BA36 btst.b #$7, $0(a2) ; bne.w $1bd76 */
    push_long(m, r, 0x01BA3Eu);                                        /* 0x01BA3A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BA50;             /* 0x01BA3E..0x01BA44 btst.b #$5, $1(a2) ; beq.b $1ba50 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BA46..0x01BA4C bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BA50:
    if (play_sound(m, r, 0xABu, 0x01BA5Eu) < 0) return -1;             /* 0x01BA50..0x01BA5E jsr $7c16.l, sound 0xAB */
    push_long(m, r, 0x01BA66u);                                        /* 0x01BA62 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01BA6Au);                                        /* 0x01BA66 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x36) goto L_01BA7A;             /* 0x01BA6A..0x01BA6E cmpi.w #$36, d0 ; ble.b $1ba7a */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x01BA70..0x01BA76 move.w #$1f, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01BA7A:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01BA7A..0x01BA80 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01BA84:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01BDA8u; return 0; }   /* 0x01BA84..0x01BA8A btst.b #$7, $0(a2) ; bne.w $1bda8 */
    push_long(m, r, 0x01BA92u);                                        /* 0x01BA8E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BAA4;             /* 0x01BA92..0x01BA98 btst.b #$5, $1(a2) ; beq.b $1baa4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BA9A..0x01BAA0 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BAA4:
    push_long(m, r, 0x01BAA8u);                                        /* 0x01BAA4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x38) goto L_01BABC;              /* 0x01BAA8..0x01BAAC cmpi.w #$38, d0 ; bgt.b $1babc */
    r->d[0] = 0x1Eu;                                                   /* 0x01BAAE moveq #$1e, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01BAB0 moveq #$1, d1 */
    push_long(m, r, 0x01BAB6u);                                        /* 0x01BAB2 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01C4A0u; return 0; } /* 0x01BAB6..0x01BAB8 tst.w d0 ; bpl.w $1c4a0 */
L_01BABC:
    if (play_sound(m, r, 0xACu, 0x01BACAu) < 0) return -1;             /* 0x01BABC..0x01BACA jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x01BAD2u);                                        /* 0x01BACE jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01BAD6u);                                        /* 0x01BAD2 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x46) goto L_01BAE6;             /* 0x01BAD6..0x01BADA cmpi.w #$46, d0 ; ble.b $1bae6 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01BADC..0x01BAE2 move.w #$20, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01BAE6:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x01BAE6..0x01BAEC move.w #$16, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}
