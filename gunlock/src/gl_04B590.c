/* ROM 0x04B590: compare two points given in the packed 16.16 form (D0, D1) and
 * in the two object/segment descriptors at A5-0x34D4 / A5-0x33D4 (each scaled
 * by 8 and biased by A5-0x34E4/-0x34E0 resp. -0x33E4/-0x33E0), project both
 * through 0x00A6C2 and return the nearer/valid pair.  A1 is set to the winning
 * descriptor (A5-0x34EC or A5-0x33EC).  The low flag byte A5-0x34EF selects
 * the single-descriptor fast paths, which tail-call 0x00A6C2. */
#include "gl_auto.h"

int Gl_04B590(const f3mem_t *m, f3regs_t *r)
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
     * 0x04B5A4 movem.l -$34d4(a5), d2-d3 ; 0x04B5AA asl.l #3, d2 ; 0x04B5AC asl.l #3, d3 ;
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

    /* 0x04B5C0 movem.l -$33d4(a5), d2-d3 ; 0x04B5C6 asl.l #3, d2 ; 0x04B5C8 asl.l #3, d3 ;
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
        /* 0x04B5DC move.b d4, d0 ; 0x04B5DE move.w d5, d1 ; 0x04B5E0 lea -$34ec(a5), a1 */
        d0 = (d0 & 0xFFFFFF00u) | (d4 & 0x000000FFu);
        d1 = (d1 & 0xFFFF0000u) | (d5 & 0x0000FFFFu);
        a1 = a5 - 0x34ECu;
    } else {
        a1 = a5 - 0x33ECu;                      /* 0x04B5E6 lea -$33ec(a5), a1 */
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
