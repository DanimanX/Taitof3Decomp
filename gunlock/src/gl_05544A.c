/* ROM 0x05544A: "aim" step of a scripted object.  Installs the continuation
 * 0x05545A, clears the timers A4+0x34/0x36, counts down the life byte A4+0x11
 * (end: clear the task word when it goes negative), loads the angle counter
 * A4+0x34 from A4+0x12 and the frame timer A4+0x36 from A5-0x5CF0, filters the
 * flag long A4+0x40, then dispatches on bits 4-5 of that byte (jump table
 * 0x554AA) into the aim tail at 0x0554BA, which builds the spawn position and
 * hands it to the object allocator 0x03A3B8 with type D3 = 2. */
#include "gl_auto.h"

static int sGl_0554BA(const f3mem_t *m, f3regs_t *r, int case_no); /* ROM 0x0554BA */

/* ROM 0x03A3B8: allocate a 0x180-byte task slot and initialise it. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r);
/* ROM 0x04B590 (0x04B58A falls through into it). */
static int sGl_04B590(const f3mem_t *m, f3regs_t *r);

int Gl_05544A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d4;
    int16_t w;

    /* 0x05544A move.l #$5545a, $4(a4) ; 0x055452 clr.w $34(a4) ; 0x055456 clr.w $36(a4) */
    wr32(m, a4 + 0x04u, 0x0005545Au);
    wr16(m, a4 + 0x34u, 0u);
    wr16(m, a4 + 0x36u, 0u);

    /* 0x05545A subq.b #1, $11(a4) ; 0x05545E bmi.w $55554 */
    wr8(m, a4 + 0x11u, (uint8_t)(rd8(m, a4 + 0x11u) - 1u));
    if ((rd8(m, a4 + 0x11u) & 0x80u) != 0u) {
        wr16(m, a4, 0u);                        /* 0x055554 clr.w (a4) */
        r->a[7] += 4u;                          /* 0x055556 rts */
        return 0;
    }

    /* 0x055462 moveq #0, d0 ; 0x055464 move.b $12(a4), d0 ; 0x055468 move.w d0, $34(a4) */
    d0 = (uint32_t)rd8(m, a4 + 0x12u);
    wr16(m, a4 + 0x34u, (uint16_t)d0);

    /* 0x05546C move.l $40(a4), d4 ; 0x055470 subq.w #1, $36(a4) ; 0x055474 bpl $55488 */
    d4 = rd32(m, a4 + 0x40u);
    w = (int16_t)(rd16(m, a4 + 0x36u) - 1u);
    wr16(m, a4 + 0x36u, (uint16_t)w);
    if (w >= 0) {
        d4 &= 0x0FFFFFFFu;                      /* 0x055488 andi.l #$fffffff, d4 */
    } else {
        /* 0x055476 move.w -$5cf0(a5), d0 ; 0x05547A addq.w #3, d0 ; 0x05547C lsr.w #3, d0 ;
         * 0x05547E neg.w d0 ; 0x055480 addq.w #2, d0 ; 0x055482 move.w d0, $36(a4) */
        d0 = (uint16_t)(rd16(m, r->a[5] - 0x5CF0u) + 3u);
        d0 = (uint16_t)(d0 >> 3);
        d0 = (uint16_t)(0u - (uint16_t)d0);
        d0 = (uint16_t)(d0 + 2u);
        wr16(m, a4 + 0x36u, (uint16_t)d0);
    }

    /* 0x05548E tst.b $11(a4) ; 0x055492 beq $5549a */
    if (rd8(m, a4 + 0x11u) != 0u) {
        d4 &= 0xF0FFFFFFu;                      /* 0x055494 andi.l #$f0ffffff, d4 */
    }

    /* 0x05549A move.b $40(a4), d0 ; 0x05549E lsr.b #4, d0 ; 0x0554A0 andi.w #3, d0 ;
     * 0x0554A4 jmp ([$554aa, pc, d0.w*4]) */
    d0 = (uint32_t)(rd8(m, a4 + 0x40u) >> 4);
    d0 &= 0x0003u;
    r->d[4] = d4;
    return sGl_0554BA(m, r, (int)d0);
}

/* ROM 0x0554BA: the four jump-table cases 0x554BA/0x554C2/0x554D4/0x554E6 and
 * their shared tail (0x554F2). */
static int sGl_0554BA(const f3mem_t *m, f3regs_t *r, int case_no)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, d3, d4;
    uint32_t d6 = r->d[6], d7 = r->d[7];
    uint32_t a1 = r->a[1];

    d0 = r->d[0];
    d1 = r->d[1];
    d4 = r->d[4];

    if (case_no == 0) {
        /* 0x0554BA movem.l $8(a4), d0-d1 ; 0x0554C0 bra $554f2 */
        d0 = rd32(m, a4 + 0x08u);
        d1 = rd32(m, a4 + 0x0Cu);
    } else if (case_no == 1) {
        /* 0x0554C2 move.b -$7f0a(a5), d0 ; 0x0554C6 extb.l d0 ; 0x0554C8 asl.l #7, d0 ;
         * 0x0554CA add.l $8(a4), d0 ; 0x0554CE move.l $c(a4), d1 */
        d0 = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[5] - 0x7F0Au);
        d0 <<= 7;
        d0 += rd32(m, a4 + 0x08u);
        d1 = rd32(m, a4 + 0x0Cu);
    } else if (case_no == 2) {
        /* 0x0554D4 move.b -$7f0a(a5), d1 ; 0x0554D8 extb.l d1 ; 0x0554DA asl.l #6, d1 ;
         * 0x0554DC add.l $c(a4), d1 ; 0x0554E0 move.l $8(a4), d0 */
        d1 = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[5] - 0x7F0Au);
        d1 <<= 6;
        d1 += rd32(m, a4 + 0x0Cu);
        d0 = rd32(m, a4 + 0x08u);
    } else {
        /* 0x0554E6 movem.l $8(a4), d0-d1 ; 0x0554EC ori.l #$ff00, d4 */
        d0 = rd32(m, a4 + 0x08u);
        d1 = rd32(m, a4 + 0x0Cu);
        d4 |= 0x0000FF00u;
    }

    /* ---- shared tail 0x0554F2 ---- */
    /* 0x0554F2 btst.b #$6, $40(a4) ; 0x0554F8 beq $5554a */
    if ((rd8(m, a4 + 0x40u) & 0x40u) != 0u) {
        /* 0x0554FA move.l d1, -(a7) ; 0x0554FC move.l d0, d6 ; 0x0554FE move.l d4, d7 */
        push_long(m, r, d1);
        d6 = d0;
        d7 = d4;
        /* 0x055500 jsr $4b58a.l */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        push_long(m, r, 0x055506u);
        sGl_04B590(m, r);
        a1 = r->a[1];

        /* 0x055506 tst.l $8(a1) ; 0x05550A bmi $55544 */
        if ((rd32(m, a1 + 0x08u) & 0x80000000u) == 0u) {
            /* 0x05550C neg.l d6 ; 0x05550E move.l d7, d0 ; 0x055510 move.l d7, d1 ;
             * 0x055512 andi.l #$ff0000ff, d7 ; 0x055518 andi.l #$ff0000, d0 ;
             * 0x05551E andi.l #$ff00, d1 */
            d6 = 0u - d6;
            d0 = d7 & 0xFF0000FFu;
            d1 = d7 & 0x0000FF00u;
            /* 0x055524 swap d0 ; 0x055526 lsr.l #8, d1 */
            d0 = (d0 << 16) | (d0 >> 16);
            d1 >>= 8;
            /* 0x055528 subi.b #$c0,d0 ; 0x05552C neg.b d0 ; 0x05552E addi.b #$c0,d0 */
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0xC0u);
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0xC0u);
            /* 0x055532 subi.b #$c0,d1 ; 0x055536 neg.b d1 ; 0x055538 addi.b #$c0,d1 */
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - 0xC0u);
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d1);
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 + 0xC0u);
            /* 0x05553C swap d0 ; 0x05553E lsl.l #8, d1 ; 0x055540 add.l d0,d7 ;
             * 0x055542 add.l d1,d7 */
            d0 = (d0 << 16) | (d0 >> 16);
            d1 <<= 8;
            d7 += d0;
            d7 += d1;
        }
        /* 0x055544 move.l (a7)+, d1 ; 0x055546 move.l d6, d0 ; 0x055548 move.l d7, d4 */
        d1 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        d0 = d6;
        d4 = d7;
    }

    /* 0x05554A moveq #0, d2 ; 0x05554C moveq #2, d3 ; 0x05554E jmp $3a3b8.l */
    d2 = 0u;
    d3 = 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[1] = a1;
    sGl_03A3B8(m, r);
    return 0;
}

/* ROM 0x04B590 */
static int sGl_04B590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a1;

    /* 0x04B590 move.b -$34ef(a5), d2 ; 0x04B594 btst.b #1, d2 ; 0x04B598 beq */
    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a5 - 0x34EFu);
    if ((d2 & 0x02u) == 0u) {
        /* 0x04B5EC lea -$34ec(a5),a1 ; 0x04B5F0 movem.l $18(a1),d2-d3 ;
         * 0x04B5F6 asl.l #3 ; 0x04B5F8 asl.l #3 ; 0x04B5FA add.l $8(a1),d2 ;
         * 0x04B5FE add.l $c(a1),d3 ; 0x04B602 jmp $a6c2.l */
        a1 = a5 - 0x34ECu;
        d2 = rd32(m, a1 + 0x18u) << 3;
        d3 = rd32(m, a1 + 0x1Cu) << 3;
        d2 += rd32(m, a1 + 0x08u);
        d3 += rd32(m, a1 + 0x0Cu);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->a[1] = a1;
        Gl_00A6C2(m, r);
        return 0;
    }
    /* 0x04B59A btst.b #0, d2 ; 0x04B59E beq */
    if ((d2 & 0x01u) == 0u) {
        /* 0x04B608 lea -$33ec(a5),a1 ; 0x04B60C movem.l $18(a1),d2-d3 ;
         * 0x04B612 asl.l #3 ; 0x04B614 asl.l #3 ; 0x04B616 add.l $8(a1),d2 ;
         * 0x04B61A add.l $c(a1),d3 ; 0x04B61E jmp $a6c2.l */
        a1 = a5 - 0x33ECu;
        d2 = rd32(m, a1 + 0x18u) << 3;
        d3 = rd32(m, a1 + 0x1Cu) << 3;
        d2 += rd32(m, a1 + 0x08u);
        d3 += rd32(m, a1 + 0x0Cu);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->a[1] = a1;
        Gl_00A6C2(m, r);
        return 0;
    }
    /* 0x04B5A0 move.l d0,d4 ; 0x04B5A2 move.l d1,d5 ;
     * 0x04B5A4 movem.l -$34d4(a5),d2-d3 ; 0x04B5AA asl.l #3 ; 0x04B5AC asl.l #3 ;
     * 0x04B5AE add.l -$34e4(a5),d2 ; 0x04B5B2 add.l -$34e0(a5),d3 */
    d4 = d0;
    d5 = d1;
    d2 = rd32(m, a5 - 0x34D4u) << 3;
    d3 = rd32(m, a5 - 0x34D0u) << 3;
    d2 += rd32(m, a5 - 0x34E4u);
    d3 += rd32(m, a5 - 0x34E0u);
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    push_long(m, r, 0x04B5BCu);                 /* 0x04B5B6 jsr $a6c2.l */
    Gl_00A6C2(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    /* 0x04B5BC exg.l d0,d4 ; 0x04B5BE exg.l d1,d5 */
    { uint32_t t = d0; d0 = d4; d4 = t; }
    { uint32_t t = d1; d1 = d5; d5 = t; }
    /* 0x04B5C0 movem.l -$33d4(a5),d2-d3 ; 0x04B5C6 asl.l #3 ; 0x04B5C8 asl.l #3 ;
     * 0x04B5CA add.l -$33e4(a5),d2 ; 0x04B5CE add.l -$33e0(a5),d3 */
    d2 = rd32(m, a5 - 0x33D4u) << 3;
    d3 = rd32(m, a5 - 0x33D0u) << 3;
    d2 += rd32(m, a5 - 0x33E4u);
    d3 += rd32(m, a5 - 0x33E0u);
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    push_long(m, r, 0x04B5D8u);                 /* 0x04B5D2 jsr $a6c2.l */
    Gl_00A6C2(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    /* 0x04B5D8 cmp.l d5,d1 ; 0x04B5DA bls $4b5e6 */
    if (d1 > d5) {
        d0 = (d0 & 0xFFFFFF00u) | (d4 & 0x000000FFu);   /* 0x04B5DC */
        d1 = (d1 & 0xFFFF0000u) | (d5 & 0x0000FFFFu);   /* 0x04B5DE */
        a1 = a5 - 0x34ECu;                              /* 0x04B5E0 */
    } else {
        a1 = a5 - 0x33ECu;                              /* 0x04B5E6 */
    }
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x04B5E4 / 0x04B5EA rts */
    return 0;
}

/* ROM 0x03A3B8 */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);                   /* 0x03A3B8 move.l d7,-(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);        /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) == 0u) {                   /* 0x03A3BE bmi $3a3de */
        a1 = 0x00414208u;
        for (d7 = 0x002Fu; ; ) {
            if (rd16(m, a1) == 0u) goto found;
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu) break;
        }
    } else {
        a1 = 0x00418A08u;
        for (d7 = 0x002Fu; ; ) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) goto found;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu) break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

found:
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)((int32_t)(int16_t)r->d[3] * 4)));
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}
