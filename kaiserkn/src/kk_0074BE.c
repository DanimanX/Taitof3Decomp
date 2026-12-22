/* ROM 0x0074BE: can the opponent A3 = *(A2+0x6C) be hit now? D0 = -1 yes, 0 no (flag bit 7 set, flag bit 4 set with A3+0x1A running,
 * flag bit 2 set, or A3+0xA6 running). 0x0074CC (kk_0074CC.c) is a second entry. */
#include "kk_auto.h"

int Kk_0074BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = rd32(m, r->a[2] + 0x6Cu);                                       /* 0x0074BE movea.l $6c(a2), a3 */
    int ok = 1;

    r->a[3] = a3;
    if ((rd8(m, a3) & 0x80u) != 0u) ok = 0;                                       /* 0x0074C2 btst.b #$7, (a3) ; 0x0074C8 bne.b $74ea */
    else if ((rd8(m, a3) & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) ok = 0;     /* 0x0074CA btst.b #$4 ; 0x0074D0 beq.b $74d8 ; 0x0074D2 tst.w $1a(a3) ; 0x0074D6 bne.b $74ea */
    else if ((rd8(m, a3) & 0x04u) != 0u) ok = 0;                                  /* 0x0074D8 btst.b #$2, (a3) ; 0x0074DE bne.b $74ea */
    else if (rd16(m, a3 + 0xA6u) != 0u) ok = 0;                                   /* 0x0074E0 tst.w $a6(a3) ; 0x0074E4 bne.b $74ea */
    if (ok) r->d[0] = 0xFFFFFFFFu;                                                /* 0x0074E6 moveq #$ff, d0 ; 0x0074E8 rts */
    else r->d[0] = 0u;                                                            /* 0x0074EA moveq #$0, d0 ; 0x0074EC rts */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}
