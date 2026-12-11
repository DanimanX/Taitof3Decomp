/* ROM 0x0466BE: award 0x2000 score, increment A5-0x4732 by 2, flag +0x142, and spawn a group-11 object via 0x044BAA. */
#include "gl_auto.h"

int Gl_0466BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = 0x00002000u;                                              /* 0x0466BE move.l #$2000, d0 */
    push_long(m, r, 0x000466CAu);                                       /* 0x0466C4 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));      /* 0x0466CA addq.w #$2, -$4732(a5) */
    wr8(m, a4 + 0x142u, 0xFFu);                                         /* 0x0466CE st.b $142(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a5 - 0x7F0Au) & 1u)); /* 0x0466D2 move.w -$7f0a(a5), d3 ; 0x0466D6 andi.w #$1, d3 */
    r->a[0] = 0x00044BC4u;                                              /* 0x0466DA lea.l $44bc4(pc), a0 */
    r->a[2] = a4 + 0x148u;                                              /* 0x0466DE lea.l $148(a4), a2 */
    return Gl_044BAA(m, r);                                             /* 0x0466E2 jmp $44baa(pc) */
}
