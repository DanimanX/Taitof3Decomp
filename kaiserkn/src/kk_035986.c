/* ROM 0x035986: AI handlers 0x035986-0x0359AB (reached by call 0x035986), ending in 0x0337C8, 0x0359AC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_035986(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035996u: goto L_035996;
    default: goto L_035986;
    }

L_035986:
    push_long(m, r, 0x03598Cu);                                        /* 0x035986 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03598C clr.w $58(a2) */
    push_long(m, r, 0x035996u);                                        /* 0x035990 jsr $2a8a2.l */
    return (r->pc = 0x02A8A2u, Kk_02A8A2(m, r));
L_035996:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035996 btst.b #$1d, d6; 0x03599A beq.w $337c8 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 4) return leave(r, 0x0359ACu); /* 0x03599E cmpi.w #$4, $62(a3); 0x0359A4 bgt.w $359ac */
    goto L_035986;                                                     /* 0x0359A8 bra.w $35986 */
}
