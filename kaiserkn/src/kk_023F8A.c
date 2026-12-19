/* ROM 0x023F8A: adjust a 16-bit position at $8(A2) toward a target at $8(A3) by up to 0x70 per frame,
 * updating animation state at $66(A2) and $4C(A2) when aligned. */
#include "kk_auto.h"

int Kk_023F8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t sp = r->a[7];
    int16_t val_a2, val_a3, diff;
    uint32_t d0;

    /* 0x023F8A: andi.w #$fffe, $8(a2) */
    val_a2 = (int16_t)rd16(m, a2 + 0x0008u);
    val_a2 &= (int16_t)0xFFFE;
    wr16(m, a2 + 0x0008u, (uint16_t)val_a2);

    /* 0x023F90: move.w $8(a3), d0 */
    val_a3 = (int16_t)rd16(m, a3 + 0x0008u);
    d0 = (uint32_t)(int32_t)val_a3;

    /* 0x023F94: addi.w #$70, d0 */
    d0 = (uint32_t)(int32_t)(d0 + 0x0070u);

    /* 0x023F98: sub.w $8(a2), d0 */
    diff = (int16_t)(val_a3 + 0x0070) - val_a2;

    /* 0x023F9C: bgt.b $23fc2 */
    if (diff > 0) goto path_gt;
    /* 0x023F9E: blt.b $23ff2 */
    if (diff < 0) goto path_lt;

    /* 0x023FA0: addq.b #$8, $66(a2) */
    {
        uint8_t v = (uint8_t)(rd8(m, a2 + 0x0066u) + 8u);
        wr8(m, a2 + 0x0066u, v);

        /* 0x023FA4: move.b $66(a2), d0 */
        d0 = (uint32_t)v;

        /* 0x023FA8: jsr $dd2.w - Kk_000DD2 does move.b d0,d0 (zero-extend byte to word) */
        d0 = (d0 & 0x000000FFu);

        /* 0x023FAC: swap d0 */
        d0 = (d0 << 16) | ((d0 >> 16) & 0xFFFFu);

        /* 0x023FAE: clr.w d0 */
        d0 &= 0xFFFF0000u;

        /* 0x023FB0: asr.l #$8, d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);

        /* 0x023FB2: asr.l #$6, d0 */
        d0 = (uint32_t)((int32_t)d0 >> 6);

        /* 0x023FB4: move.l d0, $4c(a2) */
        wr32(m, a2 + 0x004Cu, d0);

        /* 0x023FB8: clr.l $3c(a2) */
        wr32(m, a2 + 0x003Cu, 0u);

        /* 0x023FBC: clr.l $40(a2) */
        wr32(m, a2 + 0x0040u, 0u);

        /* 0x023FC0: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }

path_gt:
    /* 0x023FC2: tst.w $60(a3) */
    {
        int16_t t = (int16_t)rd16(m, a3 + 0x0060u);
        /* 0x023FC6: bmi.b $23fce */
        if (t >= 0) {
            /* 0x023FC8: tst.w $8(a3) */
            if (val_a3 != 0) goto gt_check_5a;
        }
    }
    /* 0x023FCE: move.w $8(a2), d0 */
    d0 = (uint32_t)(int32_t)val_a2;
    /* 0x023FD2: subi.w #$70, d0 */
    d0 = (uint32_t)(int32_t)(d0 - 0x0070u);
    /* 0x023FD6: cmp.w $8(a3), d0 */
    /* 0x023FDA: blt.b $23fea */
    if ((int16_t)d0 < val_a3) {
        /* 0x023FEA: move.w #$2, $3c(a2) */
        wr16(m, a2 + 0x003Cu, 2u);
        /* 0x023FF0: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }
    /* 0x023FDC: bra.b $23fa0 */
    goto do_addq;

gt_check_5a:
    /* 0x023FDE: tst.w $5a(a2) */
    if (rd16(m, a2 + 0x005Au) != 0) {
        /* 0x023FE4: cmpi.w #$20, d0 */
        if ((int16_t)d0 < 0x0020) goto do_addq;
        /* 0x023FEA: move.w #$2, $3c(a2) */
        wr16(m, a2 + 0x003Cu, 2u);
        /* 0x023FF0: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }
    goto gt_fce;

do_addq:
    /* 0x023FA0: addq.b #$8, $66(a2) */
    {
        uint8_t v = (uint8_t)(rd8(m, a2 + 0x0066u) + 8u);
        wr8(m, a2 + 0x0066u, v);

        /* 0x023FA4: move.b $66(a2), d0 */
        d0 = (uint32_t)v;

        /* 0x023FA8: jsr $dd2.w - Kk_000DD2 does move.b d0,d0 (zero-extend byte to word) */
        d0 = (d0 & 0x000000FFu);

        /* 0x023FAC: swap d0 */
        d0 = (d0 << 16) | ((d0 >> 16) & 0xFFFFu);

        /* 0x023FAE: clr.w d0 */
        d0 &= 0xFFFF0000u;

        /* 0x023FB0: asr.l #$8, d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);

        /* 0x023FB2: asr.l #$6, d0 */
        d0 = (uint32_t)((int32_t)d0 >> 6);

        /* 0x023FB4: move.l d0, $4c(a2) */
        wr32(m, a2 + 0x004Cu, d0);

        /* 0x023FB8: clr.l $3c(a2) */
        wr32(m, a2 + 0x003Cu, 0u);

        /* 0x023FBC: clr.l $40(a2) */
        wr32(m, a2 + 0x0040u, 0u);

        /* 0x023FC0: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }

gt_fce:
    /* 0x023FCE: move.w $8(a2), d0 */
    d0 = (uint32_t)(int32_t)val_a2;
    /* 0x023FD2: subi.w #$70, d0 */
    d0 = (uint32_t)(int32_t)(d0 - 0x0070u);
    /* 0x023FD6: cmp.w $8(a3), d0 */
    /* 0x023FDA: blt.b $23fea */
    if ((int16_t)d0 < val_a3) {
        /* 0x023FEA: move.w #$2, $3c(a2) */
        wr16(m, a2 + 0x003Cu, 2u);
        /* 0x023FF0: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }
    /* 0x023FDC: bra.b $23fa0 */
    goto do_addq;

path_lt:
    /* 0x023FF2: tst.w $60(a3) */
    {
        int16_t t = (int16_t)rd16(m, a3 + 0x0060u);
        /* 0x023FF6: bmi.b $23ffe */
        if (t >= 0) {
            /* 0x023FF8: tst.w $8(a3) */
            if (val_a3 != 0) goto lt_check_5a;
        }
    }
    /* 0x023FFE: move.w $8(a2), d0 */
    d0 = (uint32_t)(int32_t)val_a2;
    /* 0x024002: subi.w #$70, d0 */
    d0 = (uint32_t)(int32_t)(d0 - 0x0070u);
    /* 0x024006: cmp.w $8(a3), d0 */
    /* 0x02400A: bgt.b $2401c */
    if ((int16_t)d0 > val_a3) {
        /* 0x02401C: move.w #$fffe, $3c(a2) */
        wr16(m, a2 + 0x003Cu, (uint16_t)-2);
        /* 0x024022: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }
    /* 0x02400C: bra.b $23fa0 */
    goto do_addq;

lt_check_5a:
    /* 0x02400E: tst.w $5a(a2) */
    if (rd16(m, a2 + 0x005Au) != 0) {
        /* 0x024014: neg.w d0 */
        int16_t neg = (int16_t)(-(int16_t)d0);
        /* 0x024016: cmpi.w #$20, d0 */
        if (neg < 0x0020) goto do_addq;
        /* 0x02401C: move.w #$fffe, $3c(a2) */
        wr16(m, a2 + 0x003Cu, (uint16_t)-2);
        /* 0x024022: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }
    goto lt_fce;

lt_fce:
    /* 0x023FFE: move.w $8(a2), d0 */
    d0 = (uint32_t)(int32_t)val_a2;
    /* 0x024002: subi.w #$70, d0 */
    d0 = (uint32_t)(int32_t)(d0 - 0x0070u);
    /* 0x024006: cmp.w $8(a3), d0 */
    /* 0x02400A: bgt.b $2401c */
    if ((int16_t)d0 > val_a3) {
        /* 0x02401C: move.w #$fffe, $3c(a2) */
        wr16(m, a2 + 0x003Cu, (uint16_t)-2);
        /* 0x024022: rts */
        r->a[7] = sp + 4u;
        r->d[0] = d0 & 0x0000FFFFu;
        return 0;
    }
    /* 0x02400C: bra.b $23fa0 */
    goto do_addq;
}
