/* ROM 0x0554BA: jump-table case 0 of 0x05544A (the "aim" tail): take D0/D1
 * from A4+0x08/0x0C, optionally bend them by the signed byte A5-0x7F0A when
 * bit 6 of the flags byte A4+0x40 is set, then hand the task to the object
 * allocator 0x03A3B8 with D2 = 0, D3 = 2 (type) and the flag long in D4. */
#include "gl_auto.h"

/* ROM 0x04B590 (0x04B58A is a 6-byte movem.l $8(a4),d0-d1 prefix that falls
 * through into it): pick the closer of two A5 descriptors. */
static int sGl_04B590(const f3mem_t *m, f3regs_t *r);
/* ROM 0x03A3B8: allocate a 0x180-byte task slot (0x414208 up, or 0x418A08
 * down), store D3 as the type word, the ROM long table 0x3904C[D3] in +0x04,
 * D0-D2 in +0x08/+0x0C/+0x10 and D4 in +0x40, and return the slot in A1. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r);

int Gl_0554BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, d3, d4;
    uint32_t d6 = r->d[6], d7 = r->d[7];
    uint32_t a1 = r->a[1];

    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];

    /* 0x0554BA movem.l $8(a4), d0-d1 ; 0x0554C0 bra $554f2 */
    d0 = rd32(m, a4 + 0x08u);
    d1 = rd32(m, a4 + 0x0Cu);

    /* 0x0554F2 btst.b #$6, $40(a4) ; 0x0554F8 beq $5554a */
    if ((rd8(m, a4 + 0x40u) & 0x40u) != 0u) {
        /* 0x0554FA move.l d1, -(a7) ; 0x0554FC move.l d0, d6 ; 0x0554FE move.l d4, d7 */
        push_long(m, r, d1);
        d6 = d0;
        d7 = d4;
        /* 0x055500 jsr $4b58a.l (movem.l $8(a4), d0-d1 ; 0x04B590) */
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
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(uint8_t)((uint8_t)d0 - 0xC0u);
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0xC0u);
            /* 0x055532 subi.b #$c0,d1 ; 0x055536 neg.b d1 ; 0x055538 addi.b #$c0,d1 */
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(uint8_t)((uint8_t)d1 - 0xC0u);
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d1);
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 + 0xC0u);
            /* 0x05553C swap d0 ; 0x05553E lsl.l #8, d1 ; 0x055540 add.l d0, d7 ;
             * 0x055542 add.l d1, d7 */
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
        /* 0x04B5EC lea -$34ec(a5), a1 ; 0x04B5F0 movem.l $18(a1), d2-d3 ;
         * 0x04B5F6 asl.l #3 ; 0x04B5F8 asl.l #3 ; 0x04B5FA add.l $8(a1), d2 ;
         * 0x04B5FE add.l $c(a1), d3 ; 0x04B602 jmp $a6c2.l */
        a1 = a5 - 0x34ECu;
        d2 = rd32(m, a1 + 0x18u) << 3;
        d3 = rd32(m, a1 + 0x1Cu) << 3;
        d2 += rd32(m, a1 + 0x08u);
        d3 += rd32(m, a1 + 0x0Cu);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[1] = a1;
        Gl_00A6C2(m, r);
        return 0;
    }
    /* 0x04B59A btst.b #0, d2 ; 0x04B59E beq */
    if ((d2 & 0x01u) == 0u) {
        /* 0x04B608 lea -$33ec(a5), a1 ; 0x04B60C movem.l $18(a1), d2-d3 ;
         * 0x04B612 asl.l #3 ; 0x04B614 asl.l #3 ; 0x04B616 add.l $8(a1), d2 ;
         * 0x04B61A add.l $c(a1), d3 ; 0x04B61E jmp $a6c2.l */
        a1 = a5 - 0x33ECu;
        d2 = rd32(m, a1 + 0x18u) << 3;
        d3 = rd32(m, a1 + 0x1Cu) << 3;
        d2 += rd32(m, a1 + 0x08u);
        d3 += rd32(m, a1 + 0x0Cu);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[1] = a1;
        Gl_00A6C2(m, r);
        return 0;
    }
    /* 0x04B5A0 move.l d0, d4 ; 0x04B5A2 move.l d1, d5 ;
     * 0x04B5A4 movem.l -$34d4(a5), d2-d3 ; 0x04B5AA asl.l #3 ; 0x04B5AC asl.l #3 ;
     * 0x04B5AE add.l -$34e4(a5), d2 ; 0x04B5B2 add.l -$34e0(a5), d3 */
    d4 = d0;
    d5 = d1;
    d2 = rd32(m, a5 - 0x34D4u) << 3;
    d3 = rd32(m, a5 - 0x34D0u) << 3;
    d2 += rd32(m, a5 - 0x34E4u);
    d3 += rd32(m, a5 - 0x34E0u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    push_long(m, r, 0x04B5BCu);                 /* 0x04B5B6 jsr $a6c2.l */
    Gl_00A6C2(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    /* 0x04B5BC exg.l d0, d4 ; 0x04B5BE exg.l d1, d5 */
    { uint32_t t = d0; d0 = d4; d4 = t; }
    { uint32_t t = d1; d1 = d5; d5 = t; }
    /* 0x04B5C0 movem.l -$33d4(a5), d2-d3 ; 0x04B5C6 asl.l #3 ; 0x04B5C8 asl.l #3 ;
     * 0x04B5CA add.l -$33e4(a5), d2 ; 0x04B5CE add.l -$33e0(a5), d3 */
    d2 = rd32(m, a5 - 0x33D4u) << 3;
    d3 = rd32(m, a5 - 0x33D0u) << 3;
    d2 += rd32(m, a5 - 0x33E4u);
    d3 += rd32(m, a5 - 0x33E0u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    push_long(m, r, 0x04B5D8u);                 /* 0x04B5D2 jsr $a6c2.l */
    Gl_00A6C2(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    /* 0x04B5D8 cmp.l d5, d1 ; 0x04B5DA bls $4b5e6 */
    if (d1 > d5) {
        d0 = (d0 & 0xFFFFFF00u) | (d4 & 0x000000FFu);   /* 0x04B5DC move.b d4, d0 */
        d1 = (d1 & 0xFFFF0000u) | (d5 & 0x0000FFFFu);   /* 0x04B5DE move.w d5, d1 */
        a1 = a5 - 0x34ECu;                              /* 0x04B5E0 */
    } else {
        a1 = a5 - 0x33ECu;                              /* 0x04B5E6 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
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

    push_long(m, r, r->d[7]);                   /* 0x03A3B8 move.l d7, -(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);        /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) == 0u) {                   /* 0x03A3BE bmi $3a3de */
        /* 0x03A3C0 lea $414208.l, a1 ; 0x03A3C6 move.w #$2f, d7 */
        a1 = 0x00414208u;
        for (d7 = 0x002Fu; ; ) {
            if (rd16(m, a1) == 0u) {            /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq */
                goto found;
            }
            a1 += 0x180u;                       /* 0x03A3CE */
            d7 = (uint16_t)(d7 - 1u);           /* 0x03A3D2 dbra */
            if (d7 == 0xFFFFu) {
                break;
            }
        }
    } else {
        /* 0x03A3DE lea $418a08.l, a1 ; 0x03A3E4 move.w #$2f, d7 */
        a1 = 0x00418A08u;
        for (d7 = 0x002Fu; ; ) {
            a1 -= 0x180u;                       /* 0x03A3E8 lea -$180(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A3EC tst.w (a1) ; 0x03A3EE beq */
                goto found;
            }
            d7 = (uint16_t)(d7 - 1u);           /* 0x03A3F0 dbra */
            if (d7 == 0xFFFFu) {
                break;
            }
        }
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A3D6 / 0x03A3F4 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[1] = 0u;                               /* 0x03A3D8 / 0x03A3F6 suba.l a1, a1 */
    r->a[7] += 4u;                              /* 0x03A3DC / 0x03A3FA rts */
    return 0;

found:
    /* 0x03A3FC move.w d3, (a1) ; 0x03A3FE move.l $ec4c(a16,d3.w*4), $4(a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)((int32_t)(int16_t)r->d[3] * 4)));
    /* 0x03A406 movem.l d0-d2, $8(a1) ; 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) ; 0x03A414 clr.w $34(a1) ; 0x03A418 clr.w $3a(a1) ;
     * 0x03A41C move.w #$7ff, $24(a1) ; 0x03A422 move.w #$7ff, $26(a1) */
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                               /* 0x03A42A tst.l a1 */
    r->a[7] += 4u;                              /* 0x03A42C rts */
    return 0;
}
