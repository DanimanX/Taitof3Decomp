/* ROM 0x015732: check AI via 0x006A32, branch to 0x0153A4 if bit 5 of A2+1 is set, else play sound 0xAB via 0x007C16, set animation index 0x29 on fighter A2, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_015732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00015736u);                                  /* 0x015732 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x015736..0x01573C btst.b #$5,$1(a2) ; beq.b $15748 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x01573E bclr.b #$5,$1(a2) */
        { r->pc = 0x0153A4u; return 0; }                                                  /* 0x015744 bra.w $153a4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x015748 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x01574C move.w #$ab,d0 */
    push_long(m, r, 0x00015756u);                                  /* 0x015750 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015756 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x0029u);                                  /* 0x01575A move.w #$29,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x015760 jmp $5bf0.w */
}
