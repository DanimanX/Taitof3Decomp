/* ROM 0x01A440: grounded attack 0x29 */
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

int Kk_01A440(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01A444u);                                        /* 0x01A440 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A456;             /* 0x01A444..0x01A44A btst.b #$5, $1(a2) ; beq.b $1a456 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A44C..0x01A452 bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A456:
    if (play_sound(m, r, 0xAFu, 0x01A464u) < 0) return -1;             /* 0x01A456..0x01A464 jsr $7c16.l, sound 0xAF */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x01A468..0x01A46E move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
