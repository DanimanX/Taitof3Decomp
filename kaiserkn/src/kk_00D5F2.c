/* ROM 0x00D5F2: reaction to a hit (A2+0x58 of the table at 0x00CD98), number 0x0E: thrown upwards at speed 6 and moved under or over the opponent
 * (pointer +0x6C) until it is 0xA0 high; then reaction 0x10, or 0x12 when the energy is below zero. */
#include "kk_auto.h"

int Kk_00D5F2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00D686u: goto L_00D686;
    default: goto L_00D5F2;
    }
L_00D5F2:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00D5F2 bclr.b #$7, $3(a2) */
    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) goto L_00D612;              /* 0x00D5F8..0x00D5FC tst.w $60(a2) ; bpl.b $d612 */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x00D5FE st.b $139a(a5) */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x00D602 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x001Eu);                     /* 0x00D608 move.w #$1e, ([$6c, a2], $64) */
L_00D612:
    push_long(m, r, 0x00D616u);                                        /* 0x00D612 jsr $7c74.w */
    if (Kk_007C74(m, r) < 0) return -1;
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x00D616 clr.w $1e(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00D61A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x60000u);                                     /* 0x00D61E move.l #$60000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00D626 clr.l $40(a2) */
    r->d[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                    /* 0x00D62A move.l ([$6c, a2], $4), d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x00D632 sub.l $4(a2), d0 */
    if (r->d[0] == 0u) goto L_00D64C;                                  /* 0x00D636 beq.b $d64c */
    if ((int32_t)r->d[0] < 0) goto L_00D644;                           /* 0x00D638 bmi.b $d644 */
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x00D63A..0x00D642 move.l #$50000, $34(a2) ; bra.b $d64c */
    goto L_00D64C;
L_00D644:
    wr32(m, a2 + 0x34u, 0xFFFB0000u);                                  /* 0x00D644 move.l #$fffb0000, $34(a2) */
L_00D64C:
    if ((int16_t)rd16(m, a2 + 0x08u) >= 0xA0) goto L_00D688;           /* 0x00D64C..0x00D652 cmpi.w #$a0, $8(a2) ; bge.b $d688 */
    if (rd32(m, a2 + 0x34u) == 0u) goto L_00D682;                      /* 0x00D654..0x00D658 tst.l $34(a2) ; beq.b $d682 */
    if ((int32_t)rd32(m, a2 + 0x34u) < 0) goto L_00D670;               /* 0x00D65A bmi.b $d670 */
    r->d[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                    /* 0x00D65C move.l ([$6c, a2], $4), d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x00D664 sub.l $4(a2), d0 */
    if ((int32_t)r->d[0] >= 0) goto L_00D682;                          /* 0x00D668 bpl.b $d682 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00D66A..0x00D66E clr.l $34(a2) ; bra.b $d682 */
    goto L_00D682;
L_00D670:
    r->d[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                    /* 0x00D670 move.l ([$6c, a2], $4), d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x00D678 sub.l $4(a2), d0 */
    if ((int32_t)r->d[0] < 0) goto L_00D682;                           /* 0x00D67C bmi.b $d682 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00D67E clr.l $34(a2) */
L_00D682:
    push_long(m, r, 0x00D686u);                                        /* 0x00D682 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00D686:
    goto L_00D64C;                                                     /* 0x00D686 bra.b $d64c */
L_00D688:
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x00D688 move.w $20(a2), $1e(a2) */
    if ((int16_t)rd16(m, a2 + 0x60u) < 0) goto L_00D6A4;               /* 0x00D68E..0x00D692 tst.w $60(a2) ; bmi.b $d6a4 */
    push_long(m, r, 0x00D698u);                                        /* 0x00D694 jsr $e66c(pc) */
    if (Kk_00E66C(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0010u);                              /* 0x00D698 move.w #$10, d0 */
    wr16(m, a2 + 0x1Au, (uint16_t)r->d[0]);                            /* 0x00D69C..0x00D6A0 move.w d0, $1a(a2) ; bra.w $cd80 */
    r->pc = 0x00CD80u; return 0;
L_00D6A4:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x40u));         /* 0x00D6A4 bset.b #$6, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x0012u);                              /* 0x00D6AA move.w #$12, d0 */
    wr16(m, a2 + 0x1Au, (uint16_t)r->d[0]);                            /* 0x00D6AE..0x00D6B2 move.w d0, $1a(a2) ; bra.w $cd80 */
    r->pc = 0x00CD80u; return 0;
}
