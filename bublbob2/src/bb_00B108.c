/* ROM 0x00B108: resume point of 0x00B0F8 right after its Line-A 0xA041: drop the
 * trap's argument word and test the slot long the handler returned in D0.  A
 * negative D0 with A5+0x1FC set takes the 0x0014EC "clear" call, then falls into
 * the shared tail 0x00B138; a clear A5+0x1FC goes on to the {5:3} bitfield of
 * A5+0x20A instead (0x00B122, not reached by the capture).  The capture's post
 * state is taken at 0x00B11A, the call to 0x000BE4C (not translated yet). */
#include "bb_auto.h"

int Bb_00B108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x00B108 addq.l #$2,a7 */
    if ((int32_t)r->d[0] >= 0) {               /* 0x00B10A tst.l d0 ; 0x00B10C bpl.b $b138 */
        /* 0x00B138 jsr $14ec: no capture reaches this branch yet. */
        return -1;
    }
    if (rd8(m, a5 + 0x1FCu) == 0u) {           /* 0x00B10E tst.b $1fc(a5) ; 0x00B112 beq.b $b122 */
        /* 0x00B122 bfextu $20a(a5){5:3},d0 ... : no capture reaches it yet. */
        return -1;
    }
    push_long(m, r, 0x0000B11Au);              /* 0x00B114 jsr $14ec.l */
    if (Bb_0014EC(m, r) < 0)
        return -1;
    /* 0x00B11A jsr $be4c(pc): the capture's post state is taken here (0x000BE4C
     * is not translated yet). */
    r->pc = 0x0000B11Au;
    return 0;
}
