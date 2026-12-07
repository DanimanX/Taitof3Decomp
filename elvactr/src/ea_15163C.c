/* ROM 0x15163C: initialize and update a sprite/object field based on arguments from A6 */
#include "ea_auto.h"

int Ea_15163C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6], d7 = r->d[7];

    /* 0x15163C link.w a6, #$0 */
    r->a[7] -= 4;
    wr32(m, r->a[7], a6);
    a6 = r->a[7];

    /* 0x151640 movem.l d0-d7, -(a7) */
    r->a[7] -= 32;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, d5);
    wr32(m, r->a[7] + 24u, d6);
    wr32(m, r->a[7] + 28u, d7);

    /* 0x151644 movea.l $8(a6), a0 */
    a0 = rd32(m, a6 + 8);

    /* 0x151648 adda.w -$7ec0(a5), a0 */
    a0 += (int16_t)rd16(m, a5 - 0x7ec0);

    /* 0x15164C move.w $c(a6), d7 */
    d7 = (uint16_t)rd16(m, a6 + 12);

    /* 0x151650 move.w $e(a6), d6 */
    d6 = (uint16_t)rd16(m, a6 + 14);

    /* 0x151654 move.l $10(a6), $48cc(a5) */
    wr32(m, a5 + 0x48cc, rd32(m, a6 + 16));

    /* 0x15165A move.l $14(a6), d3 */
    d3 = rd32(m, a6 + 20);

    /* 0x15165E move.l $18(a6), d4 */
    d4 = rd32(m, a6 + 24);

    /* 0x151662 tst.w -$7ec2(a5) */
    /* 0x151666 beq.w $151672 */
    if ((uint16_t)rd16(m, a5 - 0x7ec2) != 0) {
        /* 0x15166A neg.l $48cc(a5) */
        wr32(m, a5 + 0x48cc, (uint32_t)(-(int32_t)rd32(m, a5 + 0x48cc)));
        /* 0x15166E neg.l d3 */
        d3 = (uint32_t)(-(int32_t)d3);
        /* 0x151670 neg.l d4 */
        d4 = (uint32_t)(-(int32_t)d4);
    }

    /* 0x151672 move.w #$1, d5 */
    d5 = 1;

    /* 0x151676 cmp.w d6, d7 */
    /* 0x151678 ble.w $15167e */
    if ((int16_t)d7 > (int16_t)d6) {
        /* 0x15167C neg.w d5 */
        d5 = (uint16_t)(-(int16_t)d5);
    }

    do {
        /* 0x15167E move.w $48cc(a5), d2 */
        d2 = (uint16_t)rd16(m, a5 + 0x48cc);

        /* 0x151682 move.w (a0, d7.w * 2), d0 */
        d0 = (uint16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d7 * 2));

        /* 0x151686 bfins d2, d0{23:9} */
        d0 = (d0 & ~0x1FFu) | (d2 & 0x1FFu);

        /* 0x15168A move.w d0, (a0, d7.w * 2) */
        wr16(m, a0 + (uint32_t)((int32_t)(int16_t)d7 * 2), (uint16_t)d0);

        /* 0x15168E add.l d4, d3 */
        d3 += d4;

        /* 0x151690 move.l d3, d0 */
        d0 = d3;

        /* 0x151692 add.l d0, $48cc(a5) */
        wr32(m, a5 + 0x48cc, rd32(m, a5 + 0x48cc) + d0);

        /* 0x151696 add.w d5, d7 */
        d7 = (uint16_t)(d7 + d5);

        /* 0x151698 tst.w d5 */
        /* 0x15169A bpl.w $1516a6 */
        if ((int16_t)d5 >= 0) {
            /* 0x1516A6 cmp.w d6, d7 */
            /* 0x1516A8 ble.b $15167e */
            if ((int16_t)d7 > (int16_t)d6) break;
        } else {
            /* 0x15169E cmp.w d7, d6 */
            /* 0x1516A0 ble.b $15167e */
            if ((int16_t)d7 < (int16_t)d6) break;
        }
    } while (1);

    /* 0x1516AA movem.l (a7)+, d0-d7 */
    d0 = rd32(m, r->a[7] + 0u);
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    d3 = rd32(m, r->a[7] + 12u);
    d4 = rd32(m, r->a[7] + 16u);
    d5 = rd32(m, r->a[7] + 20u);
    d6 = rd32(m, r->a[7] + 24u);
    d7 = rd32(m, r->a[7] + 28u);
    r->a[7] += 32;

    /* 0x1516AE unlk a6 */
    r->a[7] = a6;
    a6 = rd32(m, r->a[7]);
    r->a[7] += 4;

    /* 0x1516B0 rts */
    r->a[7] += 4;

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[6] = a6;
    return 0;
}
