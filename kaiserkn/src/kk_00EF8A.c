/* ROM 0x00EF8A: check AI/input cancel via 0x006A32, else play sound 0xAB, set anim 0x15 on fighter A2, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_00EF8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x00EF8A..0x00EF90 btst.b #$7,$0(a2) ; bne.w $f300 */
        r->pc = 0x0000F300u;
        return Kk_00F300(m, r);
    }

    push_long(m, r, 0x0000EF98u);                                  /* 0x00EF94 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00EF98..0x00EF9E btst.b #$5,$1(a2) ; beq.b $efaa */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00EFA0 bclr.b #$5,$1(a2) */
        { r->pc = 0x00EE56u; return 0; }                                                  /* 0x00EFA6 bra.w $ee56 */
    }

    push_long(m, r, r->d[0]);                                      /* 0x00EFAA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x00EFAE move.w #$ab,d0 */
    push_long(m, r, 0x0000EFB8u);                                  /* 0x00EFB2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00EFB8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x0015u);                                  /* 0x00EFBC move.w #$15,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x00EFC2 jmp $5bf0.w */
}
