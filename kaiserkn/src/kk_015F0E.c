/* ROM 0x015F0E: branch to 0x0159F2 if A2 bit 7 is clear (grounded), else play sound 0xAB via 0x007C16, set anim 0x38 or 0x42 from A2+0x34, and tail-jump to 0x005C9A. */
#include "kk_auto.h"

int Kk_015F0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x015F0E..0x015F10 tst.b (a2) ; bpl.w $159f2 */
        { r->pc = 0x0159F2u; return 0; }                                                  /* 0x015F10 -> 0x0159F2 (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x015F14 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x015F18 move.w #$ab,d0 */
    push_long(m, r, 0x00015F22u);                                  /* 0x015F1C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015F22 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x015F26..0x015F2A tst.l $34(a2) ; bne.b $15f36 */
        wr16(m, a2 + 0x5Au, 0x0038u);                              /* 0x015F2C move.w #$38,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0042u);                              /* 0x015F36 move.w #$42,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x015F32/0x015F3C jmp $5c9a.w -> 0x005C9A btst.b #$7,$0(a2) */
        /* 0x005CA0 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CA4 bra.w $5cd6 */
}
