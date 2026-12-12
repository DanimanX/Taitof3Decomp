/* ROM 0x046D44: "just hit" transition: award 0x2000 points, bump the A5-0x4732 counter, set A4+0x18A and hand the record at A4+0x190 to 0x044BAA. */
#include "gl_auto.h"
int Gl_046D44(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00002000u;                                         /* 0x046D44 move.l #$2000,d0 */
    push_long(m, r, 0x00046D50u);                                  /* 0x046D4A jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u, (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u)); /* 0x046D50 addq.w #$2,-$4732(a5) */
    wr8(m, r->a[4] + 0x18Au, 0xFFu);                               /* 0x046D54 st.b $18a(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x7F0Au); /* 0x046D58 move.w -$7f0a(a5),d3 */
    r->d[3] &= 0xFFFF0001u;                                        /* 0x046D5C andi.w #$1,d3 */
    r->a[0] = 0x00044C0Au;                                         /* 0x046D60 lea.l $44c0a(pc),a0 */
    r->a[2] = r->a[4] + 0x190u;                                    /* 0x046D64 lea.l $190(a4),a2 */
    return Gl_044BAA(m, r);                                        /* 0x046D68 jmp $44baa(pc) */
}
