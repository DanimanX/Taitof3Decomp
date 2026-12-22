/* ROM 0x02ECFC: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02ECFC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002ED02u: goto L_02ED02;
    case 0x0002ED24u: goto L_02ED24;
    default: goto L_02ECFC;
    }

L_02ECFC:
    push_long(m, r, 0x0002ED02u);                                        /* 0x02ECFC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02ED02:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0002E88Cu);             /* 0x02ED02 tst.l d7; 0x02ED04 bpl.w $2e88c */
    if ((uint16_t)r->d[2] > 0x48u) goto L_02ECFC;                      /* 0x02ED08 cmpi.w #$48, d2; 0x02ED0C bhi.b $2ecfc */
    if ((int16_t)r->d[3] < -0x10) goto L_02ECFC;                       /* 0x02ED0E cmpi.w #$fff0, d3; 0x02ED12 blt.b $2ecfc */
    if ((int16_t)r->d[3] > 0x30) goto L_02ECFC;                        /* 0x02ED14 cmpi.w #$30, d3; 0x02ED18 bgt.b $2ecfc */
    r->d[0] = set_word(r->d[0], 0x14u);                                /* 0x02ED1A move.w #$14, d0 */
    push_long(m, r, 0x0002ED24u);                                        /* 0x02ED1E jsr $2a9e0.l */
    return leave(r, 0x0002A9E0u);
L_02ED24:
    return leave(r, 0x0002E88Cu);                                        /* 0x02ED24 bra.w $2e88c */
}
