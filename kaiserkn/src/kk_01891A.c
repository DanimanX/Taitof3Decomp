/* ROM 0x01891A: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x01891A (move 11), 0x01894C (move 12). */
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

int Kk_01891A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01894Cu: goto L_01894C;
    default: goto L_01891A;
    }
L_01891A:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x018570u; return 0; }      /* 0x01891A..0x01891C tst.b (a2) ; bpl.w $18570 */
    if (play_sound(m, r, 0xABu, 0x01892Eu) < 0) return -1;             /* 0x018920..0x01892E jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_018942;                      /* 0x018932..0x018936 tst.l $34(a2) ; bne.b $18942 */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x018938..0x01893E move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_018942:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x018942..0x018948 move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01894C:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x0185C4u; return 0; }      /* 0x01894C..0x01894E tst.b (a2) ; bpl.w $185c4 */
    push_long(m, r, r->d[0]);                                          /* 0x018952 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ACu);                              /* 0x018956 move.w #$ac, d0 */
    r->pc = 0x01895Au; return 0;
}
