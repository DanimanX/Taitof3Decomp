/* ROM 0x01085A: check fighter state/AI, play sound 0xB2 via 0x007C16, set anim 0x2D, and tail-jump to 0x005B7A. */
#include "kk_auto.h"

int Kk_01085A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x01085A..0x010860 btst.b #$7,$0(a2) ; bne.w $10a88 */
        /* 0x010A88 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x00010868u);                                  /* 0x010864 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010868..0x01086E btst.b #$5,$1(a2) ; beq.b $1087a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010870 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010876 bra.w $103d4 (exit) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x01087A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x01087E move.w #$b2,d0 */
    push_long(m, r, 0x00010888u);                                  /* 0x010882 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010888 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    /* DATA 0x010896-0x0108A1: two unused command strings 0A 02 06 04 08 FF / 06 02 0A 08 04 FF: same format as
     * 0x010B10 (read by 0x0077E4), after a jmp, nothing points to them, and 08FF is not a valid opcode */
    wr16(m, a2 + 0x5Au, 0x002Du);                                  /* 0x01088C move.w #$2d,$5a(a2) */
    return Kk_005B7A(m, r);                                        /* 0x010892 jmp $5b7a.w */
}
