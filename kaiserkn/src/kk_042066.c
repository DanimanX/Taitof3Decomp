/* ROM 0x042066: run the fighter select/versus intro sequence. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_042066(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00042066u:
        goto L_042066;
    case 0x000420A0u:
        goto L_0420A0;
    case 0x000421B8u:
        goto L_0421B8;
    default:
        /* Other resume points (no capture reaches them yet) */
        return -1;
    }

L_042066:
    /* 0x042066 tst.b $455b(a5); 0x04206A bne.w $42aa0 */
    if (rd8(m, a5 + 0x455Bu) != 0u) {
        /* 0x042AA0 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x04206E tst.b $4559(a5); 0x042072 bpl.b $42086 */
    if ((int8_t)rd8(m, a5 + 0x4559u) < 0) {
        /* 0x042074 tst.b $4556(a5); 0x042078 beq.w $42a7e */
        if (rd8(m, a5 + 0x4556u) == 0u) {
            /* 0x042A7E (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x04207C cmpi.w #$9, $13a6(a5); 0x042082 bhi.w $42fb8 */
        if (rd16(m, a5 + 0x13A6u) > 9u) {
            /* 0x042FB8 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    /* 0x042086 link.w a6, #$ffc0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x40u;
    /* 0x04208A move.w #$1, -$40(a6) */
    wr16(m, r->a[6] - 0x40u, 1u);
    /* 0x042090 sf.b -$34(a6) */
    wr8(m, r->a[6] - 0x34u, 0u);
    /* 0x042094 sf.b -$33(a6) */
    wr8(m, r->a[6] - 0x33u, 0u);
L_042098:
    /* 0x042098..0x04209C move.w #$1, -(a7); jsr $a86.w */
    return yield_frame(m, r, 1u, 0x000420A0u);

L_0420A0:
    /* 0x0420A0 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x0420A2 tst.b $139c(a5); 0x0420A6 beq.b $420ae */
    if (rd8(m, a5 + 0x139Cu) != 0u && rd8(m, a5 + 0x13A1u) != 0u) {
        /* 0x0420AC bne.b $420d8 */
        goto L_0420D8;
    }
    /* 0x0420AE tst.b $455a(a5); 0x0420B2 bne.b $420b6; 0x0420B4 bra.b $42098 */
    if (rd8(m, a5 + 0x455Au) == 0u)
        goto L_042098;
    /* 0x0420B6 move.b #$1, $4561(a5) */
    wr8(m, a5 + 0x4561u, 1u);
    /* 0x0420BC st.b -$34(a6) */
    wr8(m, r->a[6] - 0x34u, 0xFFu);
    /* 0x0420C0 move.b #$f, -$2b(a6) */
    wr8(m, r->a[6] - 0x2Bu, 0x0Fu);
    /* 0x0420C6 move.b #$b, -$2c(a6) */
    wr8(m, r->a[6] - 0x2Cu, 0x0Bu);
    /* 0x0420CC clr.l -$30(a6) */
    wr32(m, r->a[6] - 0x30u, 0u);
    /* 0x0420D0 tst.b $4557(a5); 0x0420D4 smi.b -$33(a6) */
    wr8(m, r->a[6] - 0x33u, ((int8_t)rd8(m, a5 + 0x4557u) < 0) ? 0xFFu : 0x00u);

L_0420D8:
    /* 0x0420D8 tst.b $4560(a5); 0x0420DC beq.b $420e2 */
    if (rd8(m, a5 + 0x4560u) != 0u) {
        /* 0x0420DE jsr $cfe.w (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x0420E2 move.w -$40(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));
    /* 0x0420E6 move.w $454c(a5, d0.w * 2), -$3e(a6) */
    wr16(m, r->a[6] - 0x3Eu, rd16(m, a5 + 0x454Cu + (uint32_t)((int16_t)r->d[0] * 2)));
    /* 0x0420EE move.w -$3e(a6), -$32(a6) */
    wr16(m, r->a[6] - 0x32u, rd16(m, r->a[6] - 0x3Eu));
    /* 0x0420F4 st.b -$3c(a6) */
    wr8(m, r->a[6] - 0x3Cu, 0xFFu);
    /* 0x0420F8 move.l #$e00000, -$38(a6) */
    wr32(m, r->a[6] - 0x38u, 0x00E00000u);
    /* 0x042100 clr.w -$3a(a6) */
    wr16(m, r->a[6] - 0x3Au, 0u);
    /* 0x042104 move.w #$258, -$2a(a6) */
    wr16(m, r->a[6] - 0x2Au, 0x0258u);
    /* 0x04210A clr.w -$28(a6) */
    wr16(m, r->a[6] - 0x28u, 0u);
    /* 0x04210E move.w -$40(a6), d2; 0x042112 not.w d2; 0x042114 andi.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((~rd16(m, r->a[6] - 0x40u)) & 1u));
    /* 0x042118 tst.b $455a(a5, d2.w); 0x04211E beq/bmi $42172 */
    if ((int8_t)rd8(m, a5 + 0x455Au + (uint32_t)(int16_t)r->d[2]) > 0) {
        int skip_pal = 0;
        /* 0x042122 tst.b $4558(a5); 0x042126 bmi $4212e; 0x042128 tst.b $4559(a5); 0x04212C bpl $42142 */
        if ((int8_t)rd8(m, a5 + 0x4558u) < 0 || (int8_t)rd8(m, a5 + 0x4559u) < 0) {
            /* 0x04212E move.w $454c(a5, d2.w * 2), d0 */
            r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x454Cu + (uint32_t)((int16_t)r->d[2] * 2)));
            /* 0x042134 move.w ([$3f1ac, d0.w * 4]), d0 */
            r->d[0] = set_word(r->d[0], rd16(m, rd32(m, 0x0003F1ACu + (uint32_t)((int16_t)r->d[0] * 4))));
            /* 0x04213A move.w $45bc(a5), d1 */
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x45BCu));
            /* 0x04213E btst.l d0, d1; 0x042140 bne.b $42172 */
            if (((r->d[1] >> (r->d[0] & 31u)) & 1u) != 0u)
                skip_pal = 1;
        }
        if (!skip_pal) {
            /* 0x042142 move.w $454c(a5, d2.w * 2), d0 */
            r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x454Cu + (uint32_t)((int16_t)r->d[2] * 2)));
            /* 0x042148 movea.l ([$3f1ac, d0.w * 4], $8), a0 */
            r->a[0] = rd32(m, rd32(m, 0x0003F1ACu + (uint32_t)((int16_t)r->d[0] * 4)) + 8u);
            /* 0x042150 lea.l $40(a0), a0 */
            r->a[0] += 0x40u;
            /* 0x042154 add.w d0, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));
            /* 0x042156 tst.w -$40(a6); 0x04215A bne $42162 */
            if (rd16(m, r->a[6] - 0x40u) == 0u)
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0182u));
            else
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0194u));
            /* 0x042166 lsl.w #$4, d0; 0x042168 swap d0; 0x04216A move.w #$1f, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) << 4));
            r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
            r->d[0] = set_word(r->d[0], 0x001Fu);
            /* 0x04216E jsr $40e46(pc) */
            /* ROM 0x040E46: retry Kk_0027FA until the palette upload is queued. */
            push_long(m, r, 0x00042172u);
            push_long(m, r, 0x00040E4Au);
            if (Kk_0027FA(m, r) < 0)
                return -1;
            /* 0x040E4A beq.b $40e58 (success when Z=1; retry yields at $A86) */
            /* On queue success Kk_0027FA sets D1=0; on failure it leaves A0 unchanged. */
            if (r->d[1] != 0u) {
                /* 0x040E4C..0x040E56 (no capture reaches it yet, not counted) */
                return -1;
            }
            /* 0x040E58 rts */
            r->a[7] += 4u;
        }
    }
    /* 0x042172 sf.b -$3b(a6) */
    wr8(m, r->a[6] - 0x3Bu, 0u);
    /* 0x042176 move.l #$ffff2000, -$10(a6) */
    wr32(m, r->a[6] - 0x10u, 0xFFFF2000u);
    /* 0x04217E clr.l -$c(a6) */
    wr32(m, r->a[6] - 0x0Cu, 0u);
    /* 0x042182 clr.l -$8(a6) */
    wr32(m, r->a[6] - 0x08u, 0u);
    /* 0x042186 move.l #$fe000000, -$18(a6) */
    wr32(m, r->a[6] - 0x18u, 0xFE000000u);
    /* 0x04218E move.l #$d00000, -$14(a6) */
    wr32(m, r->a[6] - 0x14u, 0x00D00000u);
    /* 0x042196 move.w #$9f, d7 */
    r->d[7] = set_word(r->d[7], 0x009Fu);
    /* 0x04219A move.l #$4000000, -$1c(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x04000000u);
    /* 0x0421A2 move.w -$3e(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x3Eu));
    /* 0x0421A6 move.w $fe58(pc, d0.w * 2), d0  [base=0x042000] */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00042000u + (uint32_t)((int16_t)r->d[0] * 2)));
    /* 0x0421AC add.w d0, -$1c(a6) */
    wr16(m, r->a[6] - 0x1Cu, (uint16_t)(rd16(m, r->a[6] - 0x1Cu) + (uint16_t)r->d[0]));
L_0421B0:
    /* 0x0421B0..0x0421B4 move.w #$1, -(a7); jsr $a86.w */
    return yield_frame(m, r, 1u, 0x000421B8u);

L_0421B8:
    /* 0x0421B8 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x0421BA jsr $42774(pc) */
    push_long(m, r, 0x000421BEu);
    if (Kk_042774(m, r) < 0)
        return -1;
    /* 0x0421BE..0x0421E0 */
    r->d[0] = 0xFFFFDC00u;
    r->d[1] = rd32(m, r->a[6] - 0x10u);
    r->d[0] -= r->d[1];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[1] += r->d[0];
    if ((int32_t)r->d[1] >= (int32_t)0xFFFFBC00u) {
        r->d[1] = 0xFFFFBC00u;
        r->d[7] &= ~1u;
    }
    wr32(m, r->a[6] - 0x10u, r->d[1]);
    /* 0x0421E4..0x042206 */
    r->d[0] = 0x0001B000u;
    r->d[1] = rd32(m, r->a[6] - 0x08u);
    r->d[0] -= r->d[1];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[1] += r->d[0];
    if ((int32_t)r->d[1] >= (int32_t)0x00019000u) {
        r->d[1] = 0x00019000u;
        r->d[7] &= ~2u;
    }
    wr32(m, r->a[6] - 0x08u, r->d[1]);
    /* 0x04220A..0x04222C */
    r->d[0] = 0x00040000u;
    r->d[1] = rd32(m, r->a[6] - 0x18u);
    r->d[0] -= r->d[1];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[1] += r->d[0];
    if ((int32_t)r->d[1] >= (int32_t)0xFFE40000u) {
        r->d[1] = 0xFFE40000u;
        r->d[7] &= ~8u;
    }
    wr32(m, r->a[6] - 0x18u, r->d[1]);
    /* 0x042230..0x042252 */
    r->d[0] = 0x00700000u;
    r->d[1] = rd32(m, r->a[6] - 0x14u);
    r->d[0] -= r->d[1];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[1] += r->d[0];
    if ((int32_t)r->d[1] <= (int32_t)0x00900000u) {
        r->d[1] = 0x00900000u;
        r->d[7] &= ~0x10u;
    }
    wr32(m, r->a[6] - 0x14u, r->d[1]);
    /* 0x042256..0x042280 */
    r->d[2] = 0u;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x3Eu));
    r->d[2] = set_word(r->d[2], rd16(m, 0x00042000u + (uint32_t)((int16_t)r->d[2] * 2)));
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
    r->d[0] = r->d[2] + 0xFFC00000u;
    r->d[1] = rd32(m, r->a[6] - 0x1Cu);
    r->d[0] -= r->d[1];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[1] += r->d[0];
    if ((int32_t)r->d[1] <= (int32_t)r->d[2]) {
        r->d[1] = r->d[2];
        r->d[7] &= ~4u;
    }
    wr32(m, r->a[6] - 0x1Cu, r->d[1]);
    /* 0x042284 btst.b #$7, d7; 0x042288 beq.w $42316 */
    if ((r->d[7] & 0x80u) != 0u) {
        /* 0x04228C..0x042298 */
        r->d[0] = rd32(m, r->a[6] - 0x1Cu) - r->d[2];
        if ((int32_t)r->d[0] <= (int32_t)0x00480000u) {
            /* 0x04229A bclr.b #$7, d7 */
            r->d[7] &= ~0x80u;
            if (rd16(m, r->a[6] - 0x40u) == 0u) {
                /* 0x0422A4..0x0422DC */
                push_long(m, r, 0x00042A54u);
                push_word(m, r, 0x000Au);
                push_long(m, r, 0x000422B2u);
                if (Kk_000C56(m, r) < 0)
                    return -1;
                r->a[7] += 6u;
                if (rd8(m, r->a[6] - 0x34u) == 0u) {
                    push_long(m, r, 0x00041EF2u);
                    push_word(m, r, 0x000Au);
                    push_long(m, r, 0x000422C8u);
                } else {
                    push_long(m, r, 0x00041EFCu);
                    push_word(m, r, 0x000Au);
                    push_long(m, r, 0x000422DAu);
                }
                if (Kk_000C56(m, r) < 0)
                    return -1;
                r->a[7] += 6u;
            } else {
                /* 0x0422DE..0x042314 */
                push_long(m, r, 0x00042AC2u);
                push_word(m, r, 0x000Au);
                push_long(m, r, 0x000422ECu);
                if (Kk_000C56(m, r) < 0)
                    return -1;
                r->a[7] += 6u;
                if (rd8(m, r->a[6] - 0x34u) == 0u) {
                    push_long(m, r, 0x00041F18u);
                    push_word(m, r, 0x000Au);
                    push_long(m, r, 0x00042302u);
                } else {
                    push_long(m, r, 0x00041F22u);
                    push_word(m, r, 0x000Au);
                    push_long(m, r, 0x00042314u);
                }
                if (Kk_000C56(m, r) < 0)
                    return -1;
                r->a[7] += 6u;
            }
        }
    }
    /* 0x042316..0x04231C move.w d7, -(a7); jsr $427b0(pc); move.w (a7)+, d7 */
    push_word(m, r, (uint16_t)r->d[7]);
    push_long(m, r, 0x0004231Cu);
    if (Kk_0427B0(m, r) < 0)
        return -1;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x04231E bne.w $421b0 */
    if ((uint16_t)r->d[7] != 0u)
        goto L_0421B0;
    /* 0x042322.. (no capture reaches it yet, not counted) */
    return -1;
}
