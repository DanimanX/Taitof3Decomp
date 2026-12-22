/* ROM 0x0977B0: format an unsigned 32-bit integer (D7) into a decimal ASCII string at A0,
 * writing (D2 - D3) digit characters followed by a null terminator. */
#include "kk_auto.h"

int Kk_0977B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d1, d2, d3, d4, d5, d7, a0;
    uint32_t old_a6;

    /* 0977B0: link.w a6, #$0 */
    old_a6 = a6;
    a6 = sp - 4;
    wr32(m, a6, old_a6);
    r->a[6] = a6;
    sp = a6;

    /* 0977B4: movem.l d1-d5/d7/a0, -(a7) */
    d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; d7 = r->d[7]; a0 = r->a[0];
    sp -= 28;
    wr32(m, sp +  0, d1);
    wr32(m, sp +  4, d2);
    wr32(m, sp +  8, d3);
    wr32(m, sp + 12, d4);
    wr32(m, sp + 16, d5);
    wr32(m, sp + 20, d7);
    wr32(m, sp + 24, a0);

    /* 0977B8: move.l $8(a6), d7 */
    d7 = rd32(m, a6 + 8);
    /* 0977BC: movea.l $c(a6), a0 */
    a0 = rd32(m, a6 + 12);
    /* 0977C0: move.w $10(a6), d1 */
    d1 = rd16(m, a6 + 16);
    /* 0977C4: move.w $12(a6), d2 */
    d2 = rd16(m, a6 + 18);

    /* 0977C8: divu.w #$2710, d7 */
    {
        uint32_t dividend = d7;
        uint16_t divisor = 0x2710;
        uint32_t q = dividend / divisor;
        uint32_t rem = dividend % divisor;
        if (q <= 0xFFFF) d7 = (rem << 16) | q;
    }

    /* 0977CC: clr.l d5 */
    d5 = 0;
    /* 0977CE: move.w d7, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)d7;
    /* 0977D0: clr.w d7 */
    d7 &= 0xFFFF0000u;
    /* 0977D2: swap d7 */
    d7 = (d7 << 16) | (d7 >> 16);

    /* 0977D4: moveq #$8, d3 */
    d3 = 8;
    /* 0977D6: move.l #$3e8, d4 */
    d4 = 0x3E8;

    /* Loop at 0977DC */
    for (;;) {
        /* 0977DC: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 0977DE: cmpi.w #$0, d5 */
        /* 0977E2: bhi.b $9780c */
        if ((uint16_t)d5 > 0) goto done_digits;
        /* 0977E4: cmpi.w #$1, d3 */
        /* 0977E8: ble.b $9780c */
        if ((int16_t)d3 <= 1) goto done_digits;
        /* 0977EA: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 0977EC: cmpi.w #$4, d3 */
        /* 0977F0: bne.b $977fc */
        if ((uint16_t)d3 != 4) goto path_div10;
        /* 0977F2: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 0977F8: move.l d7, d5 */
        d5 = d7;
        /* 0x0977FA bra.b $977dc */
        continue;

    path_div10:
        /* 0977FC: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 097800: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097806: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097808: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);
        /* 0x09780A bra.b $977dc */
        continue;
    }

done_digits:
    /* 09780C: sub.w d3, d2 */
    d2 = (uint16_t)(d2 - d3);
    /* Loop at 09780E */
    for (;;) {
        /* 09780E: cmpi.w #$0, d2 */
        /* 097812: ble.b $9781a */
        if ((int16_t)d2 <= 0) break;
        /* 097814: move.b d1, (a0)+ */
        wr8(m, a0, (uint8_t)d1);
        a0 = (a0 + 1) & 0xFFFFFFFF;
        /* 097816: subq.w #$1, d2 */
        d2 = (uint16_t)(d2 - 1);
        /* 097818: bra.b $9780e */
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Second digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path2_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div2;

    path2_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div2:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Third digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path3_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div3;

    path3_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div3:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Fourth digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path4_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div4;

    path4_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div4:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Fifth digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path5_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div5;

    path5_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div5:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Sixth digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path6_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div6;

    path6_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div6:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Seventh digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path7_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div7;

    path7_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div7:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 097820: cmpi.w #$1, d3 */
    /* 097824: ble.b $9784a */
    if ((int16_t)d3 <= 1) goto write_null;

    /* Eighth digit-extraction loop */
    for (;;) {
        /* 097826: subq.w #$1, d3 */
        d3 = (uint16_t)(d3 - 1);
        /* 097828: cmpi.w #$4, d3 */
        /* 09782C: bne.b $97838 */
        if ((uint16_t)d3 != 4) goto path8_div10;
        /* 09782E: move.l #$3e8, d4 */
        d4 = 0x3E8;
        /* 097834: move.l d7, d5 */
        d5 = d7;
        /* 097836: bra.b $97846 */
        goto div8;

    path8_div10:
        /* 097838: divu.w #$a, d4 */
        {
            uint32_t dividend = d4;
            uint16_t divisor = 10;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d4 = (rem << 16) | q;
        }
        /* 09783C: andi.l #$ffff, d4 */
        d4 &= 0xFFFF;
        /* 097842: clr.w d5 */
        d5 &= 0xFFFF0000u;
        /* 097844: swap d5 */
        d5 = (d5 << 16) | (d5 >> 16);

    div8:
        /* 097846: divu.w d4, d5 */
        {
            uint32_t dividend = d5;
            uint16_t divisor = (uint16_t)d4;
            uint32_t q = dividend / divisor;
            uint32_t rem = dividend % divisor;
            if (q <= 0xFFFF) d5 = (rem << 16) | q;
        }
        /* 097848: bra.b $9781a */
        break;
    }

    /* 09781A: ori.w #$30, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x30);
    /* 09781E: move.b d5, (a0)+ */
    wr8(m, a0, (uint8_t)d5);
    a0 = (a0 + 1) & 0xFFFFFFFF;

write_null:
    /* 09784A: move.b #$0, (a0)+ */
    wr8(m, a0, 0);
    a0 = (a0 + 1) & 0xFFFFFFFF;

    /* 09784E: movem.l (a7)+, d1-d5/d7/a0 */
    d1 = rd32(m, sp +  0);
    d2 = rd32(m, sp +  4);
    d3 = rd32(m, sp +  8);
    d4 = rd32(m, sp + 12);
    d5 = rd32(m, sp + 16);
    d7 = rd32(m, sp + 20);
    a0 = rd32(m, sp + 24);
    sp += 28;

    /* 097852: unlk a6 */
    r->a[6] = rd32(m, a6);
    sp = a6 + 4;

    /* 097854: rts */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] = sp + 4;
    return 0;
}
