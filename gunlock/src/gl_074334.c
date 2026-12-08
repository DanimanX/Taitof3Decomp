/* ROM 0x074334: initialise the 22-slot part list at A4+0x70 for the object at
 * A4 (a "hull" made of 22 12-byte pieces), seeding each piece with the
 * orientation byte A4+0x38 and the position A4+8/0xC, then run its per-frame
 * state machine (state pointer A4+4, timer A4+0x34, sub-state A4+0x48) and the
 * shared tail at 0x74458..: chase the target angle, clamp the distance
 * A4+0x4A, integrate A4+0x60/0x64 into the position and emit the 22 pieces
 * through 0x0258D8, ending with the 0x0100 sprite-list command 0x02947A.
 *
 * Entry points inside this routine: 0x74334 (init), 0x743B2 (state) and the
 * A4+0x48 dispatch into 0x74458 / 0x74466 / 0x744B8 (the body of 0x074458,
 * which shares this tail). */
#include "gl_auto.h"

/* 0x048FA0: pick the two direction longs for orientation D0.b over the 8-way
 * index D1.b (D1 is scaled to the 40-byte row of the table at 0x049078).
 * Returns the pair in D0/D1, A0 = table entry. */
static int s048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, sel;
    uint32_t base;
    int32_t k;

    /* 0x048FA0 move.w d1,d2 ; 0x048FA2 lsl.w #2,d1 ; 0x048FA4 add.w d2,d1 */
    d1w = (uint16_t)((uint16_t)((uint16_t)r->d[1] << 2) + (uint16_t)r->d[1]);
    /* 0x048FA6 lsl.w #$3,d1  (row stride 40) */
    d1w = (uint16_t)(d1w << 3);
    /* 0x048FA8 addq.b #$4,d0 ; 0x048FAA andi.w #$f8,d0 */
    d0w = (uint16_t)((uint8_t)((uint8_t)r->d[0] + 4u)) & 0x00F8u;
    /* 0x048FAE move.w d0,d2 ; 0x048FB0 lsr.w #$5,d2 ; 0x048FB2 jmp ([$48fb8,pc,d2*4]) */
    sel = (uint16_t)(d0w >> 5);
    base = 0x00049078u;

    switch (sel) {
    case 0:                                        /* 0x048FD8 */
        d0w = (uint16_t)(d0w + d1w);
        k = (int32_t)(int16_t)d0w;
        r->a[0] = base + (uint32_t)k;
        r->d[0] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[1] = rd32(m, r->a[0]);
        break;
    case 1:                                        /* 0x048FE6 */
        d0w = (uint16_t)((uint8_t)(0u - (uint8_t)r->d[0]));
        d0w = (uint16_t)((uint8_t)((uint8_t)d0w + 0x40u));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[0] = rd32(m, r->a[0]);
        break;
    case 2:                                        /* 0x048FFA */
        d0w = (uint16_t)((uint8_t)((uint8_t)r->d[0] - 0x40u));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[0] = 0u - rd32(m, r->a[0]);
        break;
    case 3:                                        /* 0x04900E */
        d0w = (uint16_t)((uint8_t)(0u - (uint8_t)r->d[0]));
        d0w = (uint16_t)((uint8_t)((uint8_t)d0w + 0x80u));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[1] = rd32(m, r->a[0]);
        r->d[0] = 0u - r->d[0];
        break;
    case 4:                                        /* 0x049024 */
        d0w = (uint16_t)((uint8_t)((uint8_t)r->d[0] - 0x80u));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[1] = rd32(m, r->a[0]);
        r->d[0] = 0u - r->d[0];
        r->d[1] = 0u - r->d[1];
        break;
    case 5:                                        /* 0x04903A */
        d0w = (uint16_t)((uint8_t)(0u - (uint8_t)r->d[0]));
        d0w = (uint16_t)((uint8_t)((uint8_t)d0w + 0xC0u));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[0] = rd32(m, r->a[0]);
        r->d[0] = 0u - r->d[0];
        r->d[1] = 0u - r->d[1];
        break;
    case 6:                                        /* 0x049052 */
        d0w = (uint16_t)((uint8_t)((uint8_t)r->d[0] - 0xC0u));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[0] = rd32(m, r->a[0]);
        r->d[1] = 0u - r->d[1];
        break;
    default:                                       /* 0x049066 */
        d0w = (uint16_t)((uint8_t)(0u - (uint8_t)r->d[0]));
        d0w = (uint16_t)(d0w + d1w);
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->d[1] = rd32(m, r->a[0]);
        r->d[1] = 0u - r->d[1];
        break;
    }
    (void)k;
    r->a[7] += 4u;                                 /* rts */
    return 0;
}

/* 0x04B638 leaves D2.b = D0.b and D3.w = D1.w (byte/word moves that keep the
 * upper bits). The accepted gl_04B638.c zeroes those upper bits, so the call is
 * wrapped here to restore the ROM's move.b / move.w semantics. */
static int s04B638(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t d2 = r->d[2], d3 = r->d[3];

    push_long(m, r, ret);
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[2] = (d2 & 0xFFFFFF00u) | (r->d[2] & 0x000000FFu);
    r->d[3] = (d3 & 0xFFFF0000u) | (r->d[3] & 0x0000FFFFu);
    return 0;
}

int Gl_074334(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];
    uint32_t sd0, sd1;
    uint16_t d7, w;
    int16_t idx;

    /* 0x074334 tst.b -$34ef(a5) ; 0x074338 beq.w $74410 */
    if (rd8(m, a5 - 0x34EFu) == 0u)
        goto L74410;

    /* 0x07433C move.l #$743b2,$4(a4) ; 0x074344 move.w #$16,$34(a4) */
    wr32(m, a4 + 0x0004u, 0x000743B2u);
    wr16(m, a4 + 0x0034u, 0x0016u);
    /* 0x07434A tst.b $43(a4) ; 0x07434E beq.b $74358 */
    if (rd8(m, a4 + 0x0043u) != 0u) {
        wr16(m, a4 + 0x004Au, 0x0080u);            /* 0x074350 */
    } else {
        wr8(m, a4 + 0x0046u, rd8(m, a4 + 0x0040u)); /* 0x074358 */
        wr16(m, a4 + 0x0048u, 0x0001u);            /* 0x07435E */
        wr16(m, a4 + 0x004Au, 0x0680u);            /* 0x074364 */
    }

    /* 0x07436A move.b $38(a4),d0 ; 0x07436E move.w #$8,d1 ; 0x074372 jsr $48fa0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0008u;
    push_long(m, r, 0x074378u);
    if (s048FA0(m, r) < 0)
        return -1;

    /* 0x074378 movem.l $8(a4),d2-d3 ; 0x07437E movem.l d2-d3,$28(a4) */
    r->d[2] = rd32(m, a4 + 0x0008u);
    r->d[3] = rd32(m, a4 + 0x000Cu);
    wr32(m, a4 + 0x0028u, r->d[2]);
    wr32(m, a4 + 0x002Cu, r->d[3]);
    /* 0x074384 add.l d2,d0 ; 0x074386 add.l d3,d1 */
    r->d[0] = r->d[0] + r->d[2];
    r->d[1] = r->d[1] + r->d[3];
    /* 0x074388 moveq #$0,d2 ; 0x07438A move.w $38(a4),d2 */
    r->d[2] = rd16(m, a4 + 0x0038u);
    /* 0x07438E moveq #$15,d7 ; 0x074390 lea.l $70(a4),a3 */
    d7 = 0x0015u;
    a3 = a4 + 0x0070u;
    for (;;) {                                     /* 0x074394..0x07439A */
        wr32(m, a3, r->d[2]);
        a3 += 4u;
        wr32(m, a3, r->d[0]);
        a3 += 4u;
        wr32(m, a3, r->d[1]);
        a3 += 4u;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }

    /* 0x07439E move.b $38(a4),d0 ; 0x0743A2 move.w $4a(a4),d1 ; 0x0743A6 jsr $4b638 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    if (s04B638(m, r, 0x0743ACu) < 0)
        return -1;
    /* 0x0743AC movem.l d0-d1,$60(a4) */
    wr32(m, a4 + 0x0060u, r->d[0]);
    wr32(m, a4 + 0x0064u, r->d[1]);

    /* entry 0x0743B2 (re-arm target in A4+4) falls through here */
    /* 0x0743B2 tst.w -$5ce4(a5) ; 0x0743B6 bne.b $74410 */
    if (rd16(m, a5 - 0x5CE4u) != 0u)
        goto L74410;
    /* 0x0743B8 sf.b $36(a4) ; 0x0743BC moveq #$15,d7 ; 0x0743BE lea.l $70(a4),a3 */
    wr8(m, a4 + 0x0036u, 0u);
    d7 = 0x0015u;
    a3 = a4 + 0x0070u;
    /* 0x0743C2 tst.w $34(a4) ; 0x0743C6 bmi.b $743fe */
    if ((int16_t)rd16(m, a4 + 0x0034u) < 0)
        goto L743FE;
    /* 0x0743C8 subq.w #$1,$34(a4) ; 0x0743CC bmi.b $743fe */
    wr16(m, a4 + 0x0034u, (uint16_t)(rd16(m, a4 + 0x0034u) - 1u));
    if ((rd16(m, a4 + 0x0034u) & 0x8000u) != 0u)
        goto L743FE;

    /* 0x0743CE movem.l $28(a4),d0-d1 */
    r->d[0] = rd32(m, a4 + 0x0028u);
    r->d[1] = rd32(m, a4 + 0x002Cu);
    /* 0x0743D4 move.w #$c,d3 ; 0x0743D8 move.w $34(a4),d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x0034u);
    /* 0x0743DC move.w $2be(a16,d5.w*2),d5  (word table at 0x07469C) */
    w = rd16(m, 0x07469Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5] * 2u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    /* 0x0743E2 lea.l $c0598.l,a0 ; 0x0743E8 cmpi.w #$6,$34(a4) ; 0x0743EE bls */
    r->a[0] = 0x000C0598u;
    if (rd16(m, a4 + 0x0034u) > 0x0006u)
        r->a[0] = 0x000C0BB4u;                     /* 0x0743F0 */
    /* 0x0743F6 jsr $2d184.l ; 0x0743FC bra.b $74414 */
    push_long(m, r, 0x0743FCu);
    if (Gl_02D184(m, r) < 0)
        return -1;
    goto L74414;

L743FE:
    /* 0x0743FE st.b $36(a4) */
    wr8(m, a4 + 0x0036u, 0xFFu);
    for (;;) {                                     /* 0x074402..0x07440C */
        if (rd16(m, a3) != 0u)
            goto L74414;
        a3 += 0x0Cu;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }

L74410:
    /* 0x074410 clr.w (a4) ; 0x074412 rts */
    wr16(m, a4, 0u);
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;

L74414:
    /* 0x074414 cmpi.l #$ffff0000,$8(a4) ; blt.w $74512 */
    if ((int32_t)rd32(m, a4 + 0x0008u) < (int32_t)0xFFFF0000u)
        goto L74512;
    /* 0x074420 cmpi.l #$10000,$8(a4) ; bgt.w $74512 */
    if ((int32_t)rd32(m, a4 + 0x0008u) > (int32_t)0x00010000u)
        goto L74512;
    /* 0x07442C cmpi.l #$ffff5000,$c(a4) ; blt.w $74512 */
    if ((int32_t)rd32(m, a4 + 0x000Cu) < (int32_t)0xFFFF5000u)
        goto L74512;
    /* 0x074438 tst.b $43(a4) ; 0x07443C bne.w $744cc */
    if (rd8(m, a4 + 0x0043u) != 0u)
        goto L744CC;
    /* 0x074440 move.w $48(a4),d0 ; 0x074444 subq.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0048u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 1u);
    /* 0x074446 jmp ([$7444c,pc,d0.w*4]) */
    idx = (int16_t)(uint16_t)r->d[0];
    if (idx == 0)
        goto L74458;
    if (idx == 1)
        goto L74466;
    if (idx == 2)
        goto L744B8;
    return -1;

L74458:
    /* 0x074458 subq.b #$1,$46(a4) ; 0x07445C bpl.w $74504 */
    wr8(m, a4 + 0x0046u, (uint8_t)(rd8(m, a4 + 0x0046u) - 1u));
    if ((rd8(m, a4 + 0x0046u) & 0x80u) == 0u)
        goto L74504;
    /* 0x074460 move.w #$2,$48(a4) */
    wr16(m, a4 + 0x0048u, 0x0002u);

L74466:
    /* 0x074466 move.b $42(a4),d2 ; 0x07446A move.b d2,d0 ;
     * 0x07446C sub.b $38(a4),d0 ; 0x074470 addi.b #$18,d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0042u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[2] - rd8(m, a4 + 0x0038u) + 0x18u);
    /* 0x074474 cmpi.b #$30,d0 ; 0x074478 bls.b $744b2 */
    if ((uint8_t)r->d[0] <= 0x30u)
        goto L744B2;

    /* 0x07447A move.b $38(a4),d0 ; 0x07447E move.b $41(a4),d1 ; jsr $4b70c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x0041u);
    push_long(m, r, 0x074488u);
    if (Gl_04B70C(m, r) < 0)
        return -1;
    /* 0x074488 move.b d0,$38(a4) */
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);
    /* 0x07448C subi.w #$48,$4a(a4) ; 0x074492 cmpi.w #$1e0 ; 0x074498 bcc */
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) - 0x0048u));
    if (rd16(m, a4 + 0x004Au) < 0x01E0u)
        wr16(m, a4 + 0x004Au, 0x01E0u);            /* 0x07449A */
    /* 0x0744A0 move.w $4a(a4),d1 ; 0x0744A4 jsr $4b638 ; 0x0744AA movem.l d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    if (s04B638(m, r, 0x0744AAu) < 0)
        return -1;
    wr32(m, a4 + 0x0060u, r->d[0]);
    wr32(m, a4 + 0x0064u, r->d[1]);
    goto L74504;                                   /* 0x0744B0 bra.b $74504 */

L744B2:
    /* 0x0744B2 move.w #$3,$48(a4) */
    wr16(m, a4 + 0x0048u, 0x0003u);

L744B8:
    /* 0x0744B8 move.b $38(a4),d0 ; 0x0744BC moveq #$1,d1 ; 0x0744BE move.b $42(a4),d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = 1u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0042u);
    /* 0x0744C2 jsr $4b70c ; 0x0744C8 move.b d0,$38(a4) */
    push_long(m, r, 0x0744C8u);
    if (Gl_04B70C(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);

L744CC:
    /* 0x0744CC addi.w #$4a,$4a(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + 0x004Au));
    /* 0x0744D2 move.w -$5cf0(a5),d1 ; 0x0744D6 add.w d1,$4a(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);
    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[1]));
    /* 0x0744DA lsl.w #$3,d1 ; 0x0744DC move.l d1,d2 ; 0x0744DE add.l d1,d1 ;
     * 0x0744E0 add.l d2,d1 ; 0x0744E2 addi.w #$660,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] << 3);
    r->d[2] = r->d[1];
    r->d[1] = r->d[1] + r->d[1];
    r->d[1] = r->d[1] + r->d[2];
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x0660u);
    /* 0x0744E6 cmp.w $4a(a4),d1 ; 0x0744EA bcc.b $744f0 ; 0x0744EC move.w d1,$4a(a4) */
    if ((uint16_t)r->d[1] < rd16(m, a4 + 0x004Au))
        wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);
    /* 0x0744F0 move.b $38(a4),d0 ; 0x0744F4 move.w $4a(a4),d1 ; jsr $4b638 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    if (s04B638(m, r, 0x0744FEu) < 0)
        return -1;
    /* 0x0744FE movem.l d0-d1,$60(a4) */
    wr32(m, a4 + 0x0060u, r->d[0]);
    wr32(m, a4 + 0x0064u, r->d[1]);

L74504:
    /* 0x074504 movem.l $60(a4),d0-d1 ; 0x07450A add.l d0,$8(a4) ; 0x07450E add.l d1,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x0060u);
    r->d[1] = rd32(m, a4 + 0x0064u);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[1]);

L74512:
    /* 0x074512 movem.l $8(a4),d0-d1 ; 0x074518 move.b $38(a4),d2 ;
     * 0x07451C movem.l d0-d2,$18(a4) */
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    wr32(m, a4 + 0x0018u, r->d[0]);
    wr32(m, a4 + 0x001Cu, r->d[1]);
    wr32(m, a4 + 0x0020u, r->d[2]);

    for (;;) {                                     /* 0x074522 */
        /* 0x074522 tst.w (a3) ; 0x074524 bne.b $74536 */
        if (rd16(m, a3) == 0u) {
            /* 0x074526 tst.b $36(a4) ; 0x07452A bne.w $7456a */
            if (rd8(m, a4 + 0x0036u) != 0u)
                goto L7456A;
            /* 0x07452E st.b $36(a4) ; 0x074532 move.w #$ffff,(a3) */
            wr8(m, a4 + 0x0036u, 0xFFu);
            wr16(m, a3, 0xFFFFu);
        }
        /* 0x074536 movem.l $4(a3),d0-d1 ; 0x07453C move.b $2(a3),d2 */
        sd0 = rd32(m, a3 + 4u);
        sd1 = rd32(m, a3 + 8u);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
        /* 0x074540 move.l $18(a4),$4(a3) ; 0x074546 move.l $1c(a4),$8(a3) ;
         * 0x07454C move.b $23(a4),$2(a3) */
        wr32(m, a3 + 4u, rd32(m, a4 + 0x0018u));
        wr32(m, a3 + 8u, rd32(m, a4 + 0x001Cu));
        wr8(m, a3 + 2u, rd8(m, a4 + 0x0023u));
        /* 0x074552 movem.l d0-d2,$18(a4) */
        wr32(m, a4 + 0x0018u, sd0);
        wr32(m, a4 + 0x001Cu, sd1);
        wr32(m, a4 + 0x0020u, r->d[2]);
        /* 0x074558 cmpi.w #$3,d7 ; 0x07455C bls.b $7456a */
        if (d7 > 0x0003u) {
            /* 0x07455E movem.l $4(a3),d0-d1 ; 0x074564 jsr $258d8 */
            r->d[0] = rd32(m, a3 + 4u);
            r->d[1] = rd32(m, a3 + 8u);
            push_long(m, r, 0x07456Au);
            if (Gl_0258D8(m, r) < 0)
                return -1;
        }
L7456A:
        /* 0x07456A lea.l $c(a3),a3 ; 0x07456E dbra d7,$74522 */
        a3 += 0x0Cu;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }

    /* 0x074572 move.w #$100,d0 ; 0x074576 lea.l $74580(pc),a0 ; 0x07457A jmp $2947a */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u;
    r->a[0] = 0x00074580u;
    r->a[3] = a3;
    return Gl_02947A(m, r);
}
