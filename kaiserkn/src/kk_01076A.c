/* ROM 0x01076A: run fighter state 0x0C (table 0x0103E2): check AI via 0x006A32, branch to 0x0103D4 or play sound 0xAF and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_01076A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x01076A..0x010770 btst.b #$7,$0(a2) ; bne.w $108a2 */
        r->pc = 0x000108A2u;
        return Kk_0108A2(m, r);
    }

    push_long(m, r, 0x00010778u);                                  /* 0x010774 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010778..0x01077E btst.b #$5,$1(a2) ; beq.b $1078a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010780 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010786 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x01078A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x01078E move.w #$af,d0 */
    push_long(m, r, 0x00010798u);                                  /* 0x010792 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010798 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x0029u);                                  /* 0x01079C move.w #$29,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x0107A2 jmp $5bf0.w */
}
