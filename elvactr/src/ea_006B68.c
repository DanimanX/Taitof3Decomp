/* ROM 0x006B68: right-aligned decimal formatter, byte-identical to the live
 * copy at 0x0007A6 (which 0x00073E calls from 0x000722). Frame args:
 * +8 long value, +0xC long destination, +0x10 word fill byte, +0x12 word
 * field width. Divides out the ten-thousands digit, then emits the rest
 * right-aligned: fill bytes for the unused leading positions, then the
 * significant digits with 0x30 ORed in (leading digits stay suppressed and
 * the count starts at 8), then a NUL terminator. */
#include "ea_auto.h"

/* divu.w #divisor,Dn: 32-bit dividend, 16-bit divisor; quotient in the low
 * word, remainder in the high word; Dn is unchanged on overflow (quotient
 * does not fit in 16 bits). */
static void h_divu(uint32_t *dn, uint32_t divisor)
{
    uint32_t d = divisor & 0xFFFFu;
    uint32_t q = *dn / d;
    if (q > 0xFFFFu)
        return;
    *dn = ((*dn % d) << 16) | q;
}

int Ea_006B68(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t entry_sp = r->a[7];
    uint32_t a6, a0, d4, d5, d7;
    uint16_t d3, d2, fill, width;

    /* 0x006B68 link.w a6,#$0 */
    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    /* 0x006B6C movem.l d1-d5/d7/a0,-(a7): A0 goes to the highest slot,
     * D1 to the lowest (predecrement order). */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    d7 = rd32(m, a6 + 0x08u);                    /* 0x006B70 (8,A6) value */
    a0 = rd32(m, a6 + 0x0Cu);                    /* 0x006B74 (0xC,A6) dst */
    fill = rd16(m, a6 + 0x10u);                  /* 0x006B78 (0x10,A6) fill */
    width = rd16(m, a6 + 0x12u);                 /* 0x006B7C (0x12,A6) width */

    h_divu(&d7, 0x2710u);                        /* 0x006B80 divu.w #$2710,d7 */
    d5 = d7 & 0xFFFFu;                           /* 0x006B84 clr.l d5 ; move.w d7,d5 */
    d7 &= 0xFFFF0000u;                           /* 0x006B88 clr.w d7 */
    d7 = (d7 << 16) | (d7 >> 16);                /* 0x006B8A swap d7 */
    d3 = 8;                                      /* 0x006B8C moveq #$8,d3 */
    d4 = 1000;                                   /* 0x006B8E move.l #$3e8,d4 */

    /* 0x006B94: suppress leading zero digits; D3 counts down from 8 and at 4
     * the divisor restarts at 1000 with D7 (the low four digits). */
    for (;;) {
        h_divu(&d5, d4);                         /* 0x006B94 divu.w d4,d5 */
        if ((uint16_t)d5 != 0u)                  /* 0x006B96 bhi 0x6BC4 */
            break;
        if (d3 <= 1)                             /* 0x006B9C ble 0x6BC4 */
            break;
        d3--;                                    /* 0x006BA2 subq.w #1,d3 */
        if (d3 == 4) {                           /* 0x006BA4 bne 0x6BB4 */
            d4 = 1000;                           /* 0x006BAA */
            d5 = d7;                             /* 0x006BB0 */
        } else {
            h_divu(&d4, 10u);                    /* 0x006BB4 divu.w #$a,d4 */
            d4 &= 0xFFFFu;                       /* 0x006BB8 andi.l #$ffff,d4 */
            d5 &= 0xFFFF0000u;                   /* 0x006BBE clr.w d5 */
            d5 = (d5 << 16) | (d5 >> 16);        /* 0x006BC0 swap d5 */
        }
    }

    /* 0x006BC4: pad with the fill byte up to the field width. */
    d2 = (uint16_t)(width - d3);                 /* 0x006BC4 sub.w d3,d2 */
    while ((int16_t)d2 > 0) {                    /* 0x006BC6 ble 0x6BD2 */
        wr8(m, a0, (uint8_t)fill);               /* 0x006BCC move.b d1,(a0)+ */
        a0++;
        d2--;                                    /* 0x006BCE subq.w #1,d2 */
    }

    /* 0x006BD2: emit the significant digits, then the NUL. */
    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 | 0x30u); /* ori.w #$30,d5 */
        wr8(m, a0, (uint8_t)d5);                 /* 0x006BD6 move.b d5,(a0)+ */
        a0++;
        if (d3 <= 1)                             /* 0x006BD8 ble 0x6C02 */
            break;
        d3--;                                    /* 0x006BDE subq.w #1,d3 */
        if (d3 == 4) {                           /* 0x006BE0 bne 0x6BF0 */
            d4 = 1000;                           /* 0x006BE6 */
            d5 = d7;                             /* 0x006BEC */
        } else {
            h_divu(&d4, 10u);                    /* 0x006BF0 divu.w #$a,d4 */
            d4 &= 0xFFFFu;                       /* 0x006BF4 andi.l #$ffff,d4 */
            d5 &= 0xFFFF0000u;                   /* 0x006BFA clr.w d5 */
            d5 = (d5 << 16) | (d5 >> 16);        /* 0x006BFC swap d5 */
        }
        h_divu(&d5, d4);                         /* 0x006BFE divu.w d4,d5 */
    }
    wr8(m, a0, 0u);                              /* 0x006C02 move.b #$0,(a0)+ */
    a0++;

    /* 0x006C06 movem.l (a7)+,d1-d5/d7/a0 ; 0x006C0A unlk a6 ; 0x006C0C rts */
    r->d[1] = rd32(m, a6 - 28u);
    r->d[2] = rd32(m, a6 - 24u);
    r->d[3] = rd32(m, a6 - 20u);
    r->d[4] = rd32(m, a6 - 16u);
    r->d[5] = rd32(m, a6 - 12u);
    r->d[7] = rd32(m, a6 - 8u);
    r->a[0] = rd32(m, a6 - 4u);
    r->a[6] = rd32(m, a6);
    r->a[7] = entry_sp + 4u;
    return 0;
}
