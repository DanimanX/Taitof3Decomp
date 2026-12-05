/* ROM 0x0F4A16: resume point after the $A010 frame yield at 0x0F4A14: drop the
 * word argument that the caller pushed, set the sound mode byte A5-0x7343 to 1
 * ("play"), and, unless sound is disabled (A5-0x7E62 != 0), the game is not in
 * play (A5+0x21C == 0) or the mode byte A5-0x326B is 2, play sound 0xB0 (ram
 * byte A5-0x32B4 = 0xB0, then 0x0F42E6). The `cmpi.w #$8b,(a7)` right after the
 * push of 0xB0 can never be equal, so the bra to 0x0F4A50 is always skipped.
 * It ends by setting sound mode 2 and pushing 0xF0 for the next $A010 yield
 * (0x0F4A5A), which is the captured exit; 0x0F4A5C is the resume point one
 * frame later. PREFIX ONLY: nothing past the yield runs inside this call. */
#include "bb_auto.h"

int Bb_0F4A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                                    /* 0x0F4A16 addq.l #$2,a7 */
    wr8(m, a5 - 0x7343u, 1u);                         /* 0x0F4A18 move.b #$1,-$7343(a5) */
    if (rd8(m, a5 - 0x7E62u) == 0u &&                /* 0x0F4A1E tst.b ; bne */
        rd8(m, a5 + 0x21Cu) != 0u &&                 /* 0x0F4A24 tst.b ; beq */
        rd8(m, a5 - 0x326Bu) != 2u) {                /* 0x0F4A2A cmpi.b #$2 ; beq */
        push_word(m, r, 0x00B0u);                     /* 0x0F4A32 move.w #$b0,-(a7) */
        r->a[7] += 2u;                                /* 0x0F4A36 cmpi.w #$8b,(a7) ; 0x0F4A3A adda.w #$2,a7 */
        /* 0x0F4A3E bne 0x0F4A50: 0xB0 != 0x8B, always taken. */
    } else {
        wr16(m, a5 - 0x32B4u, 0x00B0u);               /* 0x0F4A40 move.w #$b0,-$32b4(a5) */
        push_word(m, r, 0x00B0u);                     /* 0x0F4A46 move.w #$b0,-(a7) */
        push_long(m, r, 0x000F4A4Eu);                 /* 0x0F4A4A jsr 0x0F42E6 */
        Bb_0F42E6(m, r);
        r->a[7] += 2u;                                /* 0x0F4A4E addq.l #$2,a7 */
    }
    wr8(m, a5 - 0x7343u, 2u);                         /* 0x0F4A50 move.b #$2,-$7343(a5) */
    push_word(m, r, 0x00F0u);                         /* 0x0F4A56 move.w #$f0,-(a7) */
    /* 0x0F4A5A dc.w $a010 -> 0x0E9716: frame yield; the captured post state is
     * taken at this instruction (0x0F4A5C resumes one frame later). */
    return 0;
}
