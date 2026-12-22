/* ROM 0x02E4C0: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02E4C0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002E4E6u: goto L_02E4E6;
    case 0x0002E4F2u: goto L_02E4F2;
    default: goto L_02E4C0;
    }

L_02E4C0:
    push_long(m, r, 0x0002E4C6u);                                        /* 0x02E4C0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E4C6 beq.w $2e83e */
L_02E4CA:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x0002D4D8u);    /* 0x02E4CA cmpi.w #$4, $5c(a3); 0x02E4D0 bne.w $2d4d8 */
    if ((uint16_t)r->d[2] <= 0x88u) goto L_02E4E8;                     /* 0x02E4D4 cmpi.w #$88, d2; 0x02E4D8 bls.w $2e4e8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E4DC clr.w $58(a2) */
    push_long(m, r, 0x0002E4E6u);                                        /* 0x02E4E0 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E4E6:
    goto L_02E4CA;                                                     /* 0x02E4E6 bra.b $2e4ca */
L_02E4E8:
    r->d[0] = set_word(r->d[0], 0xDu);                                 /* 0x02E4E8 move.w #$d, d0 */
    push_long(m, r, 0x0002E4F2u);                                        /* 0x02E4EC jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E4F2:
    goto L_02E4CA;                                                     /* 0x02E4F2 bra.b $2e4ca */
}
