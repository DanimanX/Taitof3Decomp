/* ROM 0x0F4A5E: resume point after the $A010 frame yield at 0x0F4A5A: drop the
 * word argument the caller pushed, set the sound mode byte A5-0x7343 to 1
 * ("play"), and, unless sound is disabled (A5-0x7E62 != 0), the game is not in
 * play (A5+0x21C == 0) or the mode byte A5-0x326B is 2, play sound 0xB1 (word
 * A5-0x32B4 = 0xB1, then 0x0F42E6). The `cmpi.w #$8b,(a7)` right after the push
 * of 0xB1 can never be equal, so the branch to 0x0F4A98 is always taken.
 * It ends by setting sound mode 2 and pushing 1 for the next $A010 yield
 * (0x0F4AA2), which is the captured exit; 0x0F4AA4 is the resume point one
 * frame later. PREFIX ONLY: nothing past the yield runs inside this call. */
#include "bb_auto.h"

int Bb_0F4A5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                                    /* 0x0F4A5E addq.l #$2,a7 */
    wr8(m, a5 - 0x7343u, 1u);                         /* 0x0F4A60 move.b #$1,-$7343(a5) */
    if (rd8(m, a5 - 0x7E62u) == 0u &&                /* 0x0F4A66 tst.b ; bne */
        rd8(m, a5 + 0x21Cu) != 0u &&                 /* 0x0F4A6C tst.b ; beq */
        rd8(m, a5 - 0x326Bu) != 2u) {                /* 0x0F4A72 cmpi.b #$2 ; beq */
        push_word(m, r, 0x00B1u);                     /* 0x0F4A7A move.w #$b1,-(a7) */
        r->a[7] += 2u;                                /* 0x0F4A7E cmpi.w #$8b,(a7) ; 0x0F4A82 adda.w #$2,a7 */
        /* 0x0F4A86 bne 0x0F4A98: 0xB1 != 0x8B, always taken. */
    } else {
        wr16(m, a5 - 0x32B4u, 0x00B1u);               /* 0x0F4A88 move.w #$b1,-$32b4(a5) */
        push_word(m, r, 0x00B1u);                     /* 0x0F4A8E move.w #$b1,-(a7) */
        push_long(m, r, 0x000F4A96u);                 /* 0x0F4A92 jsr 0x0F42E6 */
        Bb_0F42E6(m, r);
        r->a[7] += 2u;                                /* 0x0F4A96 addq.l #$2,a7 */
    }
    wr8(m, a5 - 0x7343u, 2u);                         /* 0x0F4A98 move.b #$2,-$7343(a5) */
    push_word(m, r, 1u);                              /* 0x0F4A9E move.w #$1,-(a7) */
    /* 0x0F4AA2 dc.w $a010 -> 0x0E9716: frame yield; the captured post state is
     * taken at this instruction (0x0F4AA4 resumes one frame later). */
    return 0;
}
