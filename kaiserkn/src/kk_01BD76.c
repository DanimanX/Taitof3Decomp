/* ROM 0x01BD76: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01BD76 (move 11), 0x01BDA8 (move 12). */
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

int Kk_01BD76(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01BDA8u: goto L_01BDA8;
    default: goto L_01BD76;
    }
L_01BD76:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BA30u; return 0; }      /* 0x01BD76..0x01BD78 tst.b (a2) ; bpl.w $1ba30 */
    if (play_sound(m, r, 0xABu, 0x01BD8Au) < 0) return -1;             /* 0x01BD7C..0x01BD8A jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01BD9E;                      /* 0x01BD8E..0x01BD92 tst.l $34(a2) ; bne.b $1bd9e */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01BD94..0x01BD9A move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01BD9E:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x01BD9E..0x01BDA4 move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01BDA8:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BA84u; return 0; }      /* 0x01BDA8..0x01BDAA tst.b (a2) ; bpl.w $1ba84 */
    if (play_sound(m, r, 0xACu, 0x01BDBCu) < 0) return -1;             /* 0x01BDAE..0x01BDBC jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01BDD0;                      /* 0x01BDC0..0x01BDC4 tst.l $34(a2) ; bne.b $1bdd0 */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x01BDC6..0x01BDCC move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01BDD0:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x01BDD0..0x01BDD6 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}
