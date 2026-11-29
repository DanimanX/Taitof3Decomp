/* ROM 0x004356: proximity probe for the two player slots.  For each slot whose
 * enable bit is set in the byte at A5-0x6105 (0x401EFB) it reads the slot's
 * x/y words, scans the 16-object table at A5-0x6070 for the nearest live
 * object, and when the offset along the second axis is <= 0x16 (after taking
 * the absolute value) sets the slot's flag word (slot+0x846) to 1.
 *
 *   004356  btst.b #0,A5-0x6105 ; beq  004382
 *   00435E  A1 = A5-0x842 ; scan ; |D0| <= 0x16 ? A1+0x846 = 1
 *   004382  btst.b #1,A5-0x6105 ; beq  0043B0
 *   00438A  A1 = A5+0x9A  ; scan ; |D0| <= 0x16 ? A1+0x846 = 1
 *   0043B0  rts
 *
 * D0/D1/D6/A0/A1 are left as the ROM leaves them. */
#include "ea_auto.h"

/* 0x0042FA: nearest-object scan over the 16 records (stride 0x100) at
 * A5-0x6070.  Inputs: D0.w / D1.w = reference coordinates, D6.w = side
 * selector.  Output: D0.w = D3.w of the closest accepted record, or 0x7FFF.
 * D2-D7 are saved and restored; A0 is left past the end of the table. */
static void ea_0042fa(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d6 = r->d[6];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5], d7 = r->d[7];
    uint32_t a0;
    int skip;

    r->a[7] = sp - 24u;                                 /* 0x0042FA movem.l d2-d7,-(A7) */
    wr32(m, r->a[7] + 0u,  d2);
    wr32(m, r->a[7] + 4u,  d3);
    wr32(m, r->a[7] + 8u,  d4);
    wr32(m, r->a[7] + 12u, d5);
    wr32(m, r->a[7] + 16u, d6);
    wr32(m, r->a[7] + 20u, d7);

    d2 = (d2 & 0xFFFF0000u) | 0x7FFFu;                  /* 0x0042FE move.w #$7fff,D2 */
    a0 = a5 - 0x6070u;                                  /* 0x004302 lea.l -$6070(A5),A0 */
    d7 = (d7 & 0xFFFF0000u) | 0x000Fu;                  /* 0x004306 move.w #$f,D7 */

    for (;;) {                                          /* 0x00430A */
        skip = 0;
        if (rd32(m, a0) == 0u)                          /* 0x00430A tst.l (A0) ; beq */
            skip = 1;
        if (!skip && (int16_t)rd16(m, a0 + 0x56u) <= 0) /* 0x00430E tst.w $56(A0) ; ble */
            skip = 1;
        if (!skip) {
            d3 = (d3 & 0xFFFF0000u) |                   /* 0x004314 move.w $4a(A0),D3 */
                 (uint16_t)(rd16(m, a0 + 0x4Au) - (uint16_t)d1);  /* 0x004318 sub.w D1,D3 */
            if ((int16_t)(uint16_t)d3 > 0)              /* 0x00431A bgt */
                skip = 1;
        }
        if (!skip) {
            d3 = (d3 & 0xFFFF0000u) |                   /* 0x00431C neg.w D3 */
                 (uint16_t)(0u - (uint16_t)d3);
            if ((int16_t)(uint16_t)d3 > 0x20)           /* 0x00431E cmpi.w #$20,D3 ; bgt */
                skip = 1;
        }
        if (!skip) {
            d3 = (d3 & 0xFFFF0000u) |                   /* 0x004324 move.w $46(A0),D3 */
                 (uint16_t)(rd16(m, a0 + 0x46u) - (uint16_t)d0);  /* 0x004328 sub.w D0,D3 */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)d3;     /* 0x00432A move.w D3,D4 */
            if ((int16_t)(uint16_t)d3 >= 0) {           /* 0x00432C bge */
                if ((int16_t)(uint16_t)d6 > 0)          /* 0x004336 tst.w D6 ; bgt */
                    skip = 1;
            } else {
                d4 = (d4 & 0xFFFF0000u) |               /* 0x00432E neg.w D4 */
                     (uint16_t)(0u - (uint16_t)d4);
                if ((uint16_t)d6 == 0u)                 /* 0x004330 tst.w D6 ; beq */
                    skip = 1;
            }
        }
        if (!skip) {                                    /* 0x00433A */
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)d2;     /* 0x00433A move.w D2,D5 */
            if ((int16_t)(uint16_t)d5 < 0) {            /* 0x00433C bge */
                d5 = (d5 & 0xFFFF0000u) |               /* 0x00433E neg.w D5 */
                     (uint16_t)(0u - (uint16_t)d5);
            }
            if ((int16_t)(uint16_t)d4 < (int16_t)(uint16_t)d5)  /* 0x004340 cmp.w D5,D4 ; bge */
                d2 = (d2 & 0xFFFF0000u) | (uint16_t)d3; /* 0x004344 move.w D3,D2 */
        }
        a0 += 0x100u;                                   /* 0x004346 lea.l $100(A0),A0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);  /* 0x00434A dbra D7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)d2;        /* 0x00434E move.w D2,D0 */
    r->a[0] = a0;

    r->d[2] = rd32(m, r->a[7] + 0u);                    /* 0x004350 movem.l (A7)+,D2-D7 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp;
}

int Ea_004356(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint16_t w;

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {         /* 0x004356 btst.b #$0 ; beq 0x4382 */
        a1 = a5 - 0x842u;                               /* 0x00435E lea.l -$842(A5),A1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |             /* 0x004362 move.w $ba(A1),D0 */
                  rd16(m, a1 + 0xBAu);
        r->d[1] = (r->d[1] & 0xFFFF0000u) |             /* 0x004366 move.w $66(A1),D1 */
                  rd16(m, a1 + 0x66u);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |             /* 0x00436A move.w $6a(A1),D6 */
                  rd16(m, a1 + 0x6Au);
        ea_0042fa(m, r);                                /* 0x00436E bsr $42fa */
        w = (uint16_t)r->d[0];                          /* 0x004370 tst.w D0 ; bge */
        if ((int16_t)w < 0) {
            w = (uint16_t)(0u - w);                     /* 0x004374 neg.w D0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        }
        if ((int16_t)w <= 0x16)                         /* 0x004376 cmpi.w #$16,D0 ; bgt */
            wr16(m, a1 + 0x846u, 1u);                   /* 0x00437C move.w #$1,$846(A1) */
        r->a[1] = a1;
    }

    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {         /* 0x004382 btst.b #$1 ; beq 0x43b0 */
        a1 = a5 + 0x9Au;                                /* 0x00438A lea.l $9a(A5),A1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |             /* 0x00438E move.w $ba(A1),D0 */
                  rd16(m, a1 + 0xBAu);
        r->d[1] = (r->d[1] & 0xFFFF0000u) |             /* 0x004392 move.w $66(A1),D1 */
                  rd16(m, a1 + 0x66u);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |             /* 0x004396 move.w $6a(A1),D6 */
                  rd16(m, a1 + 0x6Au);
        ea_0042fa(m, r);                                /* 0x00439A bsr.w $42fa */
        w = (uint16_t)r->d[0];                          /* 0x00439E tst.w D0 ; bge */
        if ((int16_t)w < 0) {
            w = (uint16_t)(0u - w);                     /* 0x0043A2 neg.w D0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        }
        if ((int16_t)w <= 0x16)                         /* 0x0043A4 cmpi.w #$16,D0 ; bgt */
            wr16(m, a1 + 0x846u, 1u);                   /* 0x0043AA move.w #$1,$846(A1) */
        r->a[1] = a1;
    }

    r->a[7] = sp + 4u;                                  /* 0x0043B0 rts pops the return address */
    return 0;
}
