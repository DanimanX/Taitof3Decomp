/* ROM 0x04732E: "just hit" transition: award 0x2000 points, bump the A5-0x4732 counter, set A4+0x1BA and hand the record at A4+0x1C0 to 0x044BAA. */
#include "gl_auto.h"
int Gl_04732E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00002000u;                                         /* 0x04732E move.l #$2000,d0 */
    push_long(m, r, 0x0004733Au);                                  /* 0x047334 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u, (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u)); /* 0x04733A addq.w #$2,-$4732(a5) */
    wr8(m, r->a[4] + 0x1BAu, 0xFFu);                               /* 0x04733E st.b $1ba(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x7F0Au); /* 0x047342 move.w -$7f0a(a5),d3 */
    r->d[3] &= 0xFFFF0001u;                                        /* 0x047346 andi.w #$1,d3 */
    r->a[0] = 0x00044C0Au;                                         /* 0x04734A lea.l $44c0a(pc),a0 */
    r->a[2] = r->a[4] + 0x1C0u;                                    /* 0x04734E lea.l $1c0(a4),a2 */
    return Gl_044BAA(m, r);                                        /* 0x047352 jmp $44baa(pc) */
}
