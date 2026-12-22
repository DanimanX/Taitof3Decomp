/* ROM 0x031DAC: AI handlers 0x031DAC-0x031DEB (targets of the weight table 0x0319B4), ending in 0x030FBC, 0x030FFC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031DAC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031DD0u: goto L_031DD0;
    case 0x031DE8u: goto L_031DE8;
    default: goto L_031DAC;
    }

L_031DAC:
    if ((uint16_t)r->d[2] <= 0x70u) {                                  /* 0x031DAC cmpi.w #$70, d2; 0x031DB0 bhi.b $31db4 */
        goto L_031DBE;                                                 /* 0x031DB2 bra.b $31dbe */
    }
    r->a[1] = 0x031DF0u;                                               /* 0x031DB4 lea.l $31df0.l, a1 */
    goto L_031DC4;                                                     /* 0x031DBA bra.w $31dc4 */
L_031DBE:
    r->a[1] = 0x031DECu;                                               /* 0x031DBE lea.l $31dec.l, a1 */
L_031DC4:
    r->a[0] = 0x031F04u;                                               /* 0x031DC4 lea.l $31f04.l, a0 */
    push_long(m, r, 0x031DD0u);                                        /* 0x031DCA jsr $31ff4.l */
    return leave(r, 0x031FF4u);
L_031DD0:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031DD0 tst.b d0; 0x031DD2 beq.w $30ffc */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x031DD6 cmpi.w #$60, d2; 0x031DDA bhi.w $30fbc */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x031DDE move.w #$1d, d0 */
    push_long(m, r, 0x031DE8u);                                        /* 0x031DE2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031DE8:
    return leave(r, 0x030FBCu);                                        /* 0x031DE8 bra.w $30fbc */
}
