/* ROM 0x023732: spawn fade/transition task 1 via Gl_001638, seed fade counter A5-0x7F3C, and yield via Gl_0014F2. */
#include "gl_auto.h"

int Gl_023732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d6, d7;

    push_long(m, r, 0x00023738u);                          /* 0x023732 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                         /* 0x023738 addq.l #$6, a7 */

    wr8(m, a5 - 0x5D1Cu, 1u);                              /* 0x02373A move.b #$1, -$5d1c(a5) */
    wr8(m, a5 - 0x5CF7u, 0xFFu);                           /* 0x023740 st.b -$5cf7(a5) */
    wr16(m, a5 - 0x5CFAu, 0xFFFFu);                        /* 0x023744 move.w #$ffff, -$5cfa(a5) */

    d7 = rd32(m, a5 - 0x7F3Cu) & 0xFFFF0000u;              /* 0x02374A..0x02374E */
    d6 = 0x00010000u;                                      /* 0x023750 move.l #$10000, d6 */
    d7 += d6;                                              /* 0x023756 add.l d6, d7 */
    wr32(m, a5 - 0x7F3Cu, d7);                             /* 0x023758 move.l d7, -$7f3c(a5) */
    r->d[6] = d6;
    r->d[7] = d7;

    push_word(m, r, 1u);                                   /* 0x02375C move.w #$1, -(a7) */
    push_long(m, r, 0x00023766u);                          /* 0x023760 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00023766u)                              /* yielded to scheduler */
        return 0;

    /* 0x023766..0x023812 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
