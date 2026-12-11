/* ROM 0x045EC2: award 0x2000 score via 0x001F24, increment A5-0x4732 by 2,
 * mark A4+0xFA disabled (0xFF), and spawn the damage effect object from ROM
 * 0x044BC4 at A4+0x100 via tail-call to 0x044BAA. */
#include "gl_auto.h"

int Gl_045EC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = 0x00002000u;                              /* 0x045EC2 move.l #$2000,d0 */
    push_long(m, r, 0x045ECEu);                         /* 0x045EC8 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x045ECE addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x00FAu, 0xFFu);                        /* 0x045ED2 st.b $fa(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a5 - 0x7F0Au) & 1u)); /* 0x045ED6..045EDA */
    r->a[0] = 0x00044BC4u;                              /* 0x045EDE lea.l $44bc4(pc),a0 */
    r->a[2] = a4 + 0x0100u;                             /* 0x045EE2 lea.l $100(a4),a2 */
    return Gl_044BAA(m, r);                             /* 0x045EE6 jmp $44baa(pc) */
}
