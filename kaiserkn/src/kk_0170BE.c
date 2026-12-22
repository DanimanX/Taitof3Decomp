/* ROM 0x0170BE: aerial attack 0x34/0x3E */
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

int Kk_0170BE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x016DB8u; return 0; }      /* 0x0170BE..0x0170C0 tst.b (a2) ; bpl.w $16db8 */
    if (play_sound(m, r, 0xACu, 0x0170D2u) < 0) return -1;             /* 0x0170C4..0x0170D2 jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0170E6;                      /* 0x0170D6..0x0170DA tst.l $34(a2) ; bne.b $170e6 */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x0170DC..0x0170E2 move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_0170E6:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x0170E6..0x0170EC move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}
