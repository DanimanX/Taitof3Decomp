/* ROM 0x023F8A: hover control of a companion object (A2) over its fighter (A3): aim for 0x70 above A3+8. Too low or too high sets
 * the vertical speed +0x3C to +2 / -2; close enough stops it and bobs +0x4C with the sine table (phase +0x66). */
#include "kk_auto.h"

int Kk_023F8A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x8u, (uint16_t)(rd16(m, r->a[2] + 0x8u) & 0xFFFEu)); /* 0x023F8A andi.w #$fffe, $8(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x8u));              /* 0x023F90 move.w $8(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0070u)); /* 0x023F94 addi.w #$70, d0 */
    {                                                                  /* 0x023F98..0x023F9E sub.w $8(a2), d0 ; bgt.b $23fc2 ; blt.b $23ff2 */
        const uint16_t s = rd16(m, r->a[2] + 0x8u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d > (int16_t)s) goto L_023FC2;
        if ((int16_t)d < (int16_t)s) goto L_023FF2;
    }
L_023FA0:
    wr8(m, r->a[2] + 0x66u, (uint8_t)(rd8(m, r->a[2] + 0x66u) + 0x08u)); /* 0x023FA0 addq.b #$8, $66(a2) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x66u);       /* 0x023FA4 move.b $66(a2), d0 */
    push_long(m, r, 0x00023FACu);                                      /* 0x023FA8 jsr $dd2.w */
    if (Kk_000DD2(m, r) < 0) return -1;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x023FAC swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x023FAE clr.w d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x023FB0 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x023FB2 asr.l #$6, d0 */
    wr32(m, r->a[2] + 0x4Cu, r->d[0]);                                 /* 0x023FB4 move.l d0, $4c(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x023FB8 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023FBC clr.l $40(a2) */
    r->a[7] += 4u;                                                     /* 0x023FC0 rts  */
    return 0;
L_023FC2:
    if ((int16_t)rd16(m, r->a[3] + 0x60u) < 0) goto L_023FCE;          /* 0x023FC2..0x023FC6 tst.w $60(a3) ; bmi.b $23fce */
    if (rd16(m, r->a[3] + 0x8u) != 0u) goto L_023FDE;                  /* 0x023FC8..0x023FCC tst.w $8(a3) ; bne.b $23fde */
L_023FCE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8u));              /* 0x023FCE move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0070u)); /* 0x023FD2 subi.w #$70, d0 */
    if ((int16_t)r->d[0] < (int16_t)rd16(m, r->a[3] + 0x8u)) goto L_023FEA; /* 0x023FD6..0x023FDA cmp.w $8(a3), d0 ; blt.b $23fea */
    goto L_023FA0;                                                     /* 0x023FDC bra.b $23fa0 */
L_023FDE:
    if (rd16(m, r->a[2] + 0x5Au) == 0u) goto L_023FCE;                 /* 0x023FDE..0x023FE2 tst.w $5a(a2) ; beq.b $23fce */
    if ((int16_t)r->d[0] < 32) goto L_023FA0;                          /* 0x023FE4..0x023FE8 cmpi.w #$20, d0 ; blt.b $23fa0 */
L_023FEA:
    wr16(m, r->a[2] + 0x3Cu, 0x0002u);                                 /* 0x023FEA move.w #$2, $3c(a2) */
    r->a[7] += 4u;                                                     /* 0x023FF0 rts  */
    return 0;
L_023FF2:
    if ((int16_t)rd16(m, r->a[3] + 0x60u) < 0) goto L_023FFE;          /* 0x023FF2..0x023FF6 tst.w $60(a3) ; bmi.b $23ffe */
    if (rd16(m, r->a[3] + 0x8u) != 0u) goto L_02400E;                  /* 0x023FF8..0x023FFC tst.w $8(a3) ; bne.b $2400e */
L_023FFE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8u));              /* 0x023FFE move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0070u)); /* 0x024002 subi.w #$70, d0 */
    if ((int16_t)r->d[0] > (int16_t)rd16(m, r->a[3] + 0x8u)) goto L_02401C; /* 0x024006..0x02400A cmp.w $8(a3), d0 ; bgt.b $2401c */
    goto L_023FA0;                                                     /* 0x02400C bra.b $23fa0 */
L_02400E:
    if (rd16(m, r->a[2] + 0x5Au) == 0u) goto L_023FFE;                 /* 0x02400E..0x024012 tst.w $5a(a2) ; beq.b $23ffe */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x024014 neg.w d0 */
    if ((int16_t)r->d[0] < 32) goto L_023FA0;                          /* 0x024016..0x02401A cmpi.w #$20, d0 ; blt.b $23fa0 */
L_02401C:
    wr16(m, r->a[2] + 0x3Cu, 0xFFFEu);                                 /* 0x02401C move.w #$fffe, $3c(a2) */
    r->a[7] += 4u;                                                     /* 0x024022 rts  */
    return 0;
}
