/* ROM 0x005BEE: plant the object at A4 on the map column found by 0x0BD5B6
 * (the D2 word and the A4+0x46 word are the lookup coordinates): latch the
 * returned code in +0xC0, the record's +4 word in +0xC4 and the ground word
 * A4+0x4A in both +0xBE and +0xD0:
 *
 *   005BEE  ori.b #$C6,D6
 *   005BF2  D0.w = D2.w ; D1 = w[A4+0x46]
 *   005BF8  jsr 0x0BD5B6
 *   005BFE  w[A4+0xC0] = D0 ; w[A4+0xC4] = w[A0+4]
 *   005C08  w[A4+0xBE] = w[A4+0x4A] ; w[A4+0xD0] = w[A4+0x4A]
 *   005C14  rts
 *
 * 0x0BD5B6 is the 0x98C column-map variant of the 0x0BD620 lookup: it walks
 * the record list while D1 < w[A0] and returns D0 = w[A0] with
 * A0 = A0+2+w[A0]; off the map D0 = 0x8000 and A0 = 0x0BD5AE. */
#include "ea_auto.h"

/* ROM 0x0BD5B6: column-map lookup for (D0, D1). D2 is the scratch word saved
 * by the movem.w pair. */
static void s_0BD5B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2;
    uint32_t a0;

    /* 0x0BD5B6 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);

    /* 0x0BD5B8 sub.w $99a(a5),d0 ; 0x0BD5BC asr.w #1 ; 0x0BD5BE bcc 0x0BD612 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x099Au));
    d0 = (uint16_t)((int16_t)d0 >> 1);
    if (d0 >= rd16(m, a5 + 0x099Eu))
        goto off_map;

    /* 0x0BD5C4 move.w d1,d2 ; 0x0BD5C6 sub.w $998(a5),d2 ; asr.w #2 ; bcc */
    d2 = d1;
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x0998u));
    d2 = (uint16_t)((int16_t)d2 >> 2);
    if (d2 >= rd16(m, a5 + 0x099Cu))
        goto off_map;

    /* 0x0BD5D2 movea.l $98c(a5),a0 ; 0x0BD5D6 bra.b 0x0BD5F8 */
    a0 = rd32(m, a5 + 0x098Cu);

    /* 0x0BD5F8 move.w (a0,d0.w*2),d0 ; 0x0BD5FC neg.w d0 */
    d0 = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2));
    d0 = (uint16_t)(0u - d0);
    /* 0x0BD5FE adda.w -2(a0,d0.w*2),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u
            + (uint32_t)((int32_t)(int16_t)d0 * 2));
    /* 0x0BD602 subq.w #4,a0 ; 0x0BD604 addq.w #4,a0 (cancel) */
    a0 -= 4u;
    a0 += 4u;
    /* 0x0BD606 cmp.w (a0),d1 ; 0x0BD608 blt.b 0x0BD604 */
    while ((int16_t)d1 < (int16_t)rd16(m, a0))
        a0 += 4u;

    /* 0x0BD60A move.w (a0)+,d0 ; 0x0BD60C adda.w (a0),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a0));
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    goto done;

off_map:
    /* 0x0BD612 move.w #$8000,d0 ; 0x0BD616 movea.l #$bd5ae,a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);
    r->a[0] = 0x000BD5AEu;

done:
    /* 0x0BD60E / 0x0BD61C move.w (a7)+,d2 ; 0x0BD610 / 0x0BD61E rts */
    r->a[7] += 2u;
    r->a[7] += 4u;
}

int Ea_005BEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x005BEE ori.b #$c6,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u)
              | (uint32_t)(uint8_t)((uint8_t)r->d[6] | 0xC6u);

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x005BF2 move.w d2,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0046u)); /* 0x005BF4 */

    push_long(m, r, 0x005BFEu);                     /* 0x005BF8 jsr 0x0BD5B6 */
    s_0BD5B6(m, r);

    wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);       /* 0x005BFE */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 4u));   /* 0x005C02 */
    wr16(m, a4 + 0x00BEu, rd16(m, a4 + 0x004Au));   /* 0x005C08 */
    wr16(m, a4 + 0x00D0u, rd16(m, a4 + 0x004Au));   /* 0x005C0E */

    r->a[7] += 4u;                                  /* 0x005C14 rts */
    return 0;
}
