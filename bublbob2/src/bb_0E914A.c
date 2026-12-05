/* ROM 0x0E914A: last block of the boot text-RAM clear chain: drop the 16
 * bytes of the 0x0E912A descriptor at A7, then queue a copy of 0x20000
 * bytes of the ROM string 0x000E926E to 0x00630000 (0x8000 elements, word
 * mode) through Line-A 0xA01B (0x0ED962 strided copy). The capture closes at
 * the trap (0x0E9166) with the new descriptor on the stack; the rts at
 * 0x0E916C is not reached. */
#include "bb_auto.h"

int Bb_0E914A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                           /* 0x0E914A adda.w #$10,a7 */
    push_long(m, r, 0x000E926Eu);               /* 0x0E914E pea.l $e926e(pc) */
    push_long(m, r, 0x00630000u);               /* 0x0E9152 pea.l $630000.l */
    push_word(m, r, 0x8000u);                   /* 0x0E9158 move.w #$8000,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E915C move.l #$20000,-(a7) */
    push_word(m, r, 2u);                        /* 0x0E9162 move.w #$2,-(a7) */
    return 0;                                   /* 0x0E9166 dc.w $a01b: capture exit */
}
