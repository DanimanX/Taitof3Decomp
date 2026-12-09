/* ROM 0x074CCA: per-frame driver of the 0x418A08/0x419A08 "burst" object at A4.
 * It arms itself with the re-arm address 0x74CE4, counts a random 0x14..0xE8
 * frame delay in A4+0x66, then runs two behaviours (state 0x74D12 = keep the
 * launch angle while the player is inside the ±4 window, 0x74D84 = chase it and
 * grow the distance A4+0x68 up to 3*(A5-0x5CF0)+0x3C0) and finally integrates
 * A4+0x18/0x1C into the position, submits the 6-corner box through 0x025930,
 * plays the A4+0x60 script (word table 0x74EB8: 5 steps of 2 words, reload
 * delay A4+0x62, sprite id A4+0x64) and emits up to 7 explosion sprites
 * 0x0C0582 through 0x02D184 while deleting itself (clr.w (a4)) once it leaves
 * the visible box. */
#include "gl_auto.h"

/* 0x03A8EA: load D0/D1 with A4+8/0xC and pick the target bank A1 for the aim
 * routine: A5-0x34EC (own side) or A5-0x33EC (the other), choosing the nearer
 * of the two D2/D3 pairs at A5-0x34E4 / A5-0x33E4 through 0x00B7B6 when the
 * flag byte A5-0x34EE has bit 1 and bit 0 set. */
static int s03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d4w;

    /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[0] = rd32(m, r->a[4] + 0x0008u);
    r->d[1] = rd32(m, r->a[4] + 0x000Cu);
    /* 0x03A8F0 move.b -$34ee(a5),d4 ; 0x03A8F4 beq.b $3a92a */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a5 - 0x34EEu);
    d4w = (uint16_t)(r->d[4] & 0xFFu);
    if (d4w == 0u)
        goto L3A92A;
    /* 0x03A8F6 btst.b #$1,d4 ; 0x03A8FA beq.b $3a92a */
    if ((d4w & 0x0002u) == 0u)
        goto L3A92A;
    /* 0x03A8FC btst.b #$0,d4 ; 0x03A900 beq.b $3a930 */
    if ((d4w & 0x0001u) == 0u)
        goto L3A930;

    /* 0x03A902 movem.l d0-d1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    /* 0x03A906 movem.l -$34e4(a5),d2-d3 ; 0x03A90C jsr $b7b6.l */
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A912 move.w d1,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[1];
    /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5),d2-d3 ; 0x03A91E jsr $b7b6.l */
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A924 cmp.w d4,d1 ; 0x03A926 bls.b $3a930 ; 0x03A928 move.w d4,d1 */
    if ((uint16_t)r->d[1] > (uint16_t)r->d[4])
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4];

L3A92A:
    /* 0x03A92A lea.l -$34ec(a5),a1 ; 0x03A92E rts */
    r->a[1] = a5 - 0x34ECu;
    r->a[7] = sp + 4u;
    return 0;

L3A930:
    /* 0x03A930 lea.l -$33ec(a5),a1 ; 0x03A934 rts */
    r->a[1] = a5 - 0x33ECu;
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_074CCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0;
    uint16_t w;

    /* 0x074CCA move.l #$74ce4,$4(a4) ; 0x074CD2 clr.w $3a(a4) ;
     * 0x074CD6 clr.w $60(a4) ; 0x074CDA clr.w $62(a4) ;
     * 0x074CDE move.w #$14,$66(a4) */
    wr32(m, a4 + 0x0004u, 0x00074CE4u);
    wr16(m, a4 + 0x003Au, 0u);
    wr16(m, a4 + 0x0060u, 0u);
    wr16(m, a4 + 0x0062u, 0u);
    wr16(m, a4 + 0x0066u, 0x0014u);

    /* interior entry 0x074CE4 (A4+4 re-arm) falls through here */
    /* 0x074CE4 subq.w #$1,$66(a4) ; 0x074CE8 bpl.w $74df0 */
    wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - 1u));
    if ((rd16(m, a4 + 0x0066u) & 0x8000u) == 0u)
        goto L74DF0;

    /* interior entry 0x074CEC falls through here */
    /* 0x074CEC move.l #$74d12,$4(a4) */
    wr32(m, a4 + 0x0004u, 0x00074D12u);
    /* 0x074CF4 move.b -$7f0a(a5),d0 ; 0x074CF8 add.b $3(a4),d0 ;
     * 0x074CFC move.b -$7f09(a5),d1 ; 0x074D00 andi.w #$1f,d0 ;
     * 0x074D04 andi.w #$7,d1 ; 0x074D08 add.w d1,d0 ; 0x074D0A addi.w #$14,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(rd8(m, a5 - 0x7F0Au) + rd8(m, a4 + 0x0003u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F09u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x001Fu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] & 0x0007u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0014u);
    /* 0x074D0E move.w d0,$66(a4) */
    wr16(m, a4 + 0x0066u, (uint16_t)r->d[0]);

    /* interior entry 0x074D12 (state 3) falls through here */
    /* 0x074D12 tst.b -$5ce4(a5) ; 0x074D16 bne.w $74eb4 */
    if (rd8(m, a5 - 0x5CE4u) != 0u)
        goto L74EB4;
    /* 0x074D1A jsr $3a8ea.l ; 0x074D20 movem.l $8(a4),d0-d1 ;
     * 0x074D26 movem.l $8(a1),d2-d3 ; 0x074D2C jsr $afa4.l */
    push_long(m, r, 0x074D20u);
    if (s03A8EA(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, r->a[1] + 0x0008u);
    r->d[3] = rd32(m, r->a[1] + 0x000Cu);
    push_long(m, r, 0x074D32u);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x074D32 move.b d0,d2 ; 0x074D34 sub.b $38(a4),d0 ;
     * 0x074D38 addi.b #$4,d0 ; 0x074D3C cmpi.b #$8,d0 ; 0x074D40 bhi.b $74d48 */
    d0 = r->d[0];
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)d0;
    w = (uint16_t)((uint8_t)((uint8_t)d0 - rd8(m, a4 + 0x0038u) + 0x04u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | w;
    if ((uint8_t)w <= 0x08u)
        goto L74D48;
    /* 0x074D42 subq.w #$1,$66(a4) ; 0x074D46 bmi.b $74d78 */
    wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - 1u));
    if ((rd16(m, a4 + 0x0066u) & 0x8000u) != 0u)
        goto L74D78;

L74D48:
    /* 0x074D48 move.w $38(a4),d0 ; 0x074D4C move.w $2(a4),d1 ;
     * 0x074D50 andi.w #$7,d1 ; 0x074D54 lsl.w #$5,d1 ; 0x074D56 addi.w #$800,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x0002u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] & 0x0007u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] << 5);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x0800u);
    /* 0x074D5A jsr $3a982.l ; 0x074D60 move.w d0,$38(a4) */
    push_long(m, r, 0x074D60u);
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x0038u, (uint16_t)r->d[0]);
    /* 0x074D64 movem.l $18(a4),d0-d1 ; 0x074D6A asr.l #$5,d0 ; 0x074D6C asr.l #$5,d1 ;
     * 0x074D6E sub.l d0,$18(a4) ; 0x074D72 sub.l d1,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);
    r->d[1] = rd32(m, a4 + 0x001Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);
    wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) - r->d[0]);
    wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) - r->d[1]);
    goto L74DF0;                                   /* 0x074D76 bra.b $74df0 */

L74D78:
    /* 0x074D78 move.l #$74d84,$4(a4) ; 0x074D80 clr.w $68(a4) */
    wr32(m, a4 + 0x0004u, 0x00074D84u);
    wr16(m, a4 + 0x0068u, 0u);

    /* interior entry 0x074D84 (state 4) falls through here */
    /* 0x074D84 tst.b -$5ce4(a5) ; 0x074D88 bne.w $74eb4 */
    if (rd8(m, a5 - 0x5CE4u) != 0u)
        goto L74EB4;
    /* 0x074D8C jsr $3a8ea.l ; 0x074D92 movem.l $8(a4),d0-d1 ;
     * 0x074D98 movem.l $8(a1),d2-d3 ; 0x074D9E jsr $afa4.l */
    push_long(m, r, 0x074D92u);
    if (s03A8EA(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, r->a[1] + 0x0008u);
    r->d[3] = rd32(m, r->a[1] + 0x000Cu);
    push_long(m, r, 0x074DA4u);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x074DA4 move.b d0,d2 ; 0x074DA6 move.w $38(a4),d0 ;
     * 0x074DAA move.w #$c0,d1 ; 0x074DAE jsr $3a982.l ; 0x074DB4 move.w d0,$38(a4) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00C0u;
    push_long(m, r, 0x074DB4u);
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x0038u, (uint16_t)r->d[0]);
    /* 0x074DB8 move.b $38(a4),d0 ; 0x074DBC addi.w #$e,$68(a4) ;
     * 0x074DC2 move.w -$5cf0(a5),d1 ; 0x074DC6 lsl.w #$3,d1 ; 0x074DC8 addi.w #$3c0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    wr16(m, a4 + 0x0068u, (uint16_t)(rd16(m, a4 + 0x0068u) + 0x000Eu));
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] << 3);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x03C0u);
    /* 0x074DCC cmp.w $68(a4),d1 ; 0x074DD0 bcc.b $74dd6 ; 0x074DD2 move.w d1,$68(a4) */
    if ((uint16_t)r->d[1] < rd16(m, a4 + 0x0068u))
        wr16(m, a4 + 0x0068u, (uint16_t)r->d[1]);
    /* 0x074DD6 jsr $4b638.l ; 0x074DDC sub.l $18(a4),d0 ; 0x074DE0 sub.l $1c(a4),d1 ;
     * 0x074DE4 asr.l #$4,d0 ; 0x074DE6 asr.l #$4,d1 ;
     * 0x074DE8 add.l d0,$18(a4) ; 0x074DEC add.l d1,$1c(a4) */
    {
        /* Gl_04B638 leaves D2.b = D0.b and D3.w = D1.w (byte/word moves); the
         * accepted translation zeroes those upper bits, so keep them here. */
        uint32_t sd2 = r->d[2], sd3 = r->d[3];

        push_long(m, r, 0x074DDCu);
        if (Gl_04B638(m, r) < 0)
            return -1;
        r->d[2] = (sd2 & 0xFFFFFF00u) | (r->d[2] & 0x000000FFu);
        r->d[3] = (sd3 & 0xFFFF0000u) | (r->d[3] & 0x0000FFFFu);
    }
    r->d[0] = r->d[0] - rd32(m, a4 + 0x0018u);
    r->d[1] = r->d[1] - rd32(m, a4 + 0x001Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);
    wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + r->d[0]);
    wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + r->d[1]);

L74DF0:
    /* 0x074DF0 movem.l $18(a4),d0-d1 ; 0x074DF6 add.l d0,$8(a4) ; 0x074DFA add.l d1,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);
    r->d[1] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[1]);
    /* 0x074DFE move.l $8(a4),d2 ; 0x074E02 move.l $c(a4),d4 ;
     * 0x074E06 move.l d2,d3 ; 0x074E08 move.l d4,d5 ;
     * 0x074E0A subi.l #$c00,d2 ; 0x074E10 addi.l #$c00,d3 ;
     * 0x074E16 subi.l #$c00,d4 ; 0x074E1C addi.l #$c00,d5 */
    r->d[2] = rd32(m, a4 + 0x0008u);
    r->d[4] = rd32(m, a4 + 0x000Cu);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000C00u;
    r->d[3] += 0x00000C00u;
    r->d[4] -= 0x00000C00u;
    r->d[5] += 0x00000C00u;
    /* 0x074E22 jsr $25930.l */
    push_long(m, r, 0x074E28u);
    if (Gl_025930(m, r) < 0)
        return -1;

    /* 0x074E28 lea.l $74eb8(pc),a0 ; 0x074E2C move.w $60(a4),d0 ;
     * 0x074E30 subq.w #$1,$62(a4) ; 0x074E34 bpl.b $74e52 */
    a0 = 0x074EB8u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0060u);
    wr16(m, a4 + 0x0062u, (uint16_t)(rd16(m, a4 + 0x0062u) - 1u));
    if ((rd16(m, a4 + 0x0062u) & 0x8000u) == 0u)
        goto L74E52;
    /* 0x074E36 cmp.w (a0)+,d0 ; 0x074E38 blt.b $74e40 ;
     * 0x074E3A clr.w d0 ; 0x074E3C move.w d0,$60(a4) */
    w = rd16(m, a0);
    a0 += 2u;
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)w) {
        r->d[0] = r->d[0] & 0xFFFF0000u;
        wr16(m, a4 + 0x0060u, 0u);
    }
    /* 0x074E40 add.w d0,d0 ; 0x074E42 lea.l (a0,d0.w*2),a0 ;
     * 0x074E46 move.w (a0)+,$62(a4) ; 0x074E4A move.w (a0),$64(a4) ;
     * 0x074E4E addq.w #$1,$60(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0]);
    a0 = a0 + (uint32_t)(uint16_t)r->d[0] * 2u;
    r->a[0] = a0;
    wr16(m, a4 + 0x0062u, rd16(m, a0));
    a0 += 2u;
    wr16(m, a4 + 0x0064u, rd16(m, a0));
    r->a[0] = a0;
    wr16(m, a4 + 0x0060u, (uint16_t)(rd16(m, a4 + 0x0060u) + 1u));

L74E52:
    /* 0x074E52 lea.l $c3a92.l,a0 ; 0x074E58 movem.l $8(a4),d0-d1 ;
     * 0x074E5E moveq #$c,d3 ; 0x074E60 move.w $64(a4),d5 ; 0x074E64 jsr $2d844.l */
    r->a[0] = 0x000C3A92u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = 0x0000000Cu;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x0064u);
    push_long(m, r, 0x074E6Au);
    if (Gl_02D844(m, r) < 0)
        return -1;

    /* 0x074E6A cmpi.w #$7,$3a(a4) ; 0x074E70 bcc.b $74e9e */
    if (rd16(m, a4 + 0x003Au) >= 0x0007u)
        goto L74E9E;
    /* 0x074E72 movea.l $70(a4),a0 ; 0x074E76 movem.l $74(a4),d0-d1 ;
     * 0x074E7C add.l (a0)+,d0 ; 0x074E7E add.l (a0),d1 ;
     * 0x074E80 moveq #$c,d3 ; 0x074E82 move.w $3a(a4),d5 ;
     * 0x074E86 move.w $74ece(pc,d5.w*2),d5 ; 0x074E8A nop ;
     * 0x074E8C lea.l $c0582.l,a0 ; 0x074E92 jsr $2d184.l */
    a0 = rd32(m, a4 + 0x0070u);
    r->d[0] = rd32(m, a4 + 0x0074u);
    r->d[1] = rd32(m, a4 + 0x0078u);
    r->d[0] = r->d[0] + rd32(m, a0);
    a0 += 4u;
    r->d[1] = r->d[1] + rd32(m, a0);
    r->a[0] = a0;
    r->d[3] = 0x0000000Cu;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x003Au);
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              rd16(m, 0x074ECEu + (uint32_t)(uint16_t)r->d[5] * 2u);
    r->a[0] = 0x000C0582u;
    push_long(m, r, 0x074E98u);
    if (Gl_02D184(m, r) < 0)
        return -1;
    /* 0x074E98 addq.w #$1,$3a(a4) ; 0x074E9C bra.b $74eb2 */
    wr16(m, a4 + 0x003Au, (uint16_t)(rd16(m, a4 + 0x003Au) + 1u));
    r->a[7] = sp + 4u;                             /* 0x074EB2 rts */
    return 0;

L74E9E:
    /* 0x074E9E addi.w #$b0,d1 ; 0x074EA2 cmpi.w #$160,d1 ; 0x074EA6 bhi.b $74eb4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00B0u);
    if ((uint16_t)r->d[1] > 0x0160u)
        goto L74EB4;
    /* 0x074EA8 addi.w #$80,d0 ; 0x074EAC cmpi.w #$100,d0 ; 0x074EB0 bhi.b $74eb4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0080u);
    if ((uint16_t)r->d[0] > 0x0100u)
        goto L74EB4;
    /* 0x074EB2 rts */
    r->a[7] = sp + 4u;
    return 0;

L74EB4:
    /* 0x074EB4 clr.w (a4) ; 0x074EB6 rts */
    wr16(m, a4, 0u);
    r->a[7] = sp + 4u;
    return 0;
}
