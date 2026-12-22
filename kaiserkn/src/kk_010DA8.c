/* ROM 0x010DA8: end of a hop of a fighter: horizontal speed 0x34 with the sign of the facing, one frame at a time
 * (0x0066DE) until the height is 0, then clear the speeds and go back to the dispatcher 0x0103D4. */
#include "kk_auto.h"

int Kk_010DA8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x010E00u: goto L_010E00;
    default: goto L_010DA8;
    }
L_010DA8:
    push_long(m, r, 0x010DACu);                                        /* 0x010DA8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x010DB0u);                                        /* 0x010DAC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x010DB0 clr.l $38(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x010DB4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x010DBA move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x010DC0 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x010DC6 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x010DCA clr.w $54(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_010DFC;             /* 0x010DCE..0x010DD4 btst.b #$0, $c(a2) ; bne.b $10dfc */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x010DD6..0x010DDA neg.l $34(a2) ; bra.b $10dfc */
    goto L_010DFC;
L_010DDC:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_010DFC;               /* 0x010DDC..0x010DE0 tst.l $8(a2) ; bgt.b $10dfc */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x010DE2 bclr.b #$7, $0(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x010DE8 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x010DEC clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x010DF0 clr.l $40(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x010DF4..0x010DF8 clr.w $a8(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
L_010DFC:
    push_long(m, r, 0x010E00u);                                        /* 0x010DFC jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_010E00:
    goto L_010DDC;                                                     /* 0x010E00 bra.b $10ddc */
}
