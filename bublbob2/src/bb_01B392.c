/* ROM 0x01B392: enemy script-state handler, reached from the jump table at
 * 0x1B37C (inside 0x01B34E). A6 = enemy object, A0 = script pointer, D0 =
 * signed speed/parameter: stores the direction in bit 4 of +0 and |speed| in
 * +4, sets the script pointer +0x2A / the fetched script word +0x2E (halved
 * and +1 when +0x4C == 7), and recomputes the flags bit 0 (bit 25 of the
 * attribute byte) and bit 1 ((bit 0 of +3) ^ (bit 4 of +0)) of +0. Ends by
 * restoring the A0/A6/D0/D1 frame its caller 0x01B34E saved (mid-body entry:
 * the movem frame sits at entry SP, so SP ends 20 past it). */
#include "bb_auto.h"

int Bb_01B392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1;
    uint8_t b0 = rd8(m, a6);
    uint32_t w;

    /* 0x01B392 bclr.b #$4,(a6) */
    b0 = (uint8_t)(b0 & ~0x10u);
    wr8(m, a6, b0);
    /* 0x01B396 tst.w d0 ; 0x01B398 bpl.b */
    w = d0 & 0xFFFFu;
    if (w & 0x8000u) {
        /* 0x01B39A neg.w d0 */
        w = (0u - w) & 0xFFFFu;
        d0 = (d0 & 0xFFFF0000u) | w;
        /* 0x01B39C bset.b #$4,(a6) */
        b0 = (uint8_t)(b0 | 0x10u);
        wr8(m, a6, b0);
    }
    /* 0x01B3A0 bfclr d0{17:1}: clears bit 14 (offset 17 counts from the MSB) */
    d0 &= ~0x4000u;
    /* 0x01B3A4 sne.b d1 (BFCLR leaves Z set, so d1 = 0) */
    d1 = 0;
    b0 &= 0xFFu;
    /* 0x01B3A6 bfins d1,(a6){7:1}: bit 0 of +0 */
    b0 = (uint8_t)((b0 & ~0x01u) | (d1 & 0x01u));
    wr8(m, a6, b0);
    /* 0x01B3AA move.w d0,$4(a6) */
    wr16(m, a6 + 4, d0 & 0xFFFFu);
    /* 0x01B3AE move.w (a0)+,d0 */
    w = rd16(m, a0);
    a0 += 2;
    d0 = (d0 & 0xFFFF0000u) | w;
    /* 0x01B3B0 cmpi.w #$7,$4c(a6) ; 0x01B3B6 bne.b */
    if (rd16(m, a6 + 0x4C) == 7) {
        /* 0x01B3B8 lsr.w #$1,d0 ; 0x01B3BA addi.w #$1,d0 */
        w = ((w >> 1) + 1u) & 0xFFFFu;
        d0 = (d0 & 0xFFFF0000u) | w;
    }
    /* 0x01B3BE move.w d0,$2e(a6) */
    wr16(m, a6 + 0x2E, d0 & 0xFFFFu);
    /* 0x01B3C2 move.l a0,$2a(a6) */
    wr32(m, a6 + 0x2A, a0);
    /* 0x01B3C6 btst.b #$0,$3(a6) ; 0x01B3CC sne.b d0 */
    d0 = (rd8(m, a6 + 3) & 0x01u) ? 0xFFu : 0x00u;
    /* 0x01B3CE btst.b #$4,(a6) ; 0x01B3D2 sne.b d1 */
    d1 = (rd8(m, a6) & 0x10u) ? 0xFFu : 0x00u;
    /* 0x01B3D4 eor.b d1,d0 */
    d0 = (d0 ^ d1) & 0xFFu;
    /* 0x01B3D6 bfins d0,(a6){6:1}: bit 1 of +0 */
    b0 = rd8(m, a6);
    b0 = (uint8_t)((b0 & ~0x02u) | ((d0 & 0x01u) << 1));
    wr8(m, a6, b0);
    /* 0x01B3DA movem.l (a7)+,d0-d1/a0/a6 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4);
    r->a[0] = rd32(m, sp + 8);
    r->a[6] = rd32(m, sp + 12);
    r->a[7] = sp + 0x10u;
    /* 0x01B3DE rts */
    r->a[7] += 4u;
    return 0;
}
