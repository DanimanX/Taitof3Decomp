/* ROM 0x016542: action 0x4D of 0x0164E2, script event: set up the first projectile (object at +0x2C) */
#include "kk_auto.h"

int Kk_016542(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = rd32(m, a2 + 0x2Cu);                                     /* 0x016542 movea.l $2c(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, a2);                                      /* 0x016546 move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 0x01u, 0x80u);                                    /* 0x01654A move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_01655E;                 /* 0x016550..0x016556 cmpi.w #$6, $14(a2) ; beq.b $1655e */
    wr8(m, r->a[0] + 0x01u, (uint8_t)(rd8(m, r->a[0] + 0x01u) | 0x40u)); /* 0x016558 bset.b #$6, $1(a0) */
L_01655E:
    wr16(m, r->a[0] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x01655E move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x016564 move.w $c(a2), $c(a0) */
    r->pc = 0x01656Au; return 0;
}
