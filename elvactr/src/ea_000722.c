/* ROM 0x000722: print a decimal number of A6+0xC digits into the console
 * buffer at A5-0x7F7C with 0x7A6, then feed the resulting digit characters
 * through the ring-buffer putter 0x77C one 2-digit group at a time:
 *
 *   000722  link a6,#0 ; movem.l D2,-(A7)
 *   00072A  push (0x7A6) *(A6+8) [long], A5-0x7F7C, 0x30, (A6+0xC)*2
 *   00073E  bsr 0x7A6 ; lea $c(A7),A7
 *   000746  A0 = A5-0x7F7C ; D2 = (A6+0xC) - 1
 *   000750  per group: D0.b = ((A0)+ - '0')<<4 | ((A0)+ - '0')
 *           push A0, push D0.b ; bsr 0x77C ; pop ; dbra D2
 *   000774  movem.l (A7)+,D2 ; unlk a6 ; rts
 */
#include "ea_auto.h"

/* word writes to a data register keep its high half. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* unsigned 32/16 division: quotient in the low word, remainder in the high
 * word; on overflow the register is left unchanged. */
static uint32_t divu_w(uint32_t v, uint16_t d)
{
    uint32_t q = v / (uint32_t)d;

    if (q > 0xFFFFu)
        return v;
    return ((v % (uint32_t)d) << 16) | q;
}

/* ROM 0x00077C: append one byte to the console ring buffer at A5-0x8000
 * (write index A5-0x7F80, read index A5-0x7F7E); D0 = 1 when it was stored,
 * 0 when the buffer is full. */
static void h_00077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                 /* 0x00077C lea -$8000(a5),A0 */
    uint32_t d0 = wset(r->d[0], rd16(m, a5 - 0x7F80u)); /* 0x000780 */
    uint8_t b = rd8(m, r->a[7] + 4u);           /* 0x000784 $4(a7) */

    wr8(m, a0 + (uint16_t)d0, b);               /* 0x000784 move.b */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x00078A addq.w #1 */
    if ((uint16_t)d0 == 0x0080u)                /* 0x00078C cmpi.w #$80 ; bne */
        d0 = 0u;                                /* 0x000792 moveq #0,D0 (wraps) */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F7Eu)) { /* 0x000794 cmp.w ; 0x000798 bne */
        r->d[0] = 0u;                           /* 0x00079A moveq #0,D0 */
        r->a[0] = a0;
        r->a[7] += 4u;                          /* 0x0007A4 rts */
        return;
    }
    wr16(m, a5 - 0x7F80u, (uint16_t)d0);        /* 0x00079E */
    r->d[0] = 1u;                               /* 0x0007A2 moveq #1,D0 */
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0007A4 rts */
}

/* ROM 0x0007A6: format *(A6+8) as a decimal string into *(A6+0xC), padding
 * with the char at A6+0x10 so that it occupies at least (A6+0x12) columns.
 * Leading zeroes are suppressed by walking the digit weights
 * 1000,100,10,1 and then 1000,100,10,1 again for the low four digits. */
static void h_0007A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[7] - 4u;                 /* 0x0007A6 link a6,#0 */
    uint32_t d7, d1, d2, d3, d4, d5, a0;

    d7 = rd32(m, a6 + 0x08u);                   /* 0x0007AE */
    a0 = rd32(m, a6 + 0x0Cu);                   /* 0x0007B2 */
    d1 = rd16(m, a6 + 0x10u);                   /* 0x0007B6 */
    d2 = rd16(m, a6 + 0x12u);                   /* 0x0007BA */

    d7 = divu_w(d7, 0x2710u);                   /* 0x0007BE divu.w #$2710,D7 */
    d5 = d7 & 0xFFFFu;                          /* 0x0007C2 clr.l D5 ; 0x0007C4 */
    d7 = (d7 & 0xFFFF0000u);                    /* 0x0007C6 clr.w D7 */
    d7 = (d7 << 16) | (d7 >> 16);               /* 0x0007C8 swap D7 */
    d3 = 8u;                                    /* 0x0007CA moveq #8,D3 */
    d4 = 0x03E8u;                               /* 0x0007CC move.l #$3e8,D4 */

    for (;;) {
        d5 = divu_w(d5, (uint16_t)d4);          /* 0x0007D2 divu.w D4,D5 */
        if ((uint16_t)d5 == 0u && (int16_t)d3 > 1) { /* 0x0007D4 bhi ; 0x0007DA ble */
            d3 = (uint16_t)(d3 - 1u);           /* 0x0007E0 subq.w #1,D3 */
            if (d3 == 4u) {                     /* 0x0007E2 cmpi.w #4 */
                d4 = 0x03E8u;                   /* 0x0007E8 */
                d5 = d7;                        /* 0x0007EE move.l D7,D5 */
            } else {
                d4 = divu_w(d4, 0x000Au) & 0xFFFFu; /* 0x0007F2 divu.w #$a,D4 */
                d4 = d4 & 0xFFFFu;              /* 0x0007F6 andi.l #$ffff */
                d5 = (d5 >> 16) & 0xFFFFu;      /* 0x0007FC clr.w D5 ; 0x0007FE swap */
            }
            continue;
        }

        d2 = (uint16_t)(d2 - d3);               /* 0x000802 sub.w D3,D2 */
        while ((int16_t)d2 > 0) {               /* 0x000804 cmpi.w #0 ; ble */
            wr8(m, a0, (uint8_t)d1);            /* 0x00080A move.b D1,(A0)+ */
            a0 += 1u;
            d2 = (uint16_t)(d2 - 1u);           /* 0x00080C subq.w #1,D2 */
        }

        for (;;) {
            d5 = wset(d5, (uint16_t)((uint16_t)d5 | 0x0030u)); /* 0x000810 ori.w */
            wr8(m, a0, (uint8_t)d5);            /* 0x000814 move.b D5,(A0)+ */
            a0 += 1u;
            if ((int16_t)d3 <= 1) {             /* 0x000816 cmpi.w #1 ; ble */
                wr8(m, a0, 0u);                 /* 0x000840 move.b #0,(A0)+ */
                a0 += 1u;
                r->a[7] += 4u;                  /* 0x00084A rts */
                return;
            }
            d3 = (uint16_t)(d3 - 1u);           /* 0x00081C subq.w #1,D3 */
            if (d3 == 4u) {                     /* 0x00081E cmpi.w #4 */
                d4 = 0x03E8u;                   /* 0x000824 */
                d5 = d7;                        /* 0x00082A move.l D7,D5 */
            } else {
                d4 = divu_w(d4, 0x000Au) & 0xFFFFu; /* 0x00082E divu.w #$a,D4 */
                d4 = d4 & 0xFFFFu;              /* 0x000832 andi.l #$ffff */
                d5 = (d5 >> 16) & 0xFFFFu;      /* 0x000838 clr.w D5 ; 0x00083A swap */
            }
            d5 = divu_w(d5, (uint16_t)d4);      /* 0x00083C divu.w D4,D5 */
        }
    }
}

int Ea_000722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6, a0;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];

    /* 0x000722 link a6,#0 */
    wr32(m, sp - 4u, r->a[6]);
    a6 = sp - 4u;
    r->a[6] = a6;
    r->a[7] = a6;

    /* 0x000726 movem.l D2,-(A7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], d2);

    d0 = wset(d0, (uint16_t)(rd16(m, a6 + 0x0Cu) << 1)); /* 0x00072A/0x00072E */

    r->a[7] -= 2u;                              /* 0x000730 move.w D0,-(A7) */
    wr16(m, r->a[7], (uint16_t)d0);
    r->a[7] -= 2u;                              /* 0x000732 move.w #$30,-(A7) */
    wr16(m, r->a[7], 0x0030u);
    r->a[7] -= 4u;                              /* 0x000736 lea -$7f7c(a5),A0 ; pea */
    wr32(m, r->a[7], a5 - 0x7F7Cu);
    r->a[7] -= 4u;                              /* 0x00073A move.l $8(a6),-(A7) */
    wr32(m, r->a[7], rd32(m, a6 + 0x08u));

    push_long(m, r, 0x00000742u);               /* 0x00073E bsr $7a6 */
    h_0007A6(m, r);

    r->a[7] += 12u;                             /* 0x000742 lea $c(A7),A7 */

    a0 = a5 - 0x7F7Cu;                          /* 0x000746 lea -$7f7c(a5),A0 */
    d2 = wset(d2, (uint16_t)(rd16(m, a6 + 0x0Cu) - 1u)); /* 0x00074A/0x00074E */

    for (;;) {
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);   /* 0x000750 move.b (A0)+,D0 */
        a0 += 1u;
        d0 = (d0 & 0xFFFFFF00u) |
             (uint8_t)((uint8_t)d0 - 0x30u);    /* 0x000752 subi.b #$30,D0 */
        d0 = (d0 & 0xFFFFFF00u) |
             (uint8_t)((uint8_t)d0 << 4);       /* 0x000756 asl.b #4,D0 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a0);   /* 0x000758 move.b (A0)+,D1 */
        a0 += 1u;
        d1 = (d1 & 0xFFFFFF00u) |
             (uint8_t)((uint8_t)d1 - 0x30u);    /* 0x00075A subi.b #$30,D1 */
        d0 = (d0 & 0xFFFFFF00u) |
             (uint8_t)((uint8_t)d0 | (uint8_t)d1); /* 0x00075E or.b D1,D0 */
        r->d[0] = d0;
        r->d[1] = d1;

        r->a[7] -= 4u;                          /* 0x000760 movem.l A0,-(A7) */
        wr32(m, r->a[7], a0);
        r->a[7] -= 2u;                          /* 0x000764 move.b D0,-(A7) */
        wr8(m, r->a[7], (uint8_t)d0);

        push_long(m, r, 0x0000076Au);           /* 0x000766 bsr $77c */
        h_00077C(m, r);

        r->a[7] += 2u;                          /* 0x00076A addq.l #2,A7 */
        a0 = rd32(m, r->a[7]);                  /* 0x00076C movem.l (A7)+,A0 */
        r->a[7] += 4u;
        d0 = r->d[0];                           /* 0x00077C leaves D0 = 0/1 */

        d2 = wset(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x000770 dbra D2 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    d2 = rd32(m, r->a[7]);                      /* 0x000774 movem.l (A7)+,D2 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, a6);                      /* 0x000778 unlk a6 */
    r->a[7] = a6 + 4u;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00077A rts */
    return 0;
}
