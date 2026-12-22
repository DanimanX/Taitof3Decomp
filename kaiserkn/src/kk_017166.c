/* ROM 0x017166: aerial attack 0x37/0x41 */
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

int Kk_017166(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x016EF6u; return 0; }      /* 0x017166..0x017168 tst.b (a2) ; bpl.w $16ef6 */
    if (play_sound(m, r, 0xAEu, 0x01717Au) < 0) return -1;             /* 0x01716C..0x01717A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x59u, 0x01718Cu) < 0) return -1;             /* 0x01717E..0x01718C jsr $7c16.l, sound 0x59 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0171A0;                      /* 0x017190..0x017194 tst.l $34(a2) ; bne.b $171a0 */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x017196..0x01719C move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_0171A0:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x0171A0..0x0171A6 move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
