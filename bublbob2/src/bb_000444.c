/* ROM 0x000444: per-frame tick of the "attract" task (resumed after the
 * Line-A 0xA010 yield at 0x000440): frame counter A5-0x7FFE (word) and
 * A5-0x7FFA (long) advance, and while bit 1 of A5-0x78CC is set the task just
 * yields again (0x00043C: push 1, $A010). Once that bit is clear it raises
 * A5-0x7E62, runs the 0x0004BA init chain and jumps to 0x00EA5A4 through
 * `jmp $ea5a4.l`. Only the yield path is captured (the 0x0004BA chain is a
 * run of Line-A services, not translated); the draft stops at the $A010 like
 * the capture does. */
#include "bb_auto.h"

int Bb_000444(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x000444 addq.l #$2,a7 */
    wr16(m, a5 - 0x7FFEu, (uint16_t)(rd16(m, a5 - 0x7FFEu) + 1u)); /* 0x000446 addq.w #1 */
    wr32(m, a5 - 0x7FFAu, rd32(m, a5 - 0x7FFAu) + 1u); /* 0x00044A addq.l #1 */
    if (rd8(m, a5 - 0x78CCu) & 0x02u) {        /* 0x00044E btst #1 ; 0x000454 bne */
        push_word(m, r, 1u);                   /* 0x00043C move.w #$1,-(a7) */
        /* 0x000440 dc.w $a010 -> 0x0E9716: task yield; the capture's post
         * state is taken here (0x000444 resumes on a later frame). */
        return 0;
    }
    wr8(m, a5 - 0x7E62u, 0xFFu);               /* 0x000456 st.b -0x7e62(a5) */
    /* 0x00045A bsr 0x0004BA + 0x00045E jmp $ea5a4.l: no capture reaches this
     * path (0x0004BA is a chain of Line-A services, not translated). */
    return -1;
}
