/* ROM 0x09ACFC: initialise the object's motion fields (+0x18..+0x2C, +0x46,
 * +0x36, +0x24/+0x26, clears +0x64), then convert the raw spawn position
 * (+0x08/+0x14) into screen coordinates through 0x02A12C and store them at
 * +0x44/+0x48..+0x4A before arming state 0x09AD60. With $43(a4) set it jumps
 * straight to 0x09AEA2 instead. */
#include "gl_auto.h"

/* ROM 0x02A12C: divide D0 and D1 by the 16-bit scale at A5-0x40FC (D1 after
 * subtracting the A5-0x4100 long), leaving quotient/remainder in the low/high
 * words, and load the D4 low byte from the 0x2EE74 table. */
static int sGl_02A12C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2 = rd16(m, a5 - 0x40FCu);                /* 0x02A12C move.w -$40fc(a5),d2 */
    int16_t sdiv = (int16_t)d2;
    int32_t q, rem;

    /* 0x02A130 divs.w d2,d0 */
    q = (int32_t)r->d[0] / sdiv;
    rem = (int32_t)r->d[0] % sdiv;
    if (q >= -32768 && q <= 32767)
        r->d[0] = ((uint32_t)rem << 16) | (uint16_t)q;

    r->d[1] -= rd32(m, a5 - 0x4100u);                   /* 0x02A132 sub.l -$4100(a5),d1 */
    /* 0x02A136 divs.w d2,d1 */
    q = (int32_t)r->d[1] / sdiv;
    rem = (int32_t)r->d[1] % sdiv;
    if (q >= -32768 && q <= 32767)
        r->d[1] = ((uint32_t)rem << 16) | (uint16_t)q;

    /* 0x02A138 move.b $4d3a(a16,d2.w),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int16_t)d2);
    r->a[7] += 4u;                                      /* 0x02A13E rts */
    return 0;
}

int Gl_09ACFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x46u, 0x0024u);                       /* 0x09ACFC move.w #$24,$46(a4) */
    wr16(m, a4 + 0x36u, 0x0085u);                       /* 0x09AD02 move.w #$85,$36(a4) */
    wr32(m, a4 + 0x64u, 0u);                            /* 0x09AD08 clr.l $64(a4) */
    wr32(m, a4 + 0x28u, 0x00001C00u);                   /* 0x09AD0C move.l #$1c00,$28(a4) */
    wr32(m, a4 + 0x2Cu, 0x00001800u);                   /* 0x09AD14 move.l #$1800,$2c(a4) */
    r->d[0] = 0u;                                       /* 0x09AD1C moveq #$0,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                       /* 0x09AD1E move.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a5 - 0x294Cu));         /* 0x09AD22 move.l -$294c(a5),$1c(a4) */
    wr32(m, a4 + 0x20u, r->d[0]);                       /* 0x09AD28 move.l d0,$20(a4) */
    wr16(m, a4 + 0x24u, 0x0200u);                       /* 0x09AD2C move.w #$200,$24(a4) */
    wr16(m, a4 + 0x26u, 0x0200u);                       /* 0x09AD32 move.w #$200,$26(a4) */

    /* 0x09AD38 tst.b $43(a4) ; 0x09AD3C bne.w $9aea2 */
    if (rd8(m, a4 + 0x43u) != 0u)
        return Gl_09AEA2(m, r);                         /* tail jump */

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x09AD40 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                      /* 0x09AD44 move.l $14(a4),d1 */
    push_long(m, r, 0x0009AD4Eu);                       /* 0x09AD48 jsr $2a12c.l */
    if (sGl_02A12C(m, r) < 0) return -1;

    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);             /* 0x09AD4E move.w d4,$44(a4) */
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);             /* 0x09AD52 movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    wr32(m, a4 + 0x04u, 0x0009AD60u);                   /* 0x09AD58 move.l #$9ad60,$4(a4) */

    return Gl_09AD60(m, r);                             /* falls into 0x09AD60 */
}
