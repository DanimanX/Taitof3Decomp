/* ROM 0x01B1C0: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01B1C0 (move 2E), 0x01B1CC (move 2F), 0x01B1D8 (move 30), 0x01B1E4 (move 31), 0x01B1F0 (move 32). */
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

int Kk_01B1C0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01B1CCu: goto L_01B1CC;
    case 0x01B1D8u: goto L_01B1D8;
    case 0x01B1E4u: goto L_01B1E4;
    case 0x01B1F0u: goto L_01B1F0;
    case 0x01B286u: goto L_01B286;
    default: goto L_01B1C0;
    }
L_01B1C0:
    wr16(m, a2 + 0x5Au, 0x004Du);                                      /* 0x01B1C0 move.w #$4d, $5a(a2) */
    r->d[7] = set_word(r->d[7], 0x002Eu);                              /* 0x01B1C6..0x01B1CA move.w #$2e, d7 ; bra.b $1b1fa */
    goto L_01B1FA;
L_01B1CC:
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x01B1CC move.w #$4e, $5a(a2) */
    r->d[7] = set_word(r->d[7], 0x0029u);                              /* 0x01B1D2..0x01B1D6 move.w #$29, d7 ; bra.b $1b1fa */
    goto L_01B1FA;
L_01B1D8:
    wr16(m, a2 + 0x5Au, 0x004Fu);                                      /* 0x01B1D8 move.w #$4f, $5a(a2) */
    r->d[7] = set_word(r->d[7], 0x0024u);                              /* 0x01B1DE..0x01B1E2 move.w #$24, d7 ; bra.b $1b1fa */
    goto L_01B1FA;
L_01B1E4:
    wr16(m, a2 + 0x5Au, 0x0050u);                                      /* 0x01B1E4 move.w #$50, $5a(a2) */
    r->d[7] = set_word(r->d[7], 0x0045u);                              /* 0x01B1EA..0x01B1EE move.w #$45, d7 ; bra.b $1b1fa */
    goto L_01B1FA;
L_01B1F0:
    wr16(m, a2 + 0x5Au, 0x0051u);                                      /* 0x01B1F0 move.w #$51, $5a(a2) */
    r->d[7] = set_word(r->d[7], 0x0042u);                              /* 0x01B1F6 move.w #$42, d7 */
L_01B1FA:
    push_long(m, r, 0x01B1FEu);                                        /* 0x01B1FA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01B202u);                                        /* 0x01B1FE jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01B202 bclr.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01B208 bclr.b #$3, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01B20E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01B212 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01B216 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01B21A clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B21E clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01B222 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01B226 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01B22C clr.w $54(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01B230 move.w #$5, $5c(a2) */
    wr16(m, a2 + 0x6Au, 0x00A2u);                                      /* 0x01B236 move.w #$a2, $6a(a2) */
L_01B23C:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01B288;                      /* 0x01B23C..0x01B240 tst.w $5e(a2) ; bne.b $1b288 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01B264;                  /* 0x01B242..0x01B246 tst.b $6(a4) ; beq.b $1b264 */
    if ((rd8(m, a2 + 0x03u) & 0x08u) != 0u) goto L_01B26A;             /* 0x01B248..0x01B24E btst.b #$3, $3(a2) ; bne.b $1b26a */
    if (play_sound(m, r, 0xA0u, 0x01B25Eu) < 0) return -1;             /* 0x01B250..0x01B25E jsr $7c16.l, sound 0xA0 */
    goto L_01B26A;                                                     /* 0x01B262 bra.b $1b26a */
L_01B264:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01B264 bclr.b #$3, $3(a2) */
L_01B26A:
    if ((uint16_t)r->d[7] != rd16(m, a2 + 0x62u)) goto L_01B282;       /* 0x01B26A..0x01B26E cmp.w $62(a2), d7 ; bne.b $1b282 */
    if (play_sound(m, r, 0x9Eu, 0x01B27Eu) < 0) return -1;             /* 0x01B270..0x01B27E jsr $7c16.l, sound 0x9E */
L_01B282:
    push_long(m, r, 0x01B286u);                                        /* 0x01B282 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B286:
    goto L_01B23C;                                                     /* 0x01B286 bra.b $1b23c */
L_01B288:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01B288 clr.w $5e(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01B28C..0x01B290 clr.w $5c(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
}
