/* ROM 0x00F1B2: run fighter state 0x0C (table 0x00EE64): check AI via 0x006A32, branch to 0x00EE56 or play sound 0xAB and tail-jump to 0x005BF0.
 * ROM 0x00F1D4: Ghidra's separate entry for the low address word of the jsr $7c16.l at 0x00F1D0 (sound 0xAB) inside this routine (covered by this translation). */
#include "kk_auto.h"

int Kk_00F1B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x0000F1B6u);                                  /* 0x00F1B2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00F1B6..0x00F1BC btst.b #$5,$1(a2) ; beq.b $f1c8 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00F1BE bclr.b #$5,$1(a2) */
        { r->pc = 0x00EE56u; return 0; }                                                  /* 0x00F1C4 bra.w $ee56 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F1C8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x00F1CC move.w #$ab,d0 */
    push_long(m, r, 0x0000F1D6u);                                  /* 0x00F1D0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F1D6 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x0029u);                                  /* 0x00F1DA move.w #$29,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x00F1E0 jmp $5bf0.w */
}
