/* ROM 0x014898: air throw 0x014836 loop: landing, and script event 1 (hit effect, victim placed at the hold point) */
#include "kk_auto.h"

int Kk_014898(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x0148B2u) goto L_0148B2;
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_0148B2;               /* 0x014898..0x01489C tst.l $8(a2) ; bgt.b $148b2 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01489E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0148A2 clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x0148A6 lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0148AA..0x0148AE clr.w $62(a2) ; bra.w $14976 */
    r->pc = 0x014976u; return 0;
L_0148B2:
    if ((uint16_t)r->d[7] != 0u) { r->pc = 0x014976u; return 0; }      /* 0x0148B2..0x0148B4 tst.w d7 ; bne.w $14976 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) { r->pc = 0x01491Eu; return 0; } /* 0x0148B8..0x0148BE cmpi.b #$1, $6(a4) ; bne.b $1491e */
    r->a[0] = r->a[4];                                                 /* 0x0148C0 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x0148C2 movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x0148C6 movea.l $6c(a2), a1 */
    push_long(m, r, 0x0148D0u);                                        /* 0x0148CA jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2];                                                      /* the callee leaves A2 = +0x6C of the victim (normally the same fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0148D0 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x0148D4 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_0148E2;             /* 0x0148D8..0x0148DE btst.b #$0, $c(a2) ; bne.b $148e2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x0148E0 neg.w d0 */
L_0148E2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x0148E2 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x0148E6 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x0148EA move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x0148EE add.w $6(a1), d0 */
    r->pc = 0x0148F2u; return 0;
}
