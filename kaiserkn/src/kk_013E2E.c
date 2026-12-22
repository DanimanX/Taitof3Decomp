/* ROM 0x013E2E: grounded attack 0x2A */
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

int Kk_013E2E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x013E32u);                                        /* 0x013E2E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013E44;             /* 0x013E32..0x013E38 btst.b #$5, $1(a2) ; beq.b $13e44 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013E3A..0x013E40 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013E44:
    if (play_sound(m, r, 0xACu, 0x013E52u) < 0) return -1;             /* 0x013E44..0x013E52 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x013E56..0x013E5C move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}
