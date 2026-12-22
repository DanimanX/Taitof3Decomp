/* ROM 0x01A64E: attack in the air (animation 0x37 straight, 0x41 diagonal jump); on the ground it goes to 0x01A3DA. */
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

int Kk_01A64E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A3DAu; return 0; }      /* 0x01A64E..0x01A650 tst.b (a2) ; bpl.w $1a3da */
    if (play_sound(m, r, 0xB2u, 0x01A662u) < 0) return -1;             /* 0x01A654..0x01A662 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x41u, 0x01A674u) < 0) return -1;             /* 0x01A666..0x01A674 jsr $7c16.l, sound 0x41 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A68E;                      /* 0x01A678..0x01A67C tst.l $34(a2) ; bne.b $1a68e */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x01A67E move.w #$37, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Bu);                                      /* 0x01A684..0x01A68A move.w #$b, $5c(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01A68E:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x01A68E move.w #$41, $5a(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Bu);                                      /* 0x01A694..0x01A69A move.w #$b, $5c(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
