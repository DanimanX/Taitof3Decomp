/* ROM 0x0E9A18: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0E9A18: VBlank-side handshake task. When the "loaded" byte
 * A5-0x7ECA is already set it only re-enables the interrupt mask
 * (andi.w #$F0FF,sr) and returns; otherwise it runs the input/scroll loader
 * 0x0ED740, bumps A5-0x7EDA, sets A5-0x7ECA/A5-0x7EC9, clears A5-0x7ECB and
 * then spins on A5-0x7EC9 until the VBlank consumer 0x0E9A48 clears it.
 *
 *   0E9A18 4A2D 8136   tst.b  -$7eca(a5)      (A5-0x7ECA = 0x400136)
 *   0E9A1C 6622        bne.b  $e9a40          -> re-enable mask, rts
 *   0E9A1E 4EB9 000ED740 jsr $ed740.l         (loader; not a functions.tsv entry)
 *   0E9A24 526D 8126   addq.w #$1,-$7eda(a5)
 *   0E9A28 50ED 8136   st.b   -$7eca(a5)
 *   0E9A2C 422D 8135   clr.b  -$7ecb(a5)
 *   0E9A30 50ED 8137   st.b   -$7ec9(a5)
 *   0E9A34 027C F0FF   andi.w #$f0ff,sr
 *   0E9A38 4E71        nop
 *   0E9A3A 4A2D 8137   tst.b  -$7ec9(a5)      (spin until VBlank clears it)
 *   0E9A3E 66FA        bne.b  $e9a3a
 *   0E9A40 027C F0FF   andi.w #$f0ff,sr
 *   0E9A44 4E71        nop
 *   0E9A46 4E75        rts
 *
 * Only the A5-0x7ECA != 0 path can be captured inside one frame (F3_POKE8=
 * 400136=01: 4/4 pairs, every pair same-frame): it changes nothing but SR, so
 * a do-nothing stub passes it too - the capture is WEAK by construction. The
 * load path is a cross-frame handshake: with A5-0x7ECA = 0 an explicit exit at
 * the spin (F3_EXIT=0E9A3A F3_EXITPC=1 F3_INJECT_ABORT=1) yields a single pair
 * (frame 09B2, post D0 = 0x0000FF80), and the routine never reaches its rts
 * inside one frame because 0x0ED740 -> 0x0ED9BA/0x0EDC4A queue work that the
 * VBlank handler finishes. The loader 0x0ED740 has no functions.tsv entry and
 * no translation, so the load path returns -1 here.
 *
 * 0x0E9A18 is also the callback installed at A5-0x7FF0 by 0x0E955C through
 * Line-A $A019, i.e. interrupt context (bb_0E99E8.c dispatches it). */
#include "bb_auto.h"

int Bb_0E9A18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7ECAu) != 0u)            /* 0x0E9A18 tst.b ; 0x0E9A1C bne */
        goto mask_off;                         /* 0x0E9A40 */
    return -1;                                 /* 0x0E9A1E..0x0E9A3E: loader +
                                                * cross-frame spin, untranslated */

mask_off:
    r->sr &= 0xF0FFu;                          /* 0x0E9A40 andi.w #$f0ff,sr */
                                               /* 0x0E9A44 nop */
    r->a[7] += 4u;                             /* 0x0E9A46 rts */
    return 0;
}
