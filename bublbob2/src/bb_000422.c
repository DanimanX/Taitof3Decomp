/* ROM 0x000422: clear the "attract done" byte A5-0x7E62, then create a task
 * (entry 0x000754) through Line-A 0xA011 with the two word arguments 1, 1.
 * The capture's post state is taken at the $A011 (0x000434); the ROM then
 * drops the 8 argument bytes and continues at 0x00044E (the yield loop of
 * 0x000444). */
#include "bb_auto.h"

int Bb_000422(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x7E62u, 0u);             /* 0x000422 clr.b -$7e62(a5) */
    push_word(m, r, 1u);                       /* 0x000426 move.w #$1,-(a7) */
    push_word(m, r, 1u);                       /* 0x00042A move.w #$1,-(a7) */
    push_long(m, r, 0x00000754u);              /* 0x00042E pea.l $754.l */
    /* 0x000434 dc.w $a011 -> 0x0E9812: task create; the capture's post state
     * is taken here. */
    return 0;
}
