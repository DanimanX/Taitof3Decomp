/* ROM 0x01C17E, 0x01C1B0: moves 32, 33 of the fighter move table 0x01B8C6. */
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

int Kk_01C17E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C1B0u: goto L_01C1B0;
    default: goto L_01C17E;
    }
L_01C17E:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BEA6u; return 0; }      /* 0x01C17E..0x01C180 tst.b (a2) ; bpl.w $1bea6 */
    if (play_sound(m, r, 0xABu, 0x01C192u) < 0) return -1;             /* 0x01C184..0x01C192 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01C1A6;                      /* 0x01C196..0x01C19A tst.l $34(a2) ; bne.b $1c1a6 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x01C19C..0x01C1A2 move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01C1A6:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x01C1A6..0x01C1AC move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01C1B0:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BEF0u; return 0; }      /* 0x01C1B0..0x01C1B2 tst.b (a2) ; bpl.w $1bef0 */
    if (play_sound(m, r, 0xACu, 0x01C1C4u) < 0) return -1;             /* 0x01C1B6..0x01C1C4 jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01C1D8;                      /* 0x01C1C8..0x01C1CC tst.l $34(a2) ; bne.b $1c1d8 */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x01C1CE..0x01C1D4 move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01C1D8:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x01C1D8..0x01C1DE move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}
