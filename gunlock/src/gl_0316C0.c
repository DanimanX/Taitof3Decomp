/* ROM 0x0316C0: advance charge/laser energy, compute sprite palette/scale, and queue shot sprite */
#include "gl_auto.h"

/* 0x02E274 */
static int sGl_02E274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);                /* 0x02E274 movea.l -$199c(a5),a1 */

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                            /* 0x02E278 cmpa.l #$406b6a,a1 ; bcc.b $2e29e */
        return -1;                                      /* 0x02E29E (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 - 0x1998u, (uint16_t)(rd16(m, a5 - 0x1998u) + 1u)); /* 0x02E280 addq.w #1,-$1998(a5) */
    wr16(m, a1, 0u);                                    /* 0x02E284 clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                     /* 0x02E286 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02E288 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02E28A move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02E28C move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02E28E move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02E290 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                           /* 0x02E292 move.l #$3257e,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);                          /* 0x02E298 move.l a1,-$199c(a5) */
    r->a[7] += 4u;                                      /* 0x02E29C rts */
    return 0;
}

int Gl_0316C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d5w = (uint16_t)(rd16(m, a4 + 0x5Eu) + 0x60u); /* 0x0316C0..0316C4 */
    uint32_t d4 = 0u;
    uint32_t d2;

    if (d5w > 0x0300u) {                                /* 0x0316C8 cmpi.w #$300,d5 ; bls.b $316d2 */
        d5w = 0x0300u;                                  /* 0x0316CE move.w #$300,d5 */
    }
    wr16(m, a4 + 0x5Eu, d5w);                           /* 0x0316D2 move.w d5,$5e(a4) */

    if ((uint8_t)d5w > 0x55u) {                         /* 0x0316D8 cmpi.b #$55,d5 ; bls.b $316e8 */
        d4 = 0x20u;                                     /* 0x0316DE moveq #$20,d4 */
        if ((uint8_t)d5w > 0xAAu) {                     /* 0x0316E0 cmpi.b #$aa,d5 ; bls.b $316e8 */
            d4 = 0x40u;                                 /* 0x0316E6 moveq #$40,d4 */
        }
    }
    r->d[4] = d4;

    d5w >>= 8;                                          /* 0x0316E8 lsr.w #8,d5 */
    if (d5w >= 3u) {                                    /* 0x0316EA cmpi.w #3,d5 ; bcs.b $316fe */
        d5w = (uint16_t)(d5w + 2u);                     /* 0x0316F0 addq.w #2,d5 */
        if (rd32(m, a4 + 0x54u) != 0x00404B14u) {       /* 0x0316F2 cmpi.l #$404b14,$54(a4) ; beq.b $316fe */
            d5w = (uint16_t)(d5w + 3u);                 /* 0x0316FC addq.w #3,d5 */
        }
    }
    r->d[5] = set_word(r->d[5], d5w);

    r->a[0] = 0x000C0130u;                              /* 0x0316FE lea.l $c0130.l,a0 */
    r->d[3] = 6u;                                       /* 0x031704 moveq #6,d3 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u));   /* 0x031706 move.w $38(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Au));   /* 0x03170A move.w $3a(a4),d1 */
    d2 = rd32(m, a4 + 0x44u);                           /* 0x03170E move.l $44(a4),d2 */
    r->d[2] = d2;

    if ((int32_t)d2 >= 0) {                             /* 0x031712 bmi.b $3171a */
        return sGl_02E274(m, r);                        /* 0x031714 jmp $2e274.l */
    }

    return -1;                                          /* 0x03171A -> 0x0297C4 (no capture reaches it yet, not counted) */
}
