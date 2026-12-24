/* ROM 0x040026: task body segment; runs stage/palette setup (0x0507C2) and yields at 0x000A86, or resumes at 0x040038 to flag 0x45B6(A5) */
#include "kk_auto.h"

int Kk_040026(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x04003Eu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x04003E rts */
        r->a[7] += 4u;
        return 0;
    }

    if (r->pc == 0x04002Cu) {
        push_long(m, r, 0x040030u);                               /* 0x04002C jsr $3f44c(pc) */
        r->pc = 0x03F44Cu;
        return 0;
    }

    switch (r->pc) {
    case 0x040026u:
        /* 0x040026: jsr $507c2.l */
        push_long(m, r, 0x04002Cu);
        return (r->pc = 0x0507C2u, Kk_0507C2(m, r));

    case 0x040030u:                                                /* return of 0x03F44C */
        push_word(m, r, 0x0001u);                                  /* 0x040030 move.w #$1,-(a7) */
        push_long(m, r, 0x00040038u);                              /* 0x040034 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;

    case 0x040038u:
        /* 0x040038: addq.l #$2, a7 */
        r->a[7] += 2u;
        /* 0x04003A: st.b $45b6(a5) */
        wr8(m, r->a[5] + 0x45B6u, 0xFFu);
        /* 0x04003E: rts */
        r->pc = 0x04003Eu;
        return 0;

    default:
        return -1;
    }
}
