/* ROM 0x044D7C: assign sprite Z/priority from A5+0x18E into A6+0x12 and
 * step A5+0x18E down by 4, wrapping to 0x480 below 0x384. d0 is saved/restored. */
#include "bb_auto.h"

int Bb_044D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv0 = r->d[0];
    uint16_t d0;

    wr32(m, sp - 4u, sv0);                      /* 0x044D7C move.l d0,-(a7) */
    r->a[7] = sp - 4u;
    d0 = rd16(m, a5 + 0x18Eu);                  /* 0x044D7E */
    wr16(m, a6 + 0x12u, d0);                    /* 0x044D82 */
    d0 = (uint16_t)(d0 - 4u);                   /* 0x044D86 subq.w #4,d0 */
    if ((uint16_t)(d0 - 0x0384u) & 0x8000u)     /* 0x044D88 cmpi.w #$384,d0 ; bpl */
        d0 = 0x0480u;                           /* 0x044D8E */
    wr16(m, a5 + 0x18Eu, d0);                   /* 0x044D92 */
    r->d[0] = sv0;                              /* 0x044D96 move.l (a7)+,d0 */
    r->a[7] = sp + 4u;                          /* 0x044D98 rts */
    return 0;
}
