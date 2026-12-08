/* ROM 0x03C584: init the 48-slot object table at A5+0x6220 (36-byte stride):
 * store $FFFFFFFF into the first long of every slot, then clear the status
 * byte at A5+0x621C.  D0 = $FFFFFFFF, A0 = end of the table, D7 = $0000FFFF
 * (the value the capture shows after the rts) on exit. */
#include "gl_auto.h"

int Gl_03C584(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x6220u;
    uint32_t sp = r->a[7];
    int i;

    r->d[0] = 0xFFFFFFFFu;                 /* 0x03C588 moveq #$ff,d0 (sign ext.) */

    /* 0x03C58C..0x03C592: 48 passes of stride $24 (36 bytes); the pass count
     * is kept in a local so the register file is only touched where the
     * capture shows it being touched. */
    for (i = 0; i < 48; i++) {
        wr32(m, a0, 0xFFFFFFFFu);          /* 0x03C58C move.l d0,(a0) */
        a0 += 0x24u;                       /* 0x03C58E lea.l $24(a0),a0 */
    }
    r->a[0] = a0;                          /* 0x03C58E A0 = A5+0x6220+48*$24 = 0x40E8E0 */

    /* 0x03C58A/0x03C592: D7 as the ROM leaves it after the rts. */
    r->d[7] = 0x0000FFFFu;

    /* 0x03C596 sf.b $621c(a5): the loop terminator left Z=1, so the
     * "set if false" condition is not met and the byte is cleared to $00. */
    wr8(m, a5 + 0x621Cu, 0x00u);

    r->a[7] = sp + 4u;                     /* 0x03C59A rts pops the caller's PC */
    return 0;
}
