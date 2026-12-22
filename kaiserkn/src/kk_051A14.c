/* ROM 0x051A14: wait A5+0x6310 frames (yields; resumes at 0x051A2A) */
#include "kk_auto.h"

int Kk_051A14(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00051A14u: goto L_051A14;
    case 0x00051A2Au: goto L_051A2A;
    default: goto L_051A14;
    }

L_051A14:
    push_long(m, r, r->d[0]);                                          /* 0x051A14 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6310u));                /* 0x051A18 move.w $6310(a5), d0 */
L_051A1C:
    if ((uint16_t)r->d[0] == 0u) goto L_051A34;                        /* 0x051A1C..0x051A1E tst.w d0 ; beq.w $51a34 */
    push_word(m, r, 0x0001u);                                          /* 0x051A22 move.w #$1, -(a7) */
    push_long(m, r, 0x00051A2Au);                                      /* 0x051A26 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_051A2A:
    r->a[7] += 2u;                                                     /* 0x051A2A addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x051A2C subq.w #$1, d0 */
    goto L_051A1C;                                                     /* 0x051A2E jmp $51a1c.l */
L_051A34:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x051A34 movem.l (a7)+, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x051A38 rts  */
    return 0;
}
