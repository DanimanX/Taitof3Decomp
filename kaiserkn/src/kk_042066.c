/* ROM 0x042066: run the fighter select/versus intro sequence. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sound_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0 || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x040E46: queue a palette upload (0x0027FA). While all 16 DMA slots are used the task waits one frame and tries again: it
 * leaves with r->pc = 0x000A86 and goes on at 0x040E54. Otherwise r->pc = the return address. */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    int free_slot = 0;
    for (uint32_t i = 0; i < 16u; i++)
        free_slot |= rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u;
    push_long(m, r, 0x00040E4Au);                                       /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (!free_slot) {                                                   /* 0x040E4A beq.b $40e58 */
        push_word(m, r, 1u);                                            /* 0x040E4C move.w #$1, -(a7) */
        push_long(m, r, 0x00040E54u);                                   /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                           /* 0x040E58 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_042066(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x042768u: goto L_042768;
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x00042172u:
            return Kk_042066(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x00042066u:
        goto L_042066;
    case 0x000420A0u:
        goto L_0420A0;
    case 0x000420D8u:                                                   /* the task of the other player (Kk_042018) joins here */
        goto L_0420D8;
    case 0x00042172u:
        goto L_042172;
    case 0x000421B8u:
        goto L_0421B8;
    case 0x000421BEu: goto L_0421BE;                                    /* the three returns of 0x042774 */
    case 0x00042360u: goto L_042360;
    case 0x0004272Au: goto L_04272A;
    case 0x0004235Au:
        goto L_04235A;
    case 0x000425C6u:
        goto L_0425C6;
    case 0x00042716u:
        goto L_042716;
    case 0x00042762u:
        goto L_042762;
    default:
        /* Other resume points (not counted: no other entry exists) */
        return -1;
    }

L_042066:
    /* 0x042066 tst.b $455b(a5); 0x04206A bne.w $42aa0 */
    if (rd8(m, a5 + 0x455Bu) != 0u) {
        r->pc = 0x00042AA0u;
        return Kk_042AA0(m, r);
    }
    /* 0x04206E tst.b $4559(a5); 0x042072 bpl.b $42086 */
    if ((int8_t)rd8(m, a5 + 0x4559u) < 0) {
        /* 0x042074 tst.b $4556(a5); 0x042078 beq.w $42a7e */
        if (rd8(m, a5 + 0x4556u) == 0u) {
            r->pc = 0x00042A7Eu;
            return Kk_042A7E(m, r);
        }
        /* 0x04207C cmpi.w #$9, $13a6(a5); 0x042082 bhi.w $42fb8 */
        if (rd16(m, a5 + 0x13A6u) > 9u) {
            r->pc = 0x00042FB8u;
            return Kk_042FB8(m, r);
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
    /* 0x0420A2 tst.b $139c(a5); 0x0420A6 beq.b $420ae; 0x0420A8 tst.b $13a1(a5) */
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
        /* 0x0420DE jsr $cfe.w */
        push_long(m, r, 0x000420E2u);
        r->pc = 0x00000CFEu;
        return 0;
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
    /* 0x042118 tst.b $455a(a5, d2.w); 0x04211E beq.b $42172; 0x042120 bmi.b $42172 */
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
            if (rd16(m, r->a[6] - 0x40u) == 0u) /* 0x04215C addi.w #$182, d0; 0x042160 bra $42166 */
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0182u));
            else
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0194u)); /* 0x042162 addi.w #$194, d0 */
            /* 0x042166 lsl.w #$4, d0; 0x042168 swap d0; 0x04216A move.w #$1f, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) << 4));
            r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
            r->d[0] = set_word(r->d[0], 0x001Fu);
            /* 0x04216E jsr $40e46(pc) */
            push_long(m, r, 0x00042172u);
            if (queue_040E46(m, r) < 0) return -1;
            if (r->pc == 0x000A86u) return 0;
        }
    }
L_042172:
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
    if (r->pc == 0x00000A86u) return 0;                                 /* no free DMA slot: it waits inside 0x040E46 */
L_0421BE:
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
                /* 0x04229E tst.w -$40(a6); 0x0422A2 bne.b $422de; 0x0422A4..0x0422DC */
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
    if (rd8(m, r->a[6] - 0x34u) == 0u) goto L_04232C;                   /* 0x042322 tst.b -$34(a6); 0x042326 beq $4232c */
    r->d[2] = 0x0000000Eu;                                              /* 0x042328 moveq #$e,d2 */
    goto L_042336;                                                      /* 0x04232A bra $42336 */
L_04232C:
    r->d[2] = 2u;                                                       /* 0x04232C moveq #$2,d2 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_042336;                  /* 0x04232E tst.w -$40(a6); 0x042332 beq $42336 */
    r->d[2] = 8u;                                                       /* 0x042334 moveq #$8,d2 */
L_042336:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x042336 move.w d2,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1280u)); /* 0x042338 addi.w #$1280,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04233C swap d0 */
    r->d[0] = set_word(r->d[0], 0x0005u);                               /* 0x04233E move.w #$5,d0 */
    r->d[1] = 0x10100020u;                                              /* 0x042342 move.l #$10100020,d1 */
    r->a[0] = 0x0003F06Cu + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u;   /* 0x042348 lea ($3f06c,d2.w*2),a0 */
    push_long(m, r, 0x00042352u); if (Kk_0028AA(m, r) < 0) return -1;   /* 0x04234E jsr $28aa.w */
L_042352:
    push_word(m, r, 0x0001u);                                           /* 0x042352 move.w #$1,-(a7) */
    push_long(m, r, 0x0004235Au); r->pc = 0x00000A86u; return 0;        /* 0x042356 jsr $a86.w */
L_04235A:
    r->a[7] += 2u;                                                      /* 0x04235A addq.l #2,a7 */
    push_long(m, r, 0x00042360u); if (Kk_042774(m, r) < 0) return -1;   /* 0x04235C jsr $42774(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_042360:
    if ((int8_t)rd8(m, r->a[6] - 0x33u) < 0) goto L_04236E;             /* 0x042360 tst.b -$33(a6); 0x042364 bmi $4236e */
    if (rd8(m, r->a[6] - 0x34u) != 0u) goto L_0424F0;                   /* 0x042366 tst.b -$34(a6); 0x04236A bne $424f0 */
L_04236E:
    wr8(m, r->a[6] - 0x3Bu, 0xFFu);                                     /* 0x04236E st -$3b(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x2Au));              /* 0x042372 move.w -$2a(a6),d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_04237E;                  /* 0x042376 bmi $4237e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x042378 subq.w #1,d0 */
    wr16(m, r->a[6] - 0x2Au, (uint16_t)r->d[0]);                        /* 0x04237A move.w d0,-$2a(a6) */
L_04237E:
    wr16(m, r->a[6] - 0x28u, (uint16_t)(rd16(m, r->a[6] - 0x28u) + 0x0001u)); /* 0x04237E addq.w #1,-$28(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x042382 move.w -$40(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x042386 andi.w #$1,d0 */
    if ((int8_t)rd8(m, r->a[6] - 0x33u) >= 0) goto L_042394;            /* 0x04238A tst.b -$33(a6); 0x04238E bpl $42394 */
    r->d[0] = r->d[0] ^ 0x00000001u;                                    /* 0x042390 bchg #0,d0 */
L_042394:
    if ((uint16_t)r->d[0] != 0u) goto L_0423A4;                         /* 0x042394 tst.w d0; 0x042396 bne $423a4 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x138Eu));            /* 0x042398 move.w $138e(a5),d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x04239C swap d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x138Au));            /* 0x04239E move.w $138a(a5),d6 */
    goto L_0423AE;                                                      /* 0x0423A2 bra $423ae */
L_0423A4:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x1390u));            /* 0x0423A4 move.w $1390(a5),d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x0423A8 swap d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x138Cu));            /* 0x0423AA move.w $138c(a5),d6 */
L_0423AE:
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] - 0x3Eu));              /* 0x0423AE move.w -$3e(a6),d4 */
    r->d[4] = set_word(r->d[4], rd16(m, 0x00042000u + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x0423B2 move.w ($42000,d4.w*2),d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 6));    /* 0x0423B8 lsl.w #6,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0020u)); /* 0x0423BA addi.w #$20,d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x0423BE swap d4 */
    r->d[4] = set_word(r->d[4], 0u);                                    /* 0x0423C0 clr.w d4 */
    r->d[5] = rd32(m, r->a[6] - 0x1Cu);                                 /* 0x0423C2 move.l -$1c(a6),d5 */
    r->d[5] = r->d[5] << 6;                                             /* 0x0423C6 lsl.l #6,d5 */
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_04246C;                 /* 0x0423C8 tst.b $4560(a5); 0x0423CC bne $4246c */
    r->d[0] = r->d[4];                                                  /* 0x0423D0 move.l d4,d0 */
    r->d[0] = r->d[0] - r->d[5];                                        /* 0x0423D2 sub.l d5,d0 */
    r->d[0] = r->d[0] + 0x097B425Cu;                                    /* 0x0423D4 addi.l #$97b425c,d0 */
    if (r->d[0] > 0x12F684B8u) goto L_04246C;                           /* 0x0423DA cmpi.l #$12f684b8,d0; 0x0423E0 bhi $4246c */
    if ((int16_t)rd16(m, r->a[6] - 0x2Au) < 0) goto L_042600;           /* 0x0423E4 tst.w -$2a(a6); 0x0423E8 bmi $42600 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[6];               /* 0x0423EC move.b d6,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[0]);   /* 0x0423EE not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x0423F0 andi.b #$3,d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_042414;                          /* 0x0423F4 bne $42414 */
    r->d[0] = r->d[6];                                                  /* 0x0423F6 move.l d6,d0 */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);                         /* 0x0423F8 ror.l #8,d0 */
    r->d[0] = ~r->d[0];                                                 /* 0x0423FA not.l d0 */
    r->d[0] = r->d[0] | r->d[6];                                        /* 0x0423FC or.l d6,d0 */
    r->d[0] = ~r->d[0];                                                 /* 0x0423FE not.l d0 */
    r->d[1] = r->d[0];                                                  /* 0x042400 move.l d0,d1 */
    r->d[1] = r->d[1] & 0x00070070u;                                    /* 0x042402 andi.l #$70070,d1 */
    if (r->d[1] != 0u) goto L_042600;                                   /* 0x042408 bne $42600 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0080u)); /* 0x04240C andi.w #$80,d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_042624;                         /* 0x042410 bne $42624 */
L_042414:
    r->d[0] = r->d[4];                                                  /* 0x042414 move.l d4,d0 */
    r->d[0] = r->d[0] - r->d[5];                                        /* 0x042416 sub.l d5,d0 */
    r->d[0] = r->d[0] + 0x01C71C70u;                                    /* 0x042418 addi.l #$1c71c70,d0 */
    if (r->d[0] > 0x038E38E0u) goto L_04246C;                           /* 0x04241E cmpi.l #$38e38e0,d0; 0x042424 bhi $4246c */
    if ((r->d[6] & 0x00000001u) != 0u) goto L_04243A;                   /* 0x042426 btst #0,d6; 0x04242A bne $4243a */
    wr16(m, r->a[6] - 0x3Eu, (uint16_t)(rd16(m, r->a[6] - 0x3Eu) - 0x0001u)); /* 0x04242C subq.w #1,-$3e(a6) */
    if ((int16_t)rd16(m, r->a[6] - 0x3Eu) >= 0) goto L_042450;          /* 0x042430 bpl $42450 */
    wr16(m, r->a[6] - 0x3Eu, 0x0008u);                                  /* 0x042432 move.w #$8,-$3e(a6) */
    goto L_042450;                                                      /* 0x042438 bra $42450 */
L_04243A:
    if ((r->d[6] & 0x00000002u) != 0u) goto L_04246C;                   /* 0x04243A btst #1,d6; 0x04243E bne $4246c */
    wr16(m, r->a[6] - 0x3Eu, (uint16_t)(rd16(m, r->a[6] - 0x3Eu) + 0x0001u)); /* 0x042440 addq.w #1,-$3e(a6) */
    if (rd16(m, r->a[6] - 0x3Eu) <= 0x0008u) goto L_042450;             /* 0x042444 cmpi.w #$8,-$3e(a6); 0x04244A bls $42450 */
    wr16(m, r->a[6] - 0x3Eu, 0u);                                       /* 0x04244C clr.w -$3e(a6) */
L_042450:
    wr8(m, r->a[6] - 0x3Cu, 0xFFu);                                     /* 0x042450 st -$3c(a6) */
    r->d[0] = set_word(r->d[0], 0x00BDu);                               /* 0x042454 move.w #$bd,d0 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_042462;                  /* 0x042458 tst.w -$40(a6); 0x04245C beq $42462 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x04245E addi.w #$f0,d0 */
L_042462:
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x042462 move.w d0,-(a7) */
    push_long(m, r, 0x0004246Au); if (sound_096D0A(m, r) < 0) return -1; /* 0x042464 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x04246A addq.l #2,a7 */
L_04246C:
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] - 0x3Eu));              /* 0x04246C move.w -$3e(a6),d4 */
    r->d[4] = set_word(r->d[4], rd16(m, 0x00042000u + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x042470 move.w ($42000,d4.w*2),d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 6));    /* 0x042476 lsl.w #6,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0020u)); /* 0x042478 addi.w #$20,d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x04247C swap d4 */
    r->d[4] = set_word(r->d[4], 0u);                                    /* 0x04247E clr.w d4 */
    r->d[5] = rd32(m, r->a[6] - 0x1Cu);                                 /* 0x042480 move.l -$1c(a6),d5 */
    r->d[5] = r->d[5] << 6;                                             /* 0x042484 lsl.l #6,d5 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[6];               /* 0x042486 move.b d6,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[1]);   /* 0x042488 not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x04248A andi.b #$3,d1 */
    if ((uint8_t)r->d[1] == 0u) goto L_0424AE;                          /* 0x04248E beq $424ae */
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_0424AE;                 /* 0x042490 tst.b $4560(a5); 0x042494 bne $424ae */
    r->d[0] = r->d[4];                                                  /* 0x042496 move.l d4,d0 */
    r->d[0] = r->d[0] - r->d[5];                                        /* 0x042498 sub.l d5,d0 */
    if (r->d[0] == 0u) goto L_0424D2;                                   /* 0x04249A beq $424d2 */
    if ((int32_t)r->d[0] >= 0) goto L_0424A6;                           /* 0x04249C bpl $424a6 */
    r->d[0] = 0xF8E38E3Cu;                                              /* 0x04249E move.l #$f8e38e3c,d0 */
    goto L_0424CE;                                                      /* 0x0424A4 bra $424ce */
L_0424A6:
    r->d[0] = 0x071C71C4u;                                              /* 0x0424A6 move.l #$71c71c4,d0 */
    goto L_0424CE;                                                      /* 0x0424AC bra $424ce */
L_0424AE:
    r->d[0] = r->d[4];                                                  /* 0x0424AE move.l d4,d0 */
    r->d[0] = r->d[0] - r->d[5];                                        /* 0x0424B0 sub.l d5,d0 */
    if ((int32_t)r->d[0] < (int32_t)0x071C71C4u) goto L_0424C0;         /* 0x0424B2 cmpi.l #$71c71c4,d0; 0x0424B8 blt $424c0 */
    r->d[0] = 0x071C71C4u;                                              /* 0x0424BA move.l #$71c71c4,d0 */
L_0424C0:
    if ((int32_t)r->d[0] > (int32_t)0xF8E38E3Cu) goto L_0424CE;         /* 0x0424C0 cmpi.l #$f8e38e3c,d0; 0x0424C6 bgt $424ce */
    r->d[0] = 0xF8E38E3Cu;                                              /* 0x0424C8 move.l #$f8e38e3c,d0 */
L_0424CE:
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);                        /* 0x0424CE asr.l #2,d0 */
    r->d[5] = r->d[5] + r->d[0];                                        /* 0x0424D0 add.l d0,d5 */
L_0424D2:
    r->d[5] = r->d[5] >> 6;                                             /* 0x0424D2 lsr.l #6,d5 */
    wr32(m, r->a[6] - 0x1Cu, r->d[5]);                                  /* 0x0424D4 move.l d5,-$1c(a6) */
L_0424D8:
    push_long(m, r, 0x000424DCu); if (Kk_0427B0(m, r) < 0) return -1;   /* 0x0424D8 jsr $427b0(pc) */
    push_long(m, r, 0x000424E0u); if (Kk_042974(m, r) < 0) return -1;   /* 0x0424DC jsr $42974(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x0424E0 move.w -$40(a6),d0 */
    wr16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u, rd16(m, r->a[6] - 0x3Eu)); /* 0x0424E4 move.w -$3e(a6),($454c,a5,d0.w*2) */
    goto L_042352;                                                      /* 0x0424EC bra $42352 */
L_0424F0:
    wr8(m, r->a[6] - 0x3Bu, 0u);                                        /* 0x0424F0 sf -$3b(a6) */
    if ((int8_t)rd8(m, r->a[6] - 0x2Bu) < 0) goto L_042500;             /* 0x0424F4 tst.b -$2b(a6); 0x0424F8 bmi $42500 */
    wr8(m, r->a[6] - 0x2Bu, (uint8_t)(rd8(m, r->a[6] - 0x2Bu) - 0x01u)); /* 0x0424FA subq.b #1,-$2b(a6) */
    goto L_0424D8;                                                      /* 0x0424FE bra $424d8 */
L_042500:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13A6u));            /* 0x042500 move.w $13a6(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x456Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042504 move.w ($456c,a5,d0.w*2),d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x0003F32Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04250A move.w ($3f32c,d0.w*2),d6 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x00042000u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x042510 move.w ($42000,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0800u)); /* 0x042516 subi.w #$800,d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x04251A swap d5 */
    r->d[5] = set_word(r->d[5], 0u);                                    /* 0x04251C clr.w d5 */
    if ((uint16_t)r->d[6] != rd16(m, r->a[6] - 0x3Eu)) goto L_042558;   /* 0x04251E cmp.w -$3e(a6),d6; 0x042522 bne $42558 */
    if (r->d[5] != rd32(m, r->a[6] - 0x1Cu)) goto L_042558;             /* 0x042524 cmp.l -$1c(a6),d5; 0x042528 bne $42558 */
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_042558;                 /* 0x04252A tst.b $4560(a5); 0x04252E bne $42558 */
    if (rd8(m, r->a[6] - 0x2Cu) != 0x0Bu) goto L_042550;                /* 0x042530 cmpi.b #$b,-$2c(a6); 0x042536 bne $42550 */
    r->d[0] = set_word(r->d[0], 0x00BDu);                               /* 0x042538 move.w #$bd,d0 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_042546;                  /* 0x04253C tst.w -$40(a6); 0x042540 beq $42546 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x042542 addi.w #$f0,d0 */
L_042546:
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x042546 move.w d0,-(a7) */
    push_long(m, r, 0x0004254Eu); if (sound_096D0A(m, r) < 0) return -1; /* 0x042548 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x04254E addq.l #2,a7 */
L_042550:
    wr8(m, r->a[6] - 0x2Cu, (uint8_t)(rd8(m, r->a[6] - 0x2Cu) - 0x01u)); /* 0x042550 subq.b #1,-$2c(a6) */
    if ((int8_t)rd8(m, r->a[6] - 0x2Cu) < 0) goto L_042600;             /* 0x042554 bmi $42600 */
L_042558:
    r->d[0] = r->d[5];                                                  /* 0x042558 move.l d5,d0 */
    r->d[0] = r->d[0] - 0x00010000u;                                    /* 0x04255A subi.l #$10000,d0 */
    r->d[1] = rd32(m, r->a[6] - 0x1Cu);                                 /* 0x042560 move.l -$1c(a6),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x042564 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x042566 asr.l #4,d0 */
    if ((int32_t)r->d[0] >= (int32_t)0xFFE40000u) goto L_042596;        /* 0x042568 cmpi.l #$ffe40000,d0; 0x04256E bge $42596 */
    r->d[0] = 0xFFC40000u;                                              /* 0x042570 move.l #$ffc40000,d0 */
    r->d[2] = rd32(m, r->a[6] - 0x30u);                                 /* 0x042576 move.l -$30(a6),d2 */
    r->d[0] = r->d[0] - r->d[2];                                        /* 0x04257A sub.l d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                        /* 0x04257C asr.l #5,d0 */
    r->d[2] = r->d[2] + r->d[0];                                        /* 0x04257E add.l d0,d2 */
    r->d[0] = r->d[2];                                                  /* 0x042580 move.l d2,d0 */
    if ((int32_t)r->d[0] >= (int32_t)0xFFE40000u) goto L_042590;        /* 0x042582 cmpi.l #$ffe40000,d0; 0x042588 bge $42590 */
    r->d[0] = 0xFFE40000u;                                              /* 0x04258A move.l #$ffe40000,d0 */
L_042590:
    wr32(m, r->a[6] - 0x30u, r->d[0]);                                  /* 0x042590 move.l d0,-$30(a6) */
    goto L_0425A4;                                                      /* 0x042594 bra $425a4 */
L_042596:
    if ((int32_t)r->d[0] <= (int32_t)0xFFFBBBBCu) goto L_0425A4;        /* 0x042596 cmpi.l #$fffbbbbc,d0; 0x04259C ble $425a4 */
    r->d[0] = 0xFFFBBBBCu;                                              /* 0x04259E move.l #$fffbbbbc,d0 */
L_0425A4:
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x0425A4 add.l d0,d1 */
    if ((int32_t)r->d[1] >= (int32_t)r->d[5]) goto L_0425AC;            /* 0x0425A6 cmp.l d5,d1; 0x0425A8 bge $425ac */
    r->d[1] = r->d[5];                                                  /* 0x0425AA move.l d5,d1 */
L_0425AC:
    wr32(m, r->a[6] - 0x1Cu, r->d[1]);                                  /* 0x0425AC move.l d1,-$1c(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x1Cu));              /* 0x0425B0 move.w -$1c(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x03FFu)); /* 0x0425B4 andi.w #$3ff,d0 */
    r->d[1] = 8u;                                                       /* 0x0425B8 moveq #$8,d1 */
    r->a[0] = 0x00042012u;                                              /* 0x0425BA lea $42012(pc),a0 */
L_0425BE:
    r->a[0] -= 2u;                                                      /* 0x0425BE cmp.w -(a0),d0 */
    if ((uint16_t)r->d[0] >= rd16(m, r->a[0])) goto L_0425C8;           /* 0x0425C0 bcc $425c8 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x0425C2 dbra d1,$425be */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0425BE;                    /* dbra taken */
L_0425C6:
    r->d[1] = 0u;                                                       /* 0x0425C6 moveq #$0,d1 (table entry 0 is 0, so the loop always leaves by the bcc) */
L_0425C8:
    wr16(m, r->a[6] - 0x3Eu, (uint16_t)r->d[1]);                        /* 0x0425C8 move.w d1,-$3e(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x32u));              /* 0x0425CC move.w -$32(a6),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] - 0x3Eu));              /* 0x0425D0 move.w -$3e(a6),d1 */
    wr16(m, r->a[6] - 0x32u, (uint16_t)r->d[1]);                        /* 0x0425D4 move.w d1,-$32(a6) */
    wr8(m, r->a[6] - 0x3Cu, 0u);                                        /* 0x0425D8 sf -$3c(a6) */
    if ((uint16_t)r->d[1] == (uint16_t)r->d[0]) goto L_0425FC;          /* 0x0425DC cmp.w d0,d1; 0x0425DE beq $425fc */
    wr8(m, r->a[6] - 0x3Cu, 0xFFu);                                     /* 0x0425E0 st -$3c(a6) */
    r->d[0] = set_word(r->d[0], 0x00BDu);                               /* 0x0425E4 move.w #$bd,d0 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_0425F2;                  /* 0x0425E8 tst.w -$40(a6); 0x0425EC beq $425f2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x0425EE addi.w #$f0,d0 */
L_0425F2:
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x0425F2 move.w d0,-(a7) */
    push_long(m, r, 0x000425FAu); if (sound_096D0A(m, r) < 0) return -1; /* 0x0425F4 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x0425FA addq.l #2,a7 */
L_0425FC:
    goto L_0424D8;                                                      /* 0x0425FC bra $424d8 */
L_042600:
    r->a[0] = r->a[5] + 0x455Au;                                        /* 0x042600 lea $455a(a5),a0 */
    r->a[1] = r->a[5] + 0x455Bu;                                        /* 0x042604 lea $455b(a5),a1 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_042610;                  /* 0x042608 tst.w -$40(a6); 0x04260C beq $42610 */
    { uint32_t v = r->a[0]; r->a[0] = r->a[1]; r->a[1] = v; }           /* 0x04260E exg a0,a1 */
L_042610:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[1]);                /* 0x042610 move.b (a1),d1 */
    if ((uint8_t)r->d[1] == 0u) goto L_04264C;                          /* 0x042612 beq $4264c */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu));            /* 0x042614 move.w $454c(a5),d0 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[5] + 0x454Eu)) goto L_04264C; /* 0x042618 cmp.w $454e(a5),d0; 0x04261C bne $4264c */
    if ((int8_t)(uint8_t)r->d[1] >= 0) goto L_042652;                   /* 0x04261E tst.b d1; 0x042620 bpl $42652 */
    goto L_04264C;                                                      /* 0x042622 bra $4264c */
L_042624:
    if ((int8_t)rd8(m, r->a[6] - 0x33u) < 0) goto L_042600;             /* 0x042624 tst.b -$33(a6); 0x042628 bmi $42600 */
    r->a[0] = r->a[5] + 0x455Au;                                        /* 0x04262A lea $455a(a5),a0 */
    r->a[1] = r->a[5] + 0x455Bu;                                        /* 0x04262E lea $455b(a5),a1 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_04263A;                  /* 0x042632 tst.w -$40(a6); 0x042636 beq $4263a */
    { uint32_t v = r->a[0]; r->a[0] = r->a[1]; r->a[1] = v; }           /* 0x042638 exg a0,a1 */
L_04263A:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[1]);                /* 0x04263A move.b (a1),d1 */
    if ((uint8_t)r->d[1] == 0u) goto L_042652;                          /* 0x04263C beq $42652 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu));            /* 0x04263E move.w $454c(a5),d0 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[5] + 0x454Eu)) goto L_042652; /* 0x042642 cmp.w $454e(a5),d0; 0x042646 bne $42652 */
    if ((int8_t)(uint8_t)r->d[1] >= 0) goto L_042652;                   /* 0x042648 tst.b d1; 0x04264A bpl $42652 */
L_04264C:
    wr8(m, r->a[0], 0x01u);                                             /* 0x04264C move.b #$1,(a0) */
    goto L_042654;                                                      /* 0x042650 bra $42654 */
L_042652:
    wr8(m, r->a[0], 0xFFu);                                             /* 0x042652 st (a0) */
L_042654:
    if ((int8_t)rd8(m, r->a[6] - 0x33u) >= 0) goto L_04266C;            /* 0x042654 tst.b -$33(a6); 0x042658 bpl $4266c */
    wr8(m, r->a[5] + 0x4557u, 0u);                                      /* 0x04265A sf $4557(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x04265E move.w -$40(a6),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042662 move.w ($454c,a5,d0.w*2),d0 */
    push_long(m, r, 0x0004266Cu); if (Kk_04331C(m, r) < 0) return -1;   /* 0x042668 jsr $4331c(pc) */
L_04266C:
    if (rd8(m, r->a[6] - 0x34u) == 0u) goto L_042676;                   /* 0x04266C tst.b -$34(a6); 0x042670 beq $42676 */
    wr8(m, r->a[5] + 0x4556u, 0u);                                      /* 0x042672 sf $4556(a5) */
L_042676:
    if (rd8(m, r->a[6] - 0x34u) != 0u) goto L_04269A;                   /* 0x042676 tst.b -$34(a6); 0x04267A bne $4269a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x04267C move.w -$40(a6),d0 */
    wr16(m, r->a[5] + 0x4550u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u, rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042680 move.w ($454c,a5,d0.w*2),($4550,a5,d0.w*2) */
    if (rd16(m, r->a[6] - 0x40u) != 0u) goto L_042696;                  /* 0x04268A tst.w -$40(a6); 0x04268E bne $42696 */
    wr8(m, r->a[5] + 0x139Fu, 0u);                                      /* 0x042690 sf $139f(a5) */
    goto L_04269A;                                                      /* 0x042694 bra $4269a */
L_042696:
    wr8(m, r->a[5] + 0x13A1u, 0u);                                      /* 0x042696 sf $13a1(a5) */
L_04269A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x04269A move.w -$40(a6),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04269E move.w ($454c,a5,d0.w*2),d0 */
    wr16(m, r->a[5] + 0x45ACu, rd16(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u))); /* 0x0426A4 move.w ([$3f1ac,d0.w*4],$0),$45ac(a5) */
    r->d[1] = 1u;                                                       /* 0x0426AC moveq #$1,d1 */
    if (rd8(m, r->a[6] - 0x34u) == 0u) goto L_0426B6;                   /* 0x0426AE tst.b -$34(a6); 0x0426B2 beq $426b6 */
    r->d[1] = 0xFFFFFFFFu;                                              /* 0x0426B4 moveq #$ff,d1 */
L_0426B6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x0426B6 move.w -$40(a6),d0 */
    wr8(m, r->a[5] + 0x4558u + (uint32_t)(int32_t)(int16_t)r->d[0], (uint8_t)r->d[1]); /* 0x0426BA move.b d1,($4558,a5,d0.w) */
    r->d[0] = set_word(r->d[0], 0x00BEu);                               /* 0x0426C0 move.w #$be,d0 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_0426CE;                  /* 0x0426C4 tst.w -$40(a6); 0x0426C8 beq $426ce */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x0426CA addi.w #$f0,d0 */
L_0426CE:
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x0426CE move.w d0,-(a7) */
    push_long(m, r, 0x000426D6u); if (sound_096D0A(m, r) < 0) return -1; /* 0x0426D0 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x0426D6 addq.l #2,a7 */
    if (rd8(m, r->a[6] - 0x34u) != 0u) goto L_042700;                   /* 0x0426D8 tst.b -$34(a6); 0x0426DC bne $42700 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] - 0x40u));              /* 0x0426DE move.w -$40(a6),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u)); /* 0x0426E2 move.w ($454c,a5,d1.w*2),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u))); /* 0x0426E8 move.w ([$3f1ac,d0.w*4],$0),d0 */
    r->a[0] = 0x0003F344u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;   /* 0x0426EE lea ($3f344,d0.w*4),a0 */
    push_long(m, r, r->a[0]);                                           /* 0x0426F4 move.l a0,-(a7) */
    { uint8_t v = (uint8_t)r->d[1];  r->a[7] -= 2u; wr8(m, r->a[7], v); } /* 0x0426F6 move.b d1,-(a7) */
    push_long(m, r, 0x000426FEu); if (Kk_0975C2(m, r) < 0) return -1;   /* 0x0426F8 jsr $975c2.l */
    r->a[7] += 6u;                                                      /* 0x0426FE addq.l #6,a7 */
L_042700:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x042700 move.w -$40(a6),d0 */
    wr8(m, r->a[5] + 0x455Cu + (uint32_t)(int32_t)(int16_t)r->d[0], 0xFFu); /* 0x042704 st ($455c,a5,d0.w) */
    push_long(m, r, 0x0004270Eu); if (Kk_0427B0(m, r) < 0) return -1;   /* 0x04270A jsr $427b0(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x04270E move.w #$1,-(a7) */
    push_long(m, r, 0x00042716u); r->pc = 0x00000A86u; return 0;        /* 0x042712 jsr $a86.w */
L_042716:
    r->a[7] += 2u;                                                      /* 0x042716 addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x042718 move.w -$40(a6),d0 */
    wr8(m, r->a[5] + 0x455Cu + (uint32_t)(int32_t)(int16_t)r->d[0], 0u); /* 0x04271C sf ($455c,a5,d0.w) */
    wr8(m, r->a[6] - 0x3Cu, 0xFFu);                                     /* 0x042722 st -$3c(a6) */
    push_long(m, r, 0x0004272Au); if (Kk_042774(m, r) < 0) return -1;   /* 0x042726 jsr $42774(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_04272A:
    wr8(m, r->a[6] - 0x3Bu, 0xFFu);                                     /* 0x04272A st -$3b(a6) */
L_04272E:
    wr32(m, r->a[6] - 0x10u, rd32(m, r->a[6] - 0x10u) - 0x00000800u);   /* 0x04272E subi.l #$800,-$10(a6) */
    wr32(m, r->a[6] - 0x8u, rd32(m, r->a[6] - 0x8u) - 0x00000800u);     /* 0x042736 subi.l #$800,-$8(a6) */
    wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + 0x00110000u);   /* 0x04273E addi.l #$110000,-$1c(a6) */
    wr32(m, r->a[6] - 0x18u, rd32(m, r->a[6] - 0x18u) - 0x000C0000u);   /* 0x042746 subi.l #$c0000,-$18(a6) */
    wr32(m, r->a[6] - 0x14u, rd32(m, r->a[6] - 0x14u) + 0x00040000u);   /* 0x04274E addi.l #$40000,-$14(a6) */
    push_long(m, r, 0x0004275Au); if (Kk_0427B0(m, r) < 0) return -1;   /* 0x042756 jsr $427b0(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x04275A move.w #$1,-(a7) */
    push_long(m, r, 0x00042762u); r->pc = 0x00000A86u; return 0;        /* 0x04275E jsr $a86.w */
L_042762:
    r->a[7] += 2u;                                                      /* 0x042762 addq.l #2,a7 */
    r->pc = 0x042774u;
    push_long(m, r, 0x00042768u); if (Kk_042774(m, r) < 0) return -1;   /* 0x042764 jsr $42774(pc) */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x042768 */
L_042768:
    if ((int16_t)rd16(m, r->a[6] - 0x18u) > -448) goto L_04272E;        /* 0x042768 cmpi.w #$fe40,-$18(a6); 0x04276E bgt $4272e */
    push_long(m, r, 0x00042774u); r->pc = 0x00000CFEu; return 0;        /* 0x042770 jsr $cfe.w */
}
