/* ROM 0x072F4E: check boss sub-slots via 0x073968 and, when all empty, clear A4 slot and set A5-0x5CE4. */
#include "gl_auto.h"

int Gl_072F4E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00072F52u);                       /* 0x072F4E jsr $73968(pc) */
    r->d[7] = 7u;                                       /* 0x07396C moveq #$7,d7 clears upper D7 (Gl_073968 preserves high word) */
    if (Gl_073968(m, r) < 0)
        return -1;

    if ((uint8_t)r->d[0] == 0u) {                       /* 0x072F52 beq.b $72f56 */
        wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);            /* 0x072F56 move.w #$ffff,-$5ce4(a5) */
        wr16(m, r->a[4], 0u);                           /* 0x072F5C clr.w (a4) */
    }

    r->a[7] += 4u;                                      /* 0x072F54 / 0x072F5E rts */
    return 0;
}
