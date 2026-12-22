/* ROM 0x0189F4: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x0189F4 (move 15), 0x018A38 (move 16). */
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

int Kk_0189F4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x018A38u: goto L_018A38;
    default: goto L_0189F4;
    }
L_0189F4:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018702u; return 0; }      /* 0x0189F4..0x0189F6 tst.b (a2) ; bpl.w $18702 */
    if (play_sound(m, r, 0xAEu, 0x018A08u) < 0) return -1;             /* 0x0189FA..0x018A08 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x50u, 0x018A1Au) < 0) return -1;             /* 0x018A0C..0x018A1A jsr $7c16.l, sound 0x50 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018A2E;                      /* 0x018A1E..0x018A22 tst.l $34(a2) ; bne.b $18a2e */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x018A24..0x018A2A move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_018A2E:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x018A2E..0x018A34 move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_018A38:
    push_long(m, r, 0x018A3Cu);                                        /* 0x018A38 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018A4E;             /* 0x018A3C..0x018A42 btst.b #$5, $1(a2) ; beq.b $18a4e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018A44..0x018A4A bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018A4E:
    push_long(m, r, r->d[0]);                                          /* 0x018A4E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                              /* 0x018A52 move.w #$af, d0 */
    push_long(m, r, 0x018A5Cu);                                        /* 0x018A56 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->pc = 0x018A5Cu; return 0;
}
