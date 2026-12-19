/* ROM 0x051A14: loop N times (N = word at A5+0x6310), calling the VBLANK
 * scheduler at 0x000A86 with argument 1 each iteration */
#include "kk_auto.h"

/* 0x000A86: VBLANK scheduler — saves all regs, advances the VBLANK task
 * ring at 0x40E162, manages task count and delay timers */
static void sub_000A86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d[8], a[7];
    int i;
    uint32_t a6, a5;
    uint8_t b;
    int16_t sw;
    uint32_t d0, d1;

    /* 0x000A86: movem.l d0-d7/a0-a6,-(a7) */
    r->a[7] = sp - 60u;
    for (i = 0; i < 8; i++) { d[i] = r->d[i]; wr32(m, r->a[7] + (uint32_t)(i * 4), d[i]); }
    for (i = 0; i < 7; i++) { a[i] = r->a[i]; wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), a[i]); }

    /* 0x000A8A: movea.l $40e162.l,a6 */
    a6 = rd32(m, 0x40E162u);

    /* 0x000A90: move.l a7,(a6) */
    wr32(m, a6, r->a[7]);

    /* 0x000A92: tst.b -$1e92(a5) */
    a5 = r->a[5];
    b = rd8(m, a5 + 0x216Eu);
    /* 0x000A96: bne.w $afe */
    if (b != 0u) goto L_AFE;

    /* 0x000A9A: lea.l $1fe(a6),a6 */
    a6 += 0x1FEu;
    /* 0x000A9E: cmpa.l #$40e162,a6 */
    /* 0x000AA4: bcs.b $a52 */
    if (a6 < 0x40E162u) goto L_A52;

    /* 0x000AA6: cmpi.b #$1,-$1e94(a5) */
    b = rd8(m, a5 + 0x216Cu);
    /* 0x000AAC: bne.w $b10 */
    if (b != 1u) goto L_B10;

    /* 0x000AB0: move.b -$1e95(a5),-$1e93(a5) */
    wr8(m, a5 + 0x216Du, rd8(m, a5 + 0x216Bu));
    /* 0x000AB6: addq.b #$1,-$1e93(a5) */
    b = rd8(m, a5 + 0x216Du);
    wr8(m, a5 + 0x216Du, (uint8_t)(b + 1u));
    /* 0x000ABA: st.b -$1e92(a5) */
    wr8(m, a5 + 0x216Eu, 1u);

    /* 0x000ABE: lea.l $408162.l,a6 */
L_ABE:
    a6 = 0x408162u;

    /* 0x000AC4: move.w (a6)+,d1 */
L_AC4:
    d1 = rd16(m, a6);
    a6 += 2u;

    /* 0x000AC6: bpl.w $afe */
    if ((int16_t)d1 >= 0) goto L_AFE;

    /* 0x000ACA: movea.l (a6),a7 */
    r->a[7] = rd32(m, a6);
    /* 0x000ACC: move.w $c(a6),d0 */
    d0 = rd16(m, a6 + 0xCu);
    /* 0x000AD0: beq.b $afe */
    if (d0 == 0u) goto L_AFE;

    /* 0x000AD2: addq.w #$1,d1 */
    d1 = (d1 + 1u) & 0xFFFFu;
    /* 0x000AD4: bcc.b $aea */
    if ((d1 & 0x8000u) == 0u) goto L_AEA;

    /* 0x000AD6: subq.w #$1,$40(a7) */
    sw = (int16_t)rd16(m, r->a[7] + 0x40u);
    wr16(m, r->a[7] + 0x40u, (uint16_t)(sw - 1));
    /* 0x000ADA: bne.w $afe */
    if (sw - 1 != 0) goto L_AFE;

    /* 0x000ADE: move.l a6,$40e162.l */
    wr32(m, 0x40E162u, a6);
    /* 0x000AE4: movem.l (a7)+,d0-d7/a0-a6 */
    sp = r->a[7];
    for (i = 0; i < 8; i++) r->d[i] = rd32(m, sp + (uint32_t)(i * 4));
    for (i = 0; i < 7; i++) r->a[i] = rd32(m, sp + 32u + (uint32_t)(i * 4));
    r->a[7] = sp + 60u;
    /* 0x000AE8: rts */
    return;

L_AEA:
    /* 0x000AEA: move.l a6,$40e162.l */
    wr32(m, 0x40E162u, a6);
    /* 0x000AF0: clr.w $6(a6) */
    wr16(m, a6 + 6u, 0u);
    /* 0x000AF4: ori.w #$ff00,-(a6) */
    a6 -= 2u;
    wr16(m, a6, (uint16_t)(rd16(m, a6) | 0xFF00u));
    /* 0x000AF8: movem.l (a7)+,d0-d7/a0-a6 */
    sp = r->a[7];
    for (i = 0; i < 8; i++) r->d[i] = rd32(m, sp + (uint32_t)(i * 4));
    for (i = 0; i < 7; i++) r->a[i] = rd32(m, sp + 32u + (uint32_t)(i * 4));
    r->a[7] = sp + 60u;
    /* 0x000AFC: rts */
    return;

L_AFE:
    /* 0x000AFE: lea.l $1fe(a6),a6 */
    a6 += 0x1FEu;
    /* 0x000B02: cmpa.l #$40e162,a6 */
    /* 0x000B08: bcs.b $ac4 */
    if (a6 < 0x40E162u) goto L_AC4;

    /* 0x000B0A: subq.b #$1,-$1e93(a5) */
    b = rd8(m, a5 + 0x216Du);
    wr8(m, a5 + 0x216Du, (uint8_t)(b - 1u));
    /* 0x000B0E: bne.b $abe */
    if (b - 1 != 0) goto L_ABE;

L_B10:
    /* 0x000B10: sf.b -$1e92(a5) */
    wr8(m, a5 + 0x216Eu, 0u);
    /* 0x000B14: subq.b #$1,-$1e94(a5) */
    b = rd8(m, a5 + 0x216Cu);
    wr8(m, a5 + 0x216Cu, (uint8_t)(b - 1u));
    /* 0x000B18: bpl.b $b20 */
    if ((int8_t)(b - 1) >= 0) goto L_B20;

    /* 0x000B1A: move.b -$1e96(a5),-$1e94(a5) */
    wr8(m, a5 + 0x216Cu, rd8(m, a5 + 0x216Au));

L_B20:
    /* 0x000B20: tst.b -$1e8e(a5) */
    b = rd8(m, a5 + 0x2172u);
    /* 0x000B24: beq.b $b42 */
    if (b == 0u) goto L_B42;

    /* 0x000B26: move.l #$1622,d0 */
    d0 = 0x1622u;
    /* 0x000B2C: moveq #$0,d1 */
    d1 = 0u;
    /* 0x000B2E: move.b -$1e8f(a5),d1 */
    d1 = rd8(m, a5 + 0x2171u);
    /* 0x000B32: beq.b $b3a */
    if (d1 == 0u) goto L_B3A;

    /* 0x000B34: lsr.l d1,d0 */
    d0 >>= (d1 & 0x1Fu);
    /* 0x000B36: divs.l d1,d0 */
    {
        int32_t dividend = (int32_t)d0;
        int32_t divisor = (int32_t)(d1 & 0xFFFFFFFFu);
        if (divisor != 0) {
            int32_t q = dividend / divisor;
            d0 = (uint32_t)(q & 0xFFFF);
        }
    }

L_B3A:
    /* 0x000B3A: subq.l #$1,d0 */
    d0 -= 1u;
    /* 0x000B3C: bne.b $b3a */
    while (d0 != 0u) d0 -= 1u;

    /* 0x000B3E: sf.b -$7eef(a5) */
    wr8(m, a5 + 0x8111u, 0u);

L_B42:
    /* 0x000B42: subq.b #$1,-$1e8e(a5) */
    b = rd8(m, a5 + 0x2172u);
    wr8(m, a5 + 0x2172u, (uint8_t)(b - 1u));
    /* 0x000B46: bgt.b $b20 */
    if ((int8_t)(b - 1) > 0) goto L_B20;

    /* 0x000B48: move.b -$1e90(a5),-$1e8e(a5) */
    wr8(m, a5 + 0x2172u, rd8(m, a5 + 0x2170u));

    /* 0x000B4E: movea.l $40e166.l,a7 */
    r->a[7] = rd32(m, 0x40E166u);
    /* 0x000B54: rts */
    return;

L_A52:
    /* 0x000A52: (not disassembled — unreachable in practice) */
    return;
}

int Kk_051A14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x051A14: movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[0]);

    /* 0x051A18: move.w $6310(a5),d0 */
    d0 = rd16(m, a5 + 0x6310u);

L_LOOP:
    /* 0x051A1C: tst.w d0 */
    /* 0x051A1E: beq.w $51a34 */
    if (d0 == 0u) goto L_DONE;

    /* 0x051A22: move.w #$1,-(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 1u);

    /* 0x051A26: jsr $a86.w */
    push_long(m, r, 0x051A2Au);
    sub_000A86(m, r);

    /* 0x051A2A: addq.l #$2,a7 */
    r->a[7] += 2u;

    /* 0x051A2C: subq.w #$1,d0 */
    d0 = (d0 - 1u) & 0xFFFFu;

    /* 0x051A2E: jmp $51a1c.l */
    goto L_LOOP;

L_DONE:
    /* 0x051A34: movem.l (a7)+,d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x051A38: rts */
    r->a[7] = sp + 4u;
    return 0;
}
