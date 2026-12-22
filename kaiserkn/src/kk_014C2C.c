/* ROM 0x014C2C: rising attack 0x014B92 after its first frame wait: launch, rise, fall, landing and recovery loops */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_014C2C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x014C32u: goto L_014C32;
    case 0x014C6Cu: goto L_014C6C;
    case 0x014C8Cu: goto L_014C8C;
    case 0x014CC8u: goto L_014CC8;
    default: goto L_014C2C;
    }
L_014C2C:
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x014C2C movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->pc = 0x014C1Eu; return 0;                                       /* 0x014C30 bra.b $14c1e */
L_014C32:
    wr32(m, a2 + 0x34u, r->d[5]);                                      /* 0x014C32 move.l d5, $34(a2) */
    wr32(m, a2 + 0x38u, r->d[6]);                                      /* 0x014C36 move.l d6, $38(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                      /* 0x014C3A move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                                  /* 0x014C3E move.l #$ffffb000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x014C46 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x014C4C move.w #$30, $a8(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_014C62;             /* 0x014C52..0x014C58 btst.b #$0, $c(a2) ; beq.b $14c62 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x014C5A neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x014C5E neg.l $38(a2) */
L_014C62:
    if ((int16_t)rd16(m, a2 + 0x3Cu) < 0) goto L_014C6E;               /* 0x014C62..0x014C66 tst.w $3c(a2) ; bmi.b $14c6e */
    push_long(m, r, 0x014C6Cu);                                        /* 0x014C68 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_014C6C:
    goto L_014C62;                                                     /* 0x014C6C bra.b $14c62 */
L_014C6E:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x014C6E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x014C72 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x014C76 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x014C7A move.l #$ffffa000, $40(a2) */
L_014C82:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_014C8E;              /* 0x014C82..0x014C86 tst.l $8(a2) ; ble.b $14c8e */
    push_long(m, r, 0x014C8Cu);                                        /* 0x014C88 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_014C8C:
    goto L_014C82;                                                     /* 0x014C8C bra.b $14c82 */
L_014C8E:
    r->a[4] += 0x10u;                                                  /* 0x014C8E lea.l $10(a4), a4 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x014C92 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x014C96 clr.l $40(a2) */
    wr16(m, a2 + 0x58u, 0u);                                           /* 0x014C9A clr.w $58(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x014C9E clr.w $62(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x014CA2 move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x014CA8 clr.w $a8(a2) */
    if (play_sound(m, r, 0x96u, 0x014CBAu) < 0) return -1;             /* 0x014CAC..0x014CBA jsr $7c16.l, sound 0x96 */
L_014CBE:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_014CCA;                      /* 0x014CBE..0x014CC2 tst.w $5e(a2) ; bne.b $14cca */
    push_long(m, r, 0x014CC8u);                                        /* 0x014CC4 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_014CC8:
    goto L_014CBE;                                                     /* 0x014CC8 bra.b $14cbe */
L_014CCA:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x014CCA clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x014CCE clr.w $5e(a2) */
    push_long(m, r, 0x014CD6u);                                        /* 0x014CD2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->pc = 0x013A98u; return 0;                                       /* 0x014CD6 bra.w $13a98 */
}
