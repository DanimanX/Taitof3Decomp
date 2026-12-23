/* ROM 0x0107A6: check fighter state/AI, play sound 0xB0 via 0x007C16, set anim 0x2A, and tail-jump to 0x005B6E. */
#include "kk_auto.h"

int Kk_0107A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x0107A6..0x0107AC btst.b #$7,$0(a2) ; bne.w $108ea */
        /* 0x0108EA (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x000107B4u);                                  /* 0x0107B0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x0107B4..0x0107BA btst.b #$5,$1(a2) ; beq.b $107c6 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x0107BC bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x0107C2 bra.w $103d4 (exit) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x0107C6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B0u);                          /* 0x0107CA move.w #$b0,d0 */
    push_long(m, r, 0x000107D4u);                                  /* 0x0107CE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0107D4 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x002Au);                                  /* 0x0107D8 move.w #$2a,$5a(a2) */
    return Kk_005B7A(m, r);                                        /* 0x0107DE jmp $5b6e.w -> 0x005B6E moveq #$4,d7 ; bra $5b7c */
}
