/* ROM 0x143E3C: the byte stream a call at 0x143E3C executes. 0x143E3C is
 * the immediate word of `move.w #$20,-(a7)` at 0x143E3A, i.e. +0x1C into the
 * stage-5 banner routine 0x143E20, so this is NOT a real entry point: the
 * game never calls it and decoding there desynchronises from the real code.
 * The capture this file is verified against is a synthetic injection
 * (elvactr/work/recipes/143E3C.env), and the translation follows that
 * stream instruction for instruction:
 *
 *   143E3C  0020 3f3c   ori.b  #$3c,-(a0)          ; A0-1 |= 0x3C
 *   143E40  0040 3f3c   ori.w  #$3f3c,d0           ; D0.w |= 0x3F3C
 *   143E44  00a0 2f3c0014 ori.l #$2f3c0014,-(a0)   ; A0-4 |= 0x2F3C0014
 *   143E4A  3f74 4eb9 0012 move.w (d8,A4,D4.l*8),$12(a7)
 *                          ; brief ext $4EB9: D4, .l, SCALE 8 (capstone omits
 *                            it), disp8 = -$47 -> word [A4+D4*8-$47] stored
 *                            at SP+$12
 *   143E50  c348         exg.l  a1,a0
 *   143E52  4fef0012     lea.l  $12(a7),a7          ; pops the 18 bytes the
 *                          real 0x143E20 pushed before 0x143E3C
 *   143E56..143E76       push 1,0,0,0,$20,$60,$a0, long $143F7E
 *   143E78  4eb90012c348 jsr    $12c348             ; "CRIMSON LINE" caption
 *   143E7E  4fef0012     lea.l  $12(a7),a7
 *   143E82  4e75         rts                         ; capture stops here
 *
 * The capture is an ABORT capture (F3_EXIT=143E82, F3_INJECT_ABORT=1), so its
 * post state is taken at PC=143E82 just BEFORE the rts runs: SP is left at
 * entry SP+0x12, not entry SP+4.  This translation therefore ends at that
 * point and does not execute the rts. */
#include "ea_auto.h"

int Ea_143E3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t w;

    /* 0x143E3C ori.b #$3c,-(a0) */
    a0 -= 1u;
    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x3Cu));

    /* 0x143E40 ori.w #$3f3c,d0 : low word only */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (((r->d[0] & 0xFFFFu) | 0x3F3Cu) & 0xFFFFu);

    /* 0x143E44 ori.l #$2f3c0014,-(a0) */
    a0 -= 4u;
    wr32(m, a0, rd32(m, a0) | 0x2F3C0014u);

    /* 0x143E4A move.w -$47(a4,d4.l*8),$12(a7) : the brief extension word
     * $4EB9 selects D4 as a .l index with scale 8, so the address is
     * A4 + D4*8 - 0x47 (32-bit wrap). */
    w = rd16(m, r->a[4] + (r->d[4] << 3) - 0x47u);
    wr16(m, r->a[7] + 0x12u, w);

    /* 0x143E50 exg.l a1,a0 */
    r->a[0] = r->a[1];
    r->a[1] = a0;

    /* 0x143E52 lea.l $12(a7),a7 */
    r->a[7] += 0x12u;

    /* 0x143E56..0x143E76: push the "CRIMSON LINE" caption arguments */
    push_word(m, r, 0x0001u);                      /* 0x143E56 move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x143E5A */
    push_word(m, r, 0x0000u);                      /* 0x143E5E */
    push_word(m, r, 0x0000u);                      /* 0x143E62 */
    push_word(m, r, 0x0020u);                      /* 0x143E66 */
    push_word(m, r, 0x0060u);                      /* 0x143E6A */
    push_word(m, r, 0x00A0u);                      /* 0x143E6E */
    push_long(m, r, 0x00143F7Eu);                  /* 0x143E72 move.l #$143f7e,-(a7) */

    /* 0x143E78 jsr $12c348 */
    push_long(m, r, 0x143E7Eu);
    if (Ea_12C348(m, r) != 0) return -1;

    /* 0x143E7E lea.l $12(a7),a7 */
    r->a[7] += 0x12u;

    /* 0x143E82 rts : the capture's post state is taken here, before the pop. */
    return 0;
}
