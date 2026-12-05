/* ROM 0x003582: coin/credit gate of a task body. With no credit
 * (0x404D4A == 0) it returns at once (0x00363E rts); otherwise it copies the
 * credit byte to A5-0x3268, runs 0x003704 and yields the task with Line-A
 * 0xA010 (argument 1). The capture's post state is taken at the 0xA010. */
#include "bb_auto.h"

int Bb_003582(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x00404D4Au) == 0u) {           /* 0x003582 tst.b ; 0x003588 beq 0x00363E */
        r->a[7] += 4u;                         /* 0x00363E rts */
        return 0;
    }
    wr8(m, r->a[5] - 0x3268u, 1u);             /* 0x00358C move.b #$1,-$3268(a5) */
    push_long(m, r, 0x003596u);                /* 0x003592 bsr 0x003704 */
    Bb_003704(m, r);
    push_word(m, r, 1u);                       /* 0x003596 move.w #$1,-(a7) */
    /* 0x00359A dc.w $a010 -> task yield; the capture's post state is taken
     * here (0x00359E resumes on a later frame). */
    return 0;
}
