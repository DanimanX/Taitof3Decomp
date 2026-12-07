/* ROM 0x0CEB18: one step of a ride/floor follower on the object at A4.  The
 * carry word at +0x22 is folded into the velocity at +0x1E, stored as the
 * delta at +0x1A (clearing +0x22): a positive delta probes the ground tile at
 * (x = +0xC, y = +0x10 + 0x3A) with 0xBD516 and, on a solid tile, drops the
 * rider one level (+0xA = -1); a negative delta scans the column 0xBD5D8 and
 * reverses at the floor; either way +0x10 advances by the delta until it hits
 * the target at +0x16.  The arrival branch resets +0x1E/+0x1A, zeroes +0x4,
 * sets +0x6 = 0x80 and picks the facing at +0xA from the height difference to
 * A5+0x1BCA (window [0, 0x70] at 0x0CEBD4). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* ROM 0x0BD516: does the map cell under (D0, D1) carry the solid bit?  D0 is
 * the (x - A5+0x998) >> 2 column, D1 the (y - A5+0x99A) >> 1 row; returns
 * 0xFFFF through D0 when set, 0 when clear or out of range, A0 = the cell. */
static uint32_t sub_0BD516(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0;

    /* 0x0BD516 sub.w 0x998(a5),d0 ; 0x0BD51A asr.w #2,d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x998u)) >> 2);
    /* 0x0BD51C cmp.w 0x99C(a5),d0 ; 0x0BD520 bcc 0x0BD542 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x99Cu))
        goto lBD542;
    /* 0x0BD522 sub.w 0x99A(a5),d1 ; 0x0BD526 asr.w #1,d1 */
    d1 = (d1 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x99Au)) >> 1);
    /* 0x0BD528 cmp.w 0x99E(a5),d1 ; 0x0BD52C bcc 0x0BD542 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x99Eu))
        goto lBD542;
    /* 0x0BD52E ext.l d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x0BD530 movea.l 0x994(a5),a0 ; 0x0BD534 adda.w (a0,d1.w*2),a0 */
    a0 = rd32(m, a5 + 0x994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)(uint16_t)((EA_MAP_BIT(m, a0, d0)) != 0u ? 0x00FFu : 0x0000u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0;
    *a0_out = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    return d0;

lBD542:
    /* 0x0BD542 moveq #0,d0 ; 0x0BD544 rts */
    r->d[0] = 0u;
    r->d[1] = d1;
    return 0u;
}

/* ROM 0x0BD5D8: walk the column map at A5+0x984 for (D0, D1): returns the word
 * at the first row whose +0 word is not below D1 and leaves A0 on the record it
 * points at; 0x8000 with A0 = 0x0BD5AE when the coordinate is out of range. */
static uint32_t sub_0BD5D8(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, a0;

    push_word(m, r, (uint16_t)r->d[2]);         /* 0x0BD5D8 move.w d2,-(a7) */
    /* 0x0BD5DA sub.w 0x998(a5),d0 ; 0x0BD5DE asr.w #2,d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x998u)) >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x99Cu))   /* 0x0BD5E0..0x0BD5E4 bcc 0x0BD612 */
        goto lBD612;
    /* 0x0BD5E6 move.w d1,d2 ; 0x0BD5E8 sub.w 0x99A(a5),d2 ; 0x0BD5EC asr.w #1,d2 */
    d2 = (d1 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x99Au)) >> 1);
    if ((uint16_t)d2 >= rd16(m, a5 + 0x99Eu))   /* 0x0BD5EE..0x0BD5F2 bcc 0x0BD612 */
        goto lBD612;
    /* 0x0BD5F4 movea.l 0x984(a5),a0 ; 0x0BD5F8 move.w (a0,d0.w*2),d0 */
    a0 = rd32(m, a5 + 0x984u);
    d0 = (d0 & 0xFFFF0000u)
         | rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2));
    /* 0x0BD5FC neg.w d0 ; 0x0BD5FE adda.w -2(a0,d0.w),a0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    /* 0x0BD602 subq.w #4,a0 ; 0x0BD604 addq.w #4,a0 */
    a0 -= 4u;
    a0 += 4u;
    /* 0x0BD606 cmp.w (a0),d1 ; 0x0BD608 blt 0x0BD604: the rows run downwards,
     * so step while the row's word is still above D1 (0x8000 ends the walk). */
    while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0))
        a0 += 4u;
    /* 0x0BD60A move.w (a0)+,d0 ; 0x0BD60C adda.w (a0),a0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    /* 0x0BD60E move.w (a7)+,d2 ; 0x0BD610 rts */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    *a0_out = a0;
    r->d[0] = d0;
    return d0;

lBD612:
    /* 0x0BD612 move.w #0x8000,d0 ; 0x0BD616 movea.l #0x0BD5AE,a0 */
    d0 = (d0 & 0xFFFF0000u) | 0x8000u;
    a0 = 0x000BD5AEu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    *a0_out = a0;
    r->d[0] = d0;
    return d0;
}

static int ea_0ceb18_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0];

    /* 0x0CEB18 move.w 0x22(a4),d0 ; 0x0CEB1C add.w 0x1E(a4),d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x22u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x1Eu));
    wr16(m, a4 + 0x22u, 0u);                    /* 0x0CEB20 clr.w 0x22(a4) */
    wr16(m, a4 + 0x1Au, (uint16_t)d0);          /* 0x0CEB24 move.w d0,0x1A(a4) */
    if ((int16_t)d0 >= 0) {                     /* 0x0CEB28 bmi 0x0CEB44 */
        /* 0x0CEB2A moveq #0x3A,d1 */
        d1 = 0x0000003Au;
        /* 0x0CEB2C move.w 0xC(a4),d0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);
        /* 0x0CEB30 add.w 0x10(a4),d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x10u));
        /* 0x0CEB34 jsr 0x0BD516 */
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x000CEB3Au);
        d0 = sub_0BD516(m, r, &a0);
        /* 0x0CEB3A beq.b 0x0CEB88 */
        if (d0 == 0u)
            goto lCEB88;
        wr16(m, a4 + 0x0Au, 0xFFFFu);           /* 0x0CEB3C move.w #-1,0xA(a4) */
        goto lCEB9C;                            /* 0x0CEB42 bra.b 0x0CEB9C */
    }

    /* 0x0CEB44 move.w 0x10(a4),d1 ; 0x0CEB48 move.w 0xC(a4),d0 ; 0x0CEB4C addi.w #0x38,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x10u) + 0x38u);
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);
    /* 0x0CEB50 jsr 0x0BD5D8 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000CEB56u);
    d0 = sub_0BD5D8(m, r, &a0);
    /* 0x0CEB56 cmpi.w #0x8000,d0 ; 0x0CEB5A bne 0x0CEB78 */
    if ((uint16_t)d0 != 0x8000u) {
        /* 0x0CEB78 subq.w #7,d0 ; 0x0CEB7A cmp.w 0x10(a4),d0 ; 0x0CEB7E blt 0x0CEB88 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 7u);
        if ((int16_t)d0 >= (int16_t)rd16(m, a4 + 0x10u))
            goto lCEB80;
        goto lCEB88;
    }
    /* 0x0CEB5C move.w 0x10(a4),d1 ; 0x0CEB60 move.w 0xC(a4),d0 ;
     * 0x0CEB64 subq.w #1,d0 ; 0x0CEB66 addi.w #0x3E,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x10u) + 0x3Eu);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);
    /* 0x0CEB6A jsr 0x0BD5D8 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000CEB70u);
    d0 = sub_0BD5D8(m, r, &a0);
    /* 0x0CEB70 cmpi.w #0x8000,d0 ; 0x0CEB74 beq 0x0CEB80 ; 0x0CEB76 bra 0x0CEB88 */
    if ((uint16_t)d0 != 0x8000u)
        goto lCEB88;

lCEB80:                                         /* 0x0CEB80 */
    wr16(m, a4 + 0x0Au, 1u);
    goto lCEB9C;                                /* 0x0CEB86 bra.b 0x0CEB9C */

lCEB88:                                         /* 0x0CEB88 */
    /* 0x0CEB88 move.w 0x10(a4),d0 ; 0x0CEB8C cmp.w 0x16(a4),d0 ; 0x0CEB90 beq 0x0CEB9C */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x10u);
    if ((uint16_t)d0 == rd16(m, a4 + 0x16u))
        goto lCEBD0;
    /* 0x0CEB92 move.w 0x1A(a4),d0 ; 0x0CEB96 add.w d0,0x10(a4) ; 0x0CEB9A rts */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x1Au);
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) + (uint16_t)d0));
    goto lCEBD0;

lCEB9C:                                         /* 0x0CEB9C */
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x1Au, 0u);
    wr16(m, a4 + 0x04u, 0u);
    wr16(m, a4 + 0x06u, 0x0080u);
    /* 0x0CEBAE move.w 0x10(a4),d0 ; 0x0CEBB2 sub.w 0x1BCA(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x10u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu));
    /* 0x0CEBB6 cmp2.w 0x0CEBD4(pc),d0: bounds 0x0000..0x0070; 'bcc' at
     * 0x0CEBBC leaves +0xA alone unless D0 is below the lower bound. */
    if ((int16_t)d0 >= (int16_t)rd16(m, 0x000CEBD4u))
        goto lCEBD0;
    wr16(m, a4 + 0x0Au, 1u);                    /* 0x0CEBBE move.w #1,0xA(a4) */
    /* 0x0CEBC4 cmp.w 0x0CEBD4(pc),d0 ; 0x0CEBC8 blt 0x0CEBD0 */
    if ((int16_t)d0 < (int16_t)rd16(m, 0x000CEBD4u))
        goto lCEBD0;
    wr16(m, a4 + 0x0Au, 0xFFFFu);               /* 0x0CEBCA move.w #-1,0xA(a4) */

lCEBD0:                                         /* 0x0CEBD0 rts */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* 0x0CEB18 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0CEB18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0ceb18_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
