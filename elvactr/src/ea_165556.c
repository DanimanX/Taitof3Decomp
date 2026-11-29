/* ROM 0x165556: contact probe for the two actors at A5-0x842 and A5+0x9A. For
 * each actor whose A5-0x6105 enable bit is set it asks 0x165538 (a box probe
 * against the map through 0x14F440) and, on a hit, marks the actor (+0xCC = 1)
 * and installs the 0x1655A2 resume step. It then always runs the 0x14F2E0
 * bookkeeping and finishes in the 0x003AAC task step (tail jmp).
 *
 *   165556  btst #0 of A5-0x6105 -> probe A5-0x842 ; hit -> 165582
 *   16556A  btst #1 -> probe A5+0x9A ; hit -> +0xCC = 1
 *   165582  long(A4+0x1C) = 0x1655A2 ; A0 = A4+0x34 ; long(A4+0x20) = A0 ;
 *           clr.w A4+0x44
 *   165596  jsr 0x14F2E0 ; jmp 0x003AAC
 */
#include "ea_auto.h"

static void s_165538(const f3mem_t *m, f3regs_t *r);
static void s_14F2E0(const f3mem_t *m, f3regs_t *r);
static void s_14F392(const f3mem_t *m, f3regs_t *r);
static void s_14F3F8(const f3mem_t *m, f3regs_t *r);
static void s_14FA3C(const f3mem_t *m, f3regs_t *r);
static void s_14F41E(const f3mem_t *m, f3regs_t *r);
static void s_0039F0(const f3mem_t *m, f3regs_t *r);

/* BFxxx on memory count the bit offset from the MSB of the byte: {1:1} is 0x40
 * and {2:1} is 0x20. */
static int bft_b(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    return (rd8(m, addr) & mask) != 0u;
}

/* ROM 0x15073C: release the sprite block linked at A4+0xD6. */
static void s_15073C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t a0;

    /* 0x15073C movem.l d0-d2/a0-a1,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->a[0]);
    wr32(m, r->a[7] + 0x10u, r->a[1]);

    /* 0x150740 tst.l $d6(a4) ; 0x150744 beq.w $15074e ;
     * 0x150748 movea.l $d6(a4),a0 ; 0x15074C clr.l (a0) */
    if (rd32(m, a4 + 0xD6u) != 0u) {
        a0 = rd32(m, a4 + 0xD6u);
        r->a[0] = a0;
        wr32(m, a0, 0u);
    }

    /* 0x15074E movem.l (a7)+,d0-d2/a0-a1 ; 0x150752 rts */
    r->d[0] = rd32(m, r->a[7] + 0x00u);
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->a[0] = rd32(m, r->a[7] + 0x0Cu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[7] = sp + 4u;
}

/* ROM 0x14FA3C: drop the 0xD6 block, then walk the A4+0x38 owner chain and run
 * 0x14F41E on every owner whose A4+0x3C back pointer is ours, whose (A0) is
 * non-zero and whose $5E bit 14 is set. */
static void s_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t a0;

    /* 0x14FA3C tst.l $40(a4) ; 0x14FA40 beq.w $14fa4a ;
     * 0x14FA44 jsr $15073c(pc) */
    if (rd32(m, a4 + 0x40u) != 0u) {
        push_long(m, r, 0x0014FA4Au);
        s_15073C(m, r);
    }

    /* 0x14FA4A movea.l $38(a4),a0 */
    a0 = rd32(m, a4 + 0x38u);
    r->a[0] = a0;
    for (;;) {
        /* 0x14FA4E tst.l a0 ; 0x14FA50 beq.w $14fa84 */
        if (a0 == 0u)
            break;
        /* 0x14FA54 cmpa.l $3c(a0),a4 ; 0x14FA58 bne.w $14fa84 */
        if (rd32(m, a0 + 0x3Cu) != a4)
            break;
        /* 0x14FA5C tst.l (a0) ; 0x14FA5E beq.w $14fa84 */
        if (rd32(m, a0) == 0u)
            break;
        /* 0x14FA62 bftst $5e(a0){14:1} ; 0x14FA68 beq.w $14fa84 */
        if (!bft_b(m, a0 + 0x5Eu, 0x02u))
            break;

        /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0x00u, r->d[0]);
        wr32(m, r->a[7] + 0x04u, r->a[0]);
        wr32(m, r->a[7] + 0x08u, r->a[1]);
        /* 0x14FA70 move.l a0,-(a7) ; 0x14FA72 jsr $14f41e(pc) ;
         * 0x14FA76 lea.l $4(a7),a7 */
        push_long(m, r, a0);
        push_long(m, r, 0x0014FA76u);
        s_14F41E(m, r);
        r->a[7] += 4u;
        /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->d[0] = rd32(m, r->a[7] + 0x00u);
        r->a[0] = rd32(m, r->a[7] + 0x04u);
        r->a[1] = rd32(m, r->a[7] + 0x08u);
        r->a[7] += 12u;
        /* 0x14FA7E movea.l $38(a0),a0 ; 0x14FA82 bra.b $14fa4e */
        a0 = rd32(m, r->a[0] + 0x38u);
        r->a[0] = a0;
    }
    /* 0x14FA84 rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x0A6954: return the sprite block at A4+0x4 to the pool at A5-0xAE8. */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, a0, a1;

    /* 0x0A6954 move.l $4(a4),d0 ; 0x0A6958 beq.b $a6974 */
    d0 = rd32(m, a4 + 0x04u);
    r->d[0] = d0;
    if (d0 != 0u) {
        /* 0x0A695A movea.l d0,a1 ; 0x0A695C movea.l -$ae8(a5),a0 ;
         * 0x0A6960 move.l a1,-(a0) ; 0x0A6962 move.l a0,-$ae8(a5) */
        a1 = d0;
        a0 = rd32(m, a5 - 0x0AE8u) - 4u;
        wr32(m, a0, a1);
        wr32(m, a5 - 0x0AE8u, a0);
        r->a[0] = a0;
        r->a[1] = a1;
        /* 0x0A6966 move.b #$0,$13(a1) ; 0x0A696C move.l #$0,$4(a4) */
        wr8(m, a1 + 0x13u, 0u);
        wr32(m, a4 + 0x04u, 0u);
    }
    /* 0x0A6974 rts */
    r->a[7] += 4u;
}

/* ROM 0x0039F0: unlink the A4 object from the A5-0x60E6.. list, put it back on
 * the free list at A5-0x60EE and drop its sprite block. */
static void s_0039F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0, a0;

    /* 0x0039F0 movem.l d1,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[1]);

    /* 0x0039F4 move.l $34(a4),d0 ; 0x0039F8 bne.b $3a0a */
    d0 = rd32(m, a4 + 0x34u);
    r->d[0] = d0;
    if (d0 != 0u) {
        /* 0x003A0A movea.l d0,a0 ; 0x003A0C move.l $38(a4),$38(a0) */
        a0 = d0;
        r->a[0] = a0;
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));
    } else {
        /* 0x0039FA move.l $38(a4),d0 ; 0x0039FE move.l d0,-$60e6(a5) ;
         * 0x003A02 bne.b $3a12 ; 0x003A04 clr.l -$60e2(a5) */
        d0 = rd32(m, a4 + 0x38u);
        r->d[0] = d0;
        wr32(m, a5 - 0x60E6u, d0);
        if (d0 == 0u)
            wr32(m, a5 - 0x60E2u, 0u);
    }

    /* 0x003A12 move.l $38(a4),d0 ; 0x003A16 beq.b $3a22 */
    d0 = rd32(m, a4 + 0x38u);
    r->d[0] = d0;
    if (d0 != 0u) {
        /* 0x003A18 movea.l d0,a0 ; 0x003A1A move.l $34(a4),$34(a0) */
        a0 = d0;
        r->a[0] = a0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));
    } else {
        /* 0x003A22 move.l $34(a4),-$60e2(a5) */
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u));
    }

    /* 0x003A28 movea.l -$60ee(a5),a0 ; 0x003A2C move.l a4,-(a0) ;
     * 0x003A2E move.l a0,-$60ee(a5) */
    a0 = rd32(m, a5 - 0x60EEu) - 4u;
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);
    r->a[0] = a0;

    /* 0x003A32 tst.l $4(a4) ; 0x003A36 beq.w $3a40 ;
     * 0x003A3A jsr $a6954.l */
    if (rd32(m, a4 + 0x04u) != 0u) {
        push_long(m, r, 0x00003A40u);
        s_0A6954(m, r);
    }

    /* 0x003A40 subq.w #$1,-$60f0(a5) ; 0x003A44 movem.l (a7)+,d1 ;
     * 0x003A48 rts */
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
}

/* ROM 0x14F41E: (long at 4(A6)) runs as the A4 object: 0x14FA3C on it, then
 * 0x3B96 and 0x39F0. */
static void s_14F41E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    /* 0x14F41E link.w a6,#$0 ; 0x14F422 move.l a4,-(a7) ;
     * 0x14F424 movea.l $8(a6),a4 */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[4]);
    r->a[4] = rd32(m, r->a[6] + 0x08u);

    /* 0x14F428 jsr $14fa3c(pc) */
    push_long(m, r, 0x0014F42Cu);
    s_14FA3C(m, r);
    /* 0x14F42E jsr $3b96.l */
    push_long(m, r, 0x0014F434u);
    Ea_003B96(m, r);
    /* 0x14F434 jsr $39f0.l */
    push_long(m, r, 0x0014F43Au);
    s_0039F0(m, r);

    /* 0x14F43A movea.l (a7)+,a4 ; 0x14F43C unlk a6 ; 0x14F43E rts */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
}

/* ROM 0x14F392: box test of the A4 object against its A5+0x1BC4/0x1BC6 origin;
 * sets $5E bit 1 on a miss and clears it with bit 2 set on a hit. */
static void s_14F392(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, a0;
    uint32_t d1 = r->d[1];

    /* 0x14F392 move.l $8(a4),d0 ; 0x14F396 ble.w $14f3f6 ;
     * 0x14F39A movea.l d0,a0 */
    d0 = rd32(m, a4 + 0x08u);
    if ((int32_t)d0 <= 0) {
        r->d[0] = d0;
        goto done;
    }
    a0 = d0;
    r->a[0] = a0;
    r->d[0] = d0;

    /* 0x14F39C move.w $4a(a4),d0 ; 0x14F3A0 sub.w $1bc6(a5),d0 ;
     * 0x14F3A4 move.w (a0),d1 ; 0x14F3A6 addq.w #$1,d1 ;
     * 0x14F3A8 asl.w #$4,d1 ; 0x14F3AA cmpi.w #$ff18,d0 ;
     * 0x14F3AE blt.w $14f3f0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)rd16(m, a0) + 1u);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 4);
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18) {
        r->d[0] = d0;
        goto set1;
    }
    /* 0x14F3B2 add.w d1,d0 ; 0x14F3B4 cmpi.w #$1d0,d0 ; 0x14F3B8 bgt.w $14f3f0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
    if ((int16_t)(uint16_t)d0 > (int16_t)0x01D0) {
        r->d[0] = d0;
        goto set1;
    }

    /* 0x14F3BC move.w $46(a4),d0 ; 0x14F3C0 sub.w $1bc4(a5),d0 ;
     * 0x14F3C4 move.w $2(a0),d1 ; 0x14F3C8 addq.w #$1,d1 ;
     * 0x14F3CA asl.w #$3,d1 ; 0x14F3CC sub.w d1,d0 ;
     * 0x14F3CE cmpi.w #$ff18,d0 ; 0x14F3D2 blt.w $14f3f0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)rd16(m, a0 + 2u) + 1u);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 3);
    r->d[1] = d1;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - (uint16_t)d1);
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18) {
        r->d[0] = d0;
        goto set1;
    }
    /* 0x14F3D6 add.w d1,d0 ; 0x14F3D8 add.w d1,d0 ; 0x14F3DA cmpi.w #$228,d0 ;
     * 0x14F3DE bgt.w $14f3f0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
    if ((int16_t)(uint16_t)d0 > (int16_t)0x0228) {
        r->d[0] = d0;
        goto set1;
    }

    /* 0x14F3E2 bfclr $5e(a4){1:1} ; 0x14F3E8 bfset $5e(a4){2:1} ;
     * 0x14F3EE bra.b $14f3f6 */
    r->d[0] = d0;
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & (uint8_t)~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u));
    goto done;

set1:
    /* 0x14F3F0 bfset $5e(a4){1:1} ; 0x14F3F6 rts */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u));
done:
    r->a[7] += 4u;
}

/* ROM 0x14F3F8: once A5+0x1BD9 is clear and the A4+0xD2 depth plus 0x200 is
 * below w(A5+0x1BAC), latch both $5E bits. */
static void s_14F3F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x14F3F8 tst.b $1bd9(a5) ; 0x14F3FC bne.w $14f41c */
    if (rd8(m, a5 + 0x1BD9u) != 0u)
        goto done;
    /* 0x14F400 move.w $d2(a4),d0 ; 0x14F404 addi.w #$200,d0 ;
     * 0x14F408 cmp.w $1bac(a5),d0 ; 0x14F40C bge.w $14f41c */
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a4 + 0xD2u) + 0x0200u);
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu))
        goto done;
    /* 0x14F410 bfset $5e(a4){1:1} ; 0x14F416 bfset $5e(a4){2:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u));
done:
    r->a[7] += 4u;                                   /* 0x14F41C rts */
}

/* ROM 0x14F2E0: the box test plus the depth latch, then, when both $5E bits are
 * set, 0x14FA3C, the 0x3B96 resume target and the +0x44 flag. */
static void s_14F2E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];

    /* 0x14F2E0 bsr.w $14f392 ; 0x14F2E4 bsr.w $14f3f8 */
    push_long(m, r, 0x0014F2E4u);
    s_14F392(m, r);
    push_long(m, r, 0x0014F2E8u);
    s_14F3F8(m, r);

    /* 0x14F2E8 bftst $5e(a4){1:1} ; 0x14F2EE beq.b $14f314 ;
     * 0x14F2F0 bftst $5e(a4){2:1} ; 0x14F2F6 beq.w $14f314 */
    if (bft_b(m, a4 + 0x5Eu, 0x40u) && bft_b(m, a4 + 0x5Eu, 0x20u)) {
        /* 0x14F2FA bsr.w $14fa3c */
        push_long(m, r, 0x0014F2FEu);
        s_14FA3C(m, r);
        /* 0x14F2FE move.l #$3b96,$c(a4) ; 0x14F306 lea.l $34(a4),a0 ;
         * 0x14F30A move.l a0,$20(a4) ; 0x14F30E move.w #$1,$44(a4) */
        wr32(m, a4 + 0x0Cu, 0x00003B96u);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, r->a[0]);
        wr16(m, a4 + 0x44u, 1u);
    }

    /* 0x14F314 rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x14F440: is the box at (x = 4(SP), y = 6(SP)) of the map cell holding
 * the A0 object's +0x66 row? Returns 0 when the probe fails, otherwise
 * -(w(A1+0xBA)+8-x) (or 1 when that is zero), provided it lies in -32..32. */
static void s_14F440(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, a1;

    /* 0x14F440 movem.l d1-d2/a1,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0x00u, r->d[1]);
    wr32(m, r->a[7] + 0x04u, r->d[2]);
    wr32(m, r->a[7] + 0x08u, r->a[1]);

    /* 0x14F444 move.w $12(a7),d0 ; 0x14F448 movea.l $14(a7),a1 ;
     * 0x14F44C move.w $66(a1),d2 ; 0x14F450 cmp.w d2,d0 ;
     * 0x14F452 blt.w $14f48c */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, sp + 0x06u);
    a1 = rd32(m, sp + 0x08u);
    r->a[1] = a1;
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a1 + 0x66u);
    d1 = d0;
    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2)
        goto fail;

    /* 0x14F456 move.w d0,d1 ; 0x14F458 move.w $10(a7),d0 ;
     * 0x14F45C jsr $bd8ce.l ; 0x14F462 cmp.w d0,d2 ; 0x14F464 blt.w $14f48c */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;
    d0 = (d0 & 0xFFFF0000u) | rd16(m, sp + 0x04u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x0014F462u);
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    if ((int16_t)(uint16_t)d2 < (int16_t)(uint16_t)d0)
        goto fail;

    /* 0x14F468 move.w $ba(a1),d0 ; 0x14F46C addq.w #$8,d0 ;
     * 0x14F46E sub.w $10(a7),d0 ; 0x14F472 move.w d0,d1 ;
     * 0x14F474 bne.w $14f47c ; 0x14F478 move.w #$1,d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)rd16(m, a1 + 0xBAu) + 8u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, sp + 0x04u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;
    if ((uint16_t)d1 == 0u)
        d0 = (d0 & 0xFFFF0000u) | 1u;

    /* 0x14F47C cmp2.w $18(a7),d1 ; 0x14F482 bcs.w $14f48c */
    {
        const int16_t lo = (int16_t)rd16(m, sp - 12u + 0x18u);
        const int16_t hi = (int16_t)rd16(m, sp - 12u + 0x1Au);
        const int16_t v = (int16_t)(uint16_t)d1;

        if (v < lo || v > hi)
            goto fail;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    goto out;

fail:
    /* 0x14F48C moveq #$0,d0 */
    r->d[0] = d0 & 0xFFFF0000u;
    r->d[1] = d1;
    r->d[2] = d2;
out:
    /* 0x14F486/0x14F48E movem.l (a7)+,d1-d2/a1 ; 0x14F48A/0x14F492 rts */
    r->d[1] = rd32(m, r->a[7] + 0x00u);
    r->d[2] = rd32(m, r->a[7] + 0x04u);
    r->a[1] = rd32(m, r->a[7] + 0x08u);
    r->a[7] = sp + 4u;
}

/* ROM 0x165538: probe the map cell at w(A4+0x46), w(A4+0x4A) with a +-32 box
 * against the A0 actor through 0x14F440. */
static void s_165538(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    const uint32_t a0 = r->a[0];

    /* 0x165538 move.w #$20,-(a7) ; 0x16553C move.w #$ffe0,-(a7) ;
     * 0x165540 move.l a0,-(a7) ; 0x165542 move.w $4a(a4),-(a7) ;
     * 0x165546 move.w $46(a4),-(a7) ; 0x16554A jsr $14f440.l */
    push_word(m, r, 0x0020u);
    push_word(m, r, 0xFFE0u);
    push_long(m, r, a0);
    push_word(m, r, rd16(m, a4 + 0x4Au));
    push_word(m, r, rd16(m, a4 + 0x46u));
    push_long(m, r, 0x00165550u);
    s_14F440(m, r);

    /* 0x165550 lea.l $c(a7),a7 ; 0x165554 rts */
    r->a[7] = sp + 4u;
}

int Ea_165556(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];

    /* 0x165556 btst.b #$0,-$6105(a5) ; 0x16555C beq.b $16556a */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {
        /* 0x16555E lea.l -$842(a5),a0 ; 0x165562 bsr.b $165538 ;
         * 0x165564 tst.w d0 ; 0x165566 bne.w $165582 */
        r->a[0] = a5 - 0x842u;
        push_long(m, r, 0x00165564u);
        s_165538(m, r);
        if ((uint16_t)r->d[0] != 0u)
            goto hit;
    }

    /* 0x16556A btst.b #$1,-$6105(a5) ; 0x165570 beq.b $165596 */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) == 0u)
        goto after;
    /* 0x165572 lea.l $9a(a5),a0 ; 0x165576 bsr.b $165538 ;
     * 0x165578 tst.w d0 ; 0x16557A beq.b $165596 */
    r->a[0] = a5 + 0x9Au;
    push_long(m, r, 0x00165578u);
    s_165538(m, r);
    if ((uint16_t)r->d[0] == 0u)
        goto after;
    /* 0x16557C move.w #$1,$cc(a4) */
    wr16(m, a4 + 0xCCu, 1u);

hit:
    /* 0x165582 move.l #$1655a2,$1c(a4) ; 0x16558A lea.l $34(a4),a0 ;
     * 0x16558E move.l a0,$20(a4) ; 0x165592 clr.w $44(a4) */
    wr32(m, a4 + 0x1Cu, 0x001655A2u);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);

after:
    /* 0x165596 jsr $14f2e0.l ; 0x16559C jmp $3aac.l */
    push_long(m, r, 0x0016559Cu);
    s_14F2E0(m, r);
    Ea_003AAC(m, r);                     /* the jmp leaves SP at entry+4 for it */
    return 0;
}
