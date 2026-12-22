#include "kk_auto.h"

/* ROM 0x087FAE: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_087FAA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00087FAEu: goto L087FAE;
    case 0x00087FB6u: goto L087FB6;
    case 0x00087FC2u: goto L087FC2;
    case 0x00087FD0u: goto L087FD0;
    case 0x00087FDEu: goto L087FDE;
    case 0x00087FEAu: goto L087FEA;
    case 0x00087FF2u: goto L087FF2;
    case 0x00087FFAu: goto L087FFA;
    case 0x00088002u: goto L088002;
    case 0x0008800Au: goto L08800A;
    case 0x00088010u: goto L088010;
    case 0x0008802Au: goto L08802A;
    case 0x00088038u: goto L088038;
    default: return -1;
    }
L087FAE:
    /* 0x087FAE lea.l $87f4a(pc), a0 */ r->a[0] = 0x00087F4Au;
    /* 0x087FB2 jsr $87492(pc) */ push_long(m, r, 0x00087FB6u); r->pc = 0x00087492u; return 0;
L087FB6:
    /* 0x087FB6 move.w #$2, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x2u);
    /* 0x087FBA move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x087FBC jsr $43434.l */ push_long(m, r, 0x00087FC2u); r->pc = 0x00043434u; return 0;
L087FC2:
    /* 0x087FC2 move.l #$88088, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00088088u);
    /* 0x087FC8 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x087FCC jsr $c56.w */ push_long(m, r, 0x00087FD0u); r->pc = 0xC56u; return 0;
L087FD0:
    /* 0x087FD0 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x087FD2 lea.l $88060(pc), a0 */ r->a[0] = 0x00088060u;
    /* 0x087FD6 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x087FDA jsr $87514(pc) */ push_long(m, r, 0x00087FDEu); r->pc = 0x00087514u; return 0;
L087FDE:
    /* 0x087FDE lea.l $88076(pc), a0 */ r->a[0] = 0x00088076u;
    /* 0x087FE2 lea.l -$c(a6), a2 */ r->a[2] = r->a[6] - 0xCu;
    /* 0x087FE6 jsr $87514(pc) */ push_long(m, r, 0x00087FEAu); r->pc = 0x00087514u; return 0;
L087FEA:
    /* 0x087FEA lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x087FEE jsr $874ba(pc) */ push_long(m, r, 0x00087FF2u); r->pc = 0x000874BAu; return 0;
L087FF2:
    /* 0x087FF2 lea.l $8803c(pc), a0 */ r->a[0] = 0x0008803Cu;
    /* 0x087FF6 jsr $8751e(pc) */ push_long(m, r, 0x00087FFAu); r->pc = 0x0008751Eu; return 0;
L087FFA:
    /* 0x087FFA lea.l -$c(a6), a2 */ r->a[2] = r->a[6] - 0xCu;
    /* 0x087FFE jsr $874ba(pc) */ push_long(m, r, 0x00088002u); r->pc = 0x000874BAu; return 0;
L088002:
    /* 0x088002 lea.l $8804e(pc), a0 */ r->a[0] = 0x0008804Eu;
    /* 0x088006 jsr $8751e(pc) */ push_long(m, r, 0x0008800Au); r->pc = 0x0008751Eu; return 0;
L08800A:
    /* 0x08800A tst.b $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0u;
    /* 0x08800E bne.b $88020 */ if (take) goto L088020;
L088010:
    /* 0x088010 cmpi.l #$88068, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088068u;
    /* 0x088018 bcs.b $88020 */ if (take) goto L088020;
    /* 0x08801A move.b #$10, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x10u);
L088020:
    /* 0x088020 cmpi.l #$8807e, -$c(a6) */ take = rd32(m, r->a[6] - 0xCu) < 0x0008807Eu;
    /* 0x088028 bcs.b $88030 */ if (take) goto L088030;
L08802A:
    /* 0x08802A move.b #$20, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x20u);
L088030:
    /* 0x088030 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088034 jsr $a86.w */ push_long(m, r, 0x00088038u); r->pc = 0xA86u; return 0;
L088038:
    /* 0x088038 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08803A bra.b $87fea */ goto L087FEA;
}
