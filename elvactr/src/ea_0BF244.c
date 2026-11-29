/* ROM 0x0BF244: pick the elevator wait time from the actor's distance to the
 * camera window (0x38 or 0x70, negated for one facing), convert it into a
 * bit offset in the packed map at [$1BB8], and if the two map nibbles differ,
 * scan forward to the next nibble equal to the origin one and store that
 * distance (minus the two base coordinates) at A5+0x1BB0:
 *
 *   0BF244  tst.w $1bd6(a5) ; bpl -> rts       (sign of the mode word)
 *   0BF24A  w[$1bf2] or w[$1c12] nonzero -> rts
 *   0BF256  d0 = w[$1bd4] ; btst #0 -> two window tests on w[a4+0x66]-w[$1bcc]
 *   0BF2A6  d0 = (d0<<16) + long[$1bdc] ; d1 = long[$1bac]
 *   0BF2B6  if (d1 + d0) >= (long[$1bd2] & 0xffff0000) -> d0 = that - d1 - $1bdc
 *   0BF2C0  a0 = long[$1bb8] ; compare the 4-bit map fields at hi(d1)*4 and
 *           hi(d1+d0)*4 ; equal -> store as is
 *   0BF2E2  else scan forward in 4-bit steps until a field equals the first
 *   0BF306  long[$1bb0] = d0 ; bsr 0xBF320 (w[$1c12] = +/- w[$1bb0])
 */
#include "ea_auto.h"

/* bfextu (a0){Dn:4},Dm: unsigned 4-bit field at the signed bit offset Dn,
 * counted from the MSB of the byte at a0 (M68020/MAME semantics: the byte
 * address moves by offset/8 and the field may run past the long into a
 * fifth byte). */
static uint32_t bfextu4(const f3mem_t *m, uint32_t ea, int32_t off)
{
    uint32_t addr = ea + (uint32_t)(off >= 0 ? off / 8 : -((7 - off) / 8));
    unsigned o = ((uint32_t)off) % 8u;
    uint32_t data = (rd32(m, addr) << o) & 0xFFFFFFFFu;

    if (o + 4u > 32u)
        data |= (rd8(m, addr + 4u) << o) >> 8;
    return data >> 28;
}

/* ROM 0x0BF320: publish the stored distance into w[$1c12], negated unless
 * bit 0 of w[$1bd4] is set. */
static int s_bf320(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1BB0u);  /* 0x0BF320 move.w */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 + 0x1BD4u);  /* 0x0BF324 move.w */
    if ((d1 & 1u) == 0u)                             /* 0x0BF328 btst.b #0 */
        d0 = (d0 & 0xFFFF0000u) |                      /* 0x0BF32E neg.w */
             (uint16_t)(0u - (uint16_t)d0);
    wr16(m, a5 + 0x1C12u, (uint16_t)d0);              /* 0x0BF330 move.w */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                    /* 0x0BF334 rts */
    return 0;
}

int Ea_0BF244(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    int16_t s;

    /* 0x0BF244 tst.w $1bd6(a5) ; 0x0BF248 bpl.b $bf2a4 */
    if ((int16_t)rd16(m, a5 + 0x1BD6u) >= 0)
        goto done;
    /* 0x0BF24A tst.w $1bf2(a5) ; bne */
    if (rd16(m, a5 + 0x1BF2u) != 0u)
        goto done;
    /* 0x0BF250 tst.w $1c12(a5) ; bne */
    if (rd16(m, a5 + 0x1C12u) != 0u)
        goto done;

    /* 0x0BF256 move.w $1bd4(a5),d0 ; 0x0BF25A btst.b #0,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1BD4u);
    /* 0x0BF260 move.w $66(a4),d1 ; 0x0BF264 sub.w $1bcc(a5),d1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    s = (int16_t)(uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BCCu));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)s;

    if ((d0 & 1u) != 0u)
        goto bit_set;

    /* 0x0BF268 cmpi.w #$72,d1 ; ble.b $bf2a4 */
    if (s <= 0x72)
        goto done;
    d0 = (d0 & 0xFFFF0000u) | 0x0038u;    /* 0x0BF26E move.w #$38,d0 */
    /* 0x0BF272 cmpi.w #$aa,d1 ; ble.w $bf2a6 */
    if (s <= 0xAA)
        goto body;
    d0 = (d0 & 0xFFFF0000u) | 0x0070u;    /* 0x0BF27A move.w #$70,d0 */
    goto body;

bit_set:
    /* 0x0BF28A cmpi.w #$a8,d1 ; bge.b $bf2a4 */
    if (s >= 0xA8)
        goto done;
    d0 = (d0 & 0xFFFF0000u) | 0x0038u;    /* 0x0BF290 move.w #$38,d0 */
    /* 0x0BF294 cmpi.w #$70,d1 ; bge.w $bf2a6 */
    if (s >= 0x70)
        goto body;
    d0 = (d0 & 0xFFFF0000u) | 0x0070u;    /* 0x0BF29C move.w #$70,d0 */

body:
    /* 0x0BF2A6 swap d0 ; 0x0BF2A8 clr.w d0 */
    d0 = (d0 << 16) & 0xFFFF0000u;
    /* 0x0BF2AA add.l $1bdc(a5),d0 */
    d0 += rd32(m, a5 + 0x1BDCu);
    d1 = rd32(m, a5 + 0x1BACu);           /* 0x0BF2AE move.l $1bac(a5),d1 */
    d2 = d1 + d0;                          /* 0x0BF2B2 move.l d1,d2 ; add.l */
    d3 = rd32(m, a5 + 0x1BD2u);           /* 0x0BF2B6 move.l $1bd2(a5),d3 */
    d3 &= 0xFFFF0000u;                     /* 0x0BF2BA clr.w d3 */

    /* 0x0BF2BC cmp.l d3,d2 ; 0x0BF2BE bge.b $bf310 */
    if ((int32_t)d2 < (int32_t)d3) {
        a0 = rd32(m, a5 + 0x1BB8u);        /* 0x0BF2C0 movea.l $1bb8(a5),a0 */

        /* 0x0BF2C4..0x0BF2CC: d2 = hi(d1)*4 ; bfextu (a0){D2:4},D2 */
        d2 = d1 & 0xFFFF0000u;
        d2 = ((d2 >> 16) & 0xFFFFu) << 2;
        d2 = bfextu4(m, a0, (int32_t)d2);

        /* 0x0BF2D0..0x0BF2DA: d3 = hi(d1+d0)*4 ; bfextu (a0){D3:4},D3 */
        d3 = d1 + d0;
        d3 &= 0xFFFF0000u;
        d3 = ((d3 >> 16) & 0xFFFFu) << 2;
        d3 = bfextu4(m, a0, (int32_t)d3);

        /* 0x0BF2DE cmp.w d2,d3 ; 0x0BF2BE beq.b $bf306 */
        if ((uint16_t)d2 == (uint16_t)d3)
            goto store;

        /* 0x0BF2E2 moveq #0,d0 ; clr.w d1 ; swap d1 ; lsl.l #2,d1 ;
         * 0x0BF2EA addq.w #4,d1 */
        d0 = 0u;
        d1 = (d1 & 0xFFFF0000u) >> 16;     /* clr.w + swap */
        d1 = (d1 & 0xFFFFu) << 2;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 4u);

        /* 0x0BF2EC..0x0BF2F4: scan forward nibble by nibble */
        for (;;) {
            d3 = bfextu4(m, a0, (int32_t)d1);                /* 0x0BF2EC */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u); /* 2F0 */
            if ((uint16_t)d3 != (uint16_t)d2)                 /* 0x0BF2F2 */
                break;
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 4u);
        }

        /* 0x0BF2F6 add.w $1bac(a5),d0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1BACu));
        /* 0x0BF2FA swap d0 ; 0x0BF2FC clr.w d0 */
        d0 = (d0 << 16) & 0xFFFF0000u;
        /* 0x0BF2FE sub.l $1bac(a5),d0 ; 0x0BF302 sub.l $1bdc(a5),d0 */
        d0 -= rd32(m, a5 + 0x1BACu);
        d0 -= rd32(m, a5 + 0x1BDCu);
        goto store;
    }

    /* 0x0BF310 move.l $1bd2(a5),d0 ; clr.w d0 */
    d0 = rd32(m, a5 + 0x1BD2u) & 0xFFFF0000u;
    d0 -= rd32(m, a5 + 0x1BACu);           /* 0x0BF316 sub.l $1bac(a5),d0 */
    d0 -= rd32(m, a5 + 0x1BDCu);           /* 0x0BF31A sub.l $1bdc(a5),d0 */

store:
    /* 0x0BF306 move.l d0,$1bb0(a5) ; 0x0BF30A bsr.w $bf320 */
    wr32(m, a5 + 0x1BB0u, d0);
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0BF30Eu);
    (void)s_bf320(m, r);
    d0 = r->d[0];                          /* the helper leaves D0/D1 changed */
    d1 = r->d[1];

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                     /* the rts pops the return address */
    return 0;
}
