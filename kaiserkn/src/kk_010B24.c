/* ROM 0x010B24: check AI via Kk_006A32, branch to 0x0103D4 if bit 5 of A2+1 is set, else play sound 0xAF via Kk_007C16, pick animation 0x24 (> 0x36) or 0x1A (<= 0x36) from X-distance via Kk_0076F0/Kk_007722, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_010B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010B28u);                                  /* 0x010B24 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010B28..0x010B2E btst.b #$5,$1(a2) ; beq.b $10b3a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010B30 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010B36 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010B3A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x010B3E move.w #$af,d0 */
    push_long(m, r, 0x00010B48u);                                  /* 0x010B42 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010B48 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00010B50u);                                  /* 0x010B4C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00010B54u);                                  /* 0x010B50 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x36) {                       /* 0x010B54..0x010B58 cmpi.w #$36,d0 ; ble.b $10b64 */
        wr16(m, a2 + 0x5Au, 0x0024u);                              /* 0x010B5A move.w #$24,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x010B64 move.w #$1a,$5a(a2) */
    }
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x010B60/0x010B6A jmp $5bf0.w */
}
