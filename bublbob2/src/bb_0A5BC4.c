/* ROM 0x0A5BC4: (re)load the stage-0 sprite bank descriptor 0x04B694 through
 * 0x00CFE6 and arm the little script at ROM 0x0A614A: the first byte goes to
 * A5+0x699A, the cursor A5+0x699C points just past it, A5+0x69A0 = 4 spell
 * slots and A5-0x7D7C (0x400284) = 0x40. */
#include "bb_auto.h"

int Bb_0A5BC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = 0x000A614Au;                  /* 0x0A5BD0 lea $a614a(pc),a4 */
    uint32_t a5 = r->a[5];

    r->a[0] = 0x0004B694u;                      /* 0x0A5BC4 lea $4b694.l,a0 */
    push_long(m, r, 0x000A5BD0u);               /* 0x0A5BCA jsr 0x00CFE6 */
    if (Bb_00CFE6(m, r) < 0)
        return -1;
    /* 0x0A5BD4 nop */
    wr8(m, a5 + 0x699Au, rd8(m, a4));           /* 0x0A5BD6 move.b (a4)+,$699a(a5) */
    a4 += 1u;
    r->a[4] = a4;
    wr32(m, a5 + 0x699Cu, a4);                  /* 0x0A5BDA move.l a4,$699c(a5) */
    wr16(m, a5 + 0x69A0u, 4u);                  /* 0x0A5BDE */
    wr16(m, a5 - 0x7D7Cu, 0x0040u);             /* 0x0A5BE4 */
    r->a[7] += 4u;                              /* 0x0A5BEA rts */
    return 0;
}
