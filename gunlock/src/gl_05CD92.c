/* ROM 0x05CD92: tick the eight 0x10-byte effect slots based at A4+0x80. Each
 * live slot (nonzero lead byte) advances its own step counter, looks the new
 * step up in the word table at 0x5CE08 (a negative entry retires the slot),
 * integrates its 16-bit velocity into the 32-bit position, and hands the
 * position, the perspective divisor from A4+0x10, the sprite descriptor at
 * 0xC2A2C and the (byte+8)>>4 intensity to Gl_02A04E. */
#include "gl_auto.h"

int Gl_05CD92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4, d5;
    uint32_t a0;
    uint16_t w;

    /* 0x05CD92 lea.l $80(a4),a3 ; 0x05CD96 moveq #$7,d7 */
    r->a[3] = r->a[4] + 0x80u;
    r->d[7] = 7u;

    for (;;) {
        /* 0x05CD98 tst.b (a3) ; 0x05CD9A beq.b $5cdfe */
        if (rd8(m, r->a[3]) != 0u) {
            /* 0x05CD9C addq.w #$1,$2(a3) ; 0x05CDA0 move.w $2(a3),d5 */
            w = (uint16_t)(rd16(m, r->a[3] + 2u) + 1u);
            wr16(m, r->a[3] + 2u, w);
            /* 0x05CDA4 move.w $5ce08(pc,d5.w*2),d5 — word step table at 0x5ce08 */
            d5 = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x0005CE08u + (uint32_t)w * 2u);
            /* 0x05CDA8 nop ; 0x05CDAA bpl.b $5cdb0 */
            if (d5 & 0x8000u) {
                wr8(m, r->a[3], 0u);                /* 0x05CDAC clr.b (a3) */
            } else {
                /* 0x05CDB0 movem.l $4(a3),d0-d1 */
                d0 = rd32(m, r->a[3] + 4u);
                d1 = rd32(m, r->a[3] + 8u);
                /* 0x05CDB6 movem.w $c(a3),d2-d3 (sign-extended) */
                d2 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0xCu);
                d3 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 0xEu);
                /* 0x05CDBC ext.l d2 ; 0x05CDBE ext.l d3 */
                d2 = (uint32_t)(int32_t)(int16_t)(uint16_t)d2;
                d3 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;
                /* 0x05CDC0 add.l d2,d0 ; 0x05CDC2 add.l d3,d1 ; 0x05CDC4 add.l -$294c(a5),d1 */
                d0 += d2;
                d1 += d3;
                d1 += rd32(m, a5 - 0x294Cu);
                /* 0x05CDC8 movem.l d0-d1,$4(a3) */
                wr32(m, r->a[3] + 4u, d0);
                wr32(m, r->a[3] + 8u, d1);
                /* 0x05CDCE move.l $10(a4),d2 ; 0x05CDD2 addi.w #$100,d2 */
                d2 = rd32(m, r->a[4] + 0x10u);
                d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u);
                /* 0x05CDD6 moveq #$36,d3 ; 0x05CDD8 lea.l $c2a2c.l,a0 */
                d3 = 0x36u;
                a0 = 0x000C2A2Cu;
                /* 0x05CDDE add.w d5,d5 ; 0x05CDE0 move.w d5,d4 ; 0x05CDE2 add.w d5,d5
                 * ; 0x05CDE4 add.w d4,d5 ; 0x05CDE6 lsl.w #$4,d5 ; 0x05CDE8 adda.w d5,a0 */
                d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 * 2u);
                d4 = (d4 & 0xFFFF0000u) | (uint16_t)d5;
                d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 * 2u);
                d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 + (uint16_t)d4);
                d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 << 4);
                a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d5;
                /* 0x05CDEA moveq #$0,d5 ; 0x05CDEC move.b $1(a3),d5
                 * ; 0x05CDF0 addi.b #$8,d5 ; 0x05CDF4 lsr.b #$4,d5 */
                d5 = (uint32_t)rd8(m, r->a[3] + 1u);
                d5 = (d5 + 8u) & 0xFFu;
                d5 = (d5 >> 4) & 0x0Fu;
                /* 0x05CDF6 moveq #$55,d4 ; 0x05CDF8 jsr $2a04e.l */
                d4 = 0x55u;
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
                r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
                r->a[0] = a0;
                push_long(m, r, 0x0005CDFEu);
                if (Gl_02A04E(m, r) < 0)
                    return -1;
            }
        }
        /* 0x05CDFE lea.l $10(a3),a3 ; 0x05CE02 dbra d7,$5cd98 */
        r->a[3] += 0x10u;
        w = (uint16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu)
            break;
    }

    /* 0x05CE06 rts */
    r->a[7] += 4u;
    return 0;
}
