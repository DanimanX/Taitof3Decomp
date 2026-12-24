/* ROM 0x010CAE: run fighter state 0x1B (table 0x0103E2): check AI via 0x006A32, branch to 0x0103D4 or play sound 0xAF and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_010CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010CB2u);                                  /* 0x010CAE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010CB2..0x010CB8 btst.b #$5,$1(a2) ; beq.b $10cc4 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010CBA bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010CC0 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010CC4 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x010CC8 move.w #$af,d0 */
    push_long(m, r, 0x00010CD2u);                                  /* 0x010CCC jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010CD2 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x002Eu);                                  /* 0x010CD6 move.w #$2e,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x010CDC jmp $5bf0.w */
}
