/* ROM 0x0A80F4: switch a falling object (A4) into one of two states. It clears
 * +0x52, clears bit 13 of the flag word at +0x5E, then asks 0x0045B2 for the
 * "landed?" code:
 *
 *   0A80F4  clr.w $52(a4) ; bfclr $5e(a4){13:1}
 *   0A80FE  jsr $45b2.w
 *   0A8102  cmpi.w #1,d0 ; bne 0A811E
 *   0A8108  long 0xA8F62 -> +0x1C ; A0 = A4+0x34 ; +0x20 = A0 ; +0x44 = 0
 *   0A811E  bfclr $5e(a4){5:1} ; long 0xA8D9C -> +0x1C ; A0 = A4+0x34 ;
 *           +0x20 = A0 ; +0x44 = 0
 *
 * 0x0045B2 maps (A4+0x46, A4+0x4A+1) through 0x0BD546 to -1, 0, 1 or 2: -1
 * when the map bit test in 0x0BD516 hits, 0 when the object list at
 * 0x41B81C is empty/negative, 1 or 2 when the point lies inside a box of that
 * list. 0x0BD546's CMP2 tests are 68020 bounds checks. */
#include "ea_auto.h"

/* CMP2.w <ea>,Dn: the word at EA is the low bound, EA+2 the high bound. */
static int ea_cmp2_in(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea);
    int16_t hi = (int16_t)rd16(m, ea + 2u);
    int16_t x = (int16_t)v;

    return x >= lo && x <= hi;
}

/* ROM 0x0BD546: hit test of a point (D0.w, D1.w) against 0x0BD516's map bit
 * and the 0x41B81C object boxes. Returns 1 when 0x0BD516 hit (its flags leave
 * N set, which is what 0x0045B2's blt reads), else 0; the scan loop's result
 * (0/1/2) is left in D0.w. */
static int ea_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t d0s = r->d[0], d1s = r->d[1];
    uint32_t a1;
    uint16_t d2;
    int hit;

    push_long(m, r, 0x000BD54Cu);                      /* 0x0BD54A bsr.b $bd516 */
    Ea_0BD516(m, r);
    hit = (uint16_t)r->d[0] != 0u;                     /* bne after movem.w */
    /* 0x0BD54C movem.w (a7)+,d0-d1: MOVEM.W into Dn SIGN-EXTENDS the word. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)d0s;
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)d1s;
    if (hit) {                                         /* 0x0BD550 bne -> 0x0BD59C rts */
        r->a[7] = sp0 + 4u;
        return 1;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {             /* 0x0BD552 tst.w ; 0x0BD558 bmi */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #0,d0 */
        r->a[7] = sp0 + 4u;
        return 0;
    }
    d2 = rd16(m, 0x41B818u);                           /* 0x0BD55E move.w */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea */
    for (;;) {
        uint32_t a0 = rd32(m, a1);                     /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!ea_cmp2_in(m, a0 + 0x34u, (uint16_t)r->d[0])) /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs */
            goto next;
        if (ea_cmp2_in(m, a0 + 0x3Cu, (uint16_t)r->d[1])) { /* 0x0BD574 ; bcc */
            r->d[0] = 1u;                              /* 0x0BD5AA moveq #1,d0 */
            r->a[7] = sp0 + 4u;
            return 0;
        }
    next:
        if (rd32(m, a0 + 0x24u) != 0u) {               /* 0x0BD57C tst.l $24(a0) ; beq */
            if (ea_cmp2_in(m, a0 + 0x24u, (uint16_t)r->d[0]) && /* 0x0BD582 bcs */
                ea_cmp2_in(m, a0 + 0x2Cu, (uint16_t)r->d[1])) { /* 0x0BD58A bcc */
                r->d[0] = 2u;                          /* 0x0BD5A2 moveq #2,d0 */
                r->a[7] = sp0 + 4u;
                return 0;
            }
        }
        d2 = (uint16_t)(d2 - 1u);                      /* 0x0BD592 dbra d2 */
        if ((int16_t)d2 == -1)
            break;
    }
    r->d[0] = 0u;                                      /* 0x0BD59A moveq #0,d0 */
    r->a[7] = sp0 + 4u;
    return 0;
}

/* ROM 0x0045B2: ask 0x0BD546 about (x, y+1). -1 when its map bit hit,
 * 0/1/2 from the box scan otherwise. */
static void ea_0045B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp0 = r->a[7];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x0045B2 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x0045B6 move.w $4a(a4),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x0045BA addq.w */

    push_long(m, r, 0x000045C2u);                      /* 0x0045BC jsr $bd546.l */
    if (ea_0BD546(m, r)) {                             /* 0x0045C2 blt (N from 0x0BD516) */
        r->d[0] = set_word(r->d[0], 0xFFFFu);          /* 0x0045D6 move.w #$ffff,d0 */
    } else if ((uint16_t)r->d[0] == 0u) {              /* 0x0045C6 beq -> 0x0045DC */
        r->d[0] = set_word(r->d[0], 0u);               /* 0x0045DC move.w #$0,d0 */
    }
    /* 1 and 2 fall through 0x0045CA/0x0045D0 unchanged */
    r->a[7] = sp0 + 4u;                                /* 0x0045E0 rts */
}

int Ea_0A80F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint8_t b;

    wr16(m, a4 + 0x52u, 0u);                           /* 0x0A80F4 clr.w $52(a4) */
    b = (uint8_t)(rd8(m, a4 + 0x5Fu) & 0xFBu);         /* 0x0A80F8 bfclr {13:1} */
    wr8(m, a4 + 0x5Fu, b);

    push_long(m, r, 0x000A8102u);                      /* 0x0A80FE jsr $45b2.w */
    ea_0045B2(m, r);

    if ((uint16_t)r->d[0] != 1u) {                     /* 0x0A8102 cmpi.w #1,d0 ; bne */
        b = (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xFBu);     /* 0x0A811E bfclr {5:1} */
        wr8(m, a4 + 0x5Eu, b);
        wr32(m, a4 + 0x1Cu, 0x000A8D9Cu);              /* 0x0A8124 */
        r->a[0] = a4 + 0x34u;                          /* 0x0A812C lea $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0A8130 */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x0A8134 clr.w $44(a4) */
        r->a[7] = sp + 4u;                             /* 0x0A8138 rts */
        return 0;
    }

    wr32(m, a4 + 0x1Cu, 0x000A8F62u);                  /* 0x0A8108 */
    r->a[0] = a4 + 0x34u;                              /* 0x0A8110 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x0A8114 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x0A8118 clr.w $44(a4) */
    r->a[7] = sp + 4u;                                 /* 0x0A811C rts */
    return 0;
}
