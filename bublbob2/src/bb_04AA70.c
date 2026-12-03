/* ROM 0x04AA70: state-dispatched (A5+0x1A8) palette/effect queue init via 0x045DDA. */
#include "bb_auto.h"

int Bb_04AA70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t state = rd16(m, a5 + 0x01A8u);      /* 0x04AA70 move.w $1a8(a5),d0 */

    r->d[0] = set_word(r->d[0], state);
    if (state == 0u) {                         /* 0x04AA74 jmp ([$4aa7a,pc,d0.w*4]) */
        push_long(m, r, 0x0004AA94u);          /* 0x04AA82 pea.l $4aa94(pc) */
        push_long(m, r, 0x0004AA8Cu);          /* 0x04AA86 jsr $45dda */
        if (Bb_045DDA(m, r) < 0)
            return -1;
        wr16(m, a5 + 0x01A8u, 1u);             /* 0x04AA8C move.w #1,$1a8(a5) */
    }
    r->a[7] += 4u;                             /* 0x04AA92 rts */
    return 0;
}
