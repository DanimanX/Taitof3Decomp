/* ROM 0x0CEA70: one tick of the elevator-platform state at A4 on its ride
 * path: 0x0CE944 first decides whether the ride may start (it writes the
 * scroll speed pair A5+0x1BDC / A5+0x1BE0 and may reset the platform fields
 * A4+0x16/+0x1A/+0x1E/+0x22), then 0x0CEB18 steps the platform cell
 * (A4+0x22 into +0x1E latched at +0x1A, pixel-plane probe 0x0BD516 or strip
 * walk 0x0BD5D8, direction word A4+0xA). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

/* cmp2.w (addr),Dn: 1 when Dn is inside the SIGNED, inclusive {lo, hi} pair at
 * addr. The bounds of a PC-relative cmp2 sit at the extension-word target
 * (0x0CE940, 0x0CE830, 0x0CE828, 0x0CEBD4). */
static int cmp2_inside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea);
    int16_t hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* ROM 0x0BD516: pixel-plane probe. D0.W = x, D1.W = y; D0.W becomes 0xFFFF
 * when the bit under (x, y) is set, else 0; A0 = the plane cell. */
static uint32_t sub_bd516(const f3mem_t *m, f3regs_t *r)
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
    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l 0x994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    a0 = rd32(m, a5 + 0x994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)(uint16_t)((EA_MAP_BIT(m, a0, d0)) != 0u ? 0x00FFu : 0x0000u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0;
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x0BD540 rts */
    return d0;

lBD542:
    /* 0x0BD542 moveq #0,d0 ; 0x0BD544 rts */
    r->d[0] = 0u;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x0BD544 rts */
    return 0u;
}

/* ROM 0x0BD5D8: walk the column map at A5+0x984 for (D0, D1): returns the word
 * at the first row whose key is not below D1 and leaves A0 on the record it
 * points at; 0x8000 with A0 = 0x0BD5AE when the coordinate is out of range. */
static uint32_t sub_bd5d8(const f3mem_t *m, f3regs_t *r)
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
    /* 0x0BD5FC neg.w d0 ; 0x0BD5FE adda.w -$2(a0,d0.w*2),a0 (brief extension
     * word 0x02FE carries scale 2, which capstone omits) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u
          + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2u));
    /* 0x0BD602 subq.w #4,a0 ; 0x0BD604 addq.w #4,a0 */
    a0 -= 4u;
    a0 += 4u;
    /* 0x0BD606 cmp.w (a0),d1 ; 0x0BD608 blt 0x0BD604: the rows run downwards,
     * step while the row's key is still above D1 (0x8000 ends the walk). */
    while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0))
        a0 += 4u;
    /* 0x0BD60A move.w (a0)+,d0 ; 0x0BD60C adda.w (a0),a0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    /* 0x0BD60E move.w (a7)+,d2 ; 0x0BD610 rts */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x0BD610 rts */
    return d0;

lBD612:
    /* 0x0BD612 move.w #0x8000,d0 ; 0x0BD616 movea.l #0x0BD5AE,a0 */
    d0 = (d0 & 0xFFFF0000u) | 0x8000u;
    a0 = 0x000BD5AEu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x0BD61A rts */
    return d0;
}

/* 0x0CE944: ride gate. A4+0x1A still armed ends the tick. D0 = A4+0x16 -
 * A5+0x1BCA is the height difference to the ride base; while A4+8 is positive
 * the routine probes the pixel plane (rising platform, 0x0BD516 at A4+0x10+0x3A)
 * or walks the strip table (0x0BD5D8 at 0x38 and 0x3E) to decide whether the
 * ride may start, besides the pure replay with A4+8 <= 0 (0x0CE9E0 again for a
 * falling platform). Either a reset of A4+0x16/+0x1A/+0x1E/+0x22 (0x0CE9CA) or
 * the scroll speed pair A5+0x1BDC / A5+0x1BE0 (0x0CEA2C..0x0CEA5C). */
static void s_ce944(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    if (rd16(m, a4 + 0x1Au) != 0u)                   /* 0x0CE944 tst.w ; bne.w */
        goto L_A64;
    d0 = (uint16_t)(rd16(m, a4 + 0x16u) - rd16(m, a5 + 0x1BCAu)); /* 0x0CE94C/0x0CE950 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)rd16(m, a4 + 0x08u) <= 0)           /* 0x0CE954 tst.w ; ble */
        goto L_9C2;
    if ((int16_t)rd16(m, a4 + 0x1Eu) >= 0) {         /* 0x0CE95A tst.w ; bmi */
        if (!cmp2_inside(m, 0x000CE940u, d0))        /* 0x0CE960 cmp2.w ; bcs */
            goto L_9CA;
        r->d[1] = 0x0000003Au;                       /* 0x0CE968 moveq #$3a,d1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu); /* 0x0CE96A */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                  | (uint16_t)(0x003Au + rd16(m, a4 + 0x10u));  /* 0x0CE96E */
        push_long(m, r, 0x000CE978u);                /* 0x0CE972 jsr $bd516 */
        (void)sub_bd516(m, r);
        if (w_of(r->d[0]) != 0u)                     /* 0x0CE978 bne */
            goto L_9CA;
        goto L_A2C;                                  /* 0x0CE97A bra.w */
    }
    /* 0x0CE97E: falling platform, strip walk ahead of A4+0x10. */
    if (!cmp2_inside(m, 0x000CE830u, d0))            /* 0x0CE97E bcs */
        goto L_9CA;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x10u); /* 0x0CE986 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu); /* 0x0CE98A */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x10u) + 0x0038u);    /* 0x0CE98E addi.w #$38 */
    push_long(m, r, 0x000CE998u);                    /* 0x0CE992 jsr $bd5d8 */
    d0 = (uint16_t)sub_bd5d8(m, r);
    if (d0 != 0x8000u)                               /* 0x0CE998 cmpi.w ; bne */
        goto L_9BA;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x10u); /* 0x0CE99E */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);         /* 0x0CE9A2/0x0CE9A6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x10u) + 0x003Eu);    /* 0x0CE9A8 */
    push_long(m, r, 0x000CE9B2u);                    /* 0x0CE9AC jsr $bd5d8 */
    d0 = (uint16_t)sub_bd5d8(m, r);
    if (d0 == 0x8000u)                               /* 0x0CE9B2 cmpi.w ; beq */
        goto L_9CA;
    goto L_9C2;                                      /* 0x0CE9B8 bra */

L_9BA:
    d0 = (uint16_t)(d0 - 7u);                        /* 0x0CE9BA subq.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a4 + 0x10u))                   /* 0x0CE9BC cmp.w ; beq */
        goto L_9CA;

L_9C2:
    if (cmp2_inside(m, 0x000CE828u, d0))             /* 0x0CE9C2 cmp2.w ; bcc */
        goto L_9E0;

L_9CA:
    wr16(m, a4 + 0x16u, rd16(m, a4 + 0x10u));        /* 0x0CE9CA move.w $10(a4),$16(a4) */
    wr16(m, a4 + 0x1Au, 0u);                         /* 0x0CE9D0 clr.w */
    wr16(m, a4 + 0x1Eu, 0u);                         /* 0x0CE9D4 clr.w */
    wr16(m, a4 + 0x22u, 0u);                         /* 0x0CE9D8 clr.w */
    goto L_A64;                                      /* 0x0CE9DC bra.w */

L_9E0:
    if ((int16_t)rd16(m, a4 + 0x1Eu) >= 0)           /* 0x0CE9E0 tst.w ; bpl.w */
        goto L_A64;
    if (!cmp2_inside(m, 0x000CE830u, d0))            /* 0x0CE9E8 bcs */
        goto L_9CA;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x10u); /* 0x0CE9F0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu); /* 0x0CE9F4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x10u) + 0x0038u);    /* 0x0CE9F8 */
    push_long(m, r, 0x000CEA02u);                    /* 0x0CE9FC jsr $bd5d8 */
    d0 = (uint16_t)sub_bd5d8(m, r);
    if (d0 != 0x8000u)                               /* 0x0CEA02 bne */
        goto L_A24;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x10u); /* 0x0CEA08 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);         /* 0x0CEA0C/0x0CEA10 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x10u) + 0x003Eu);    /* 0x0CEA12 */
    push_long(m, r, 0x000CEA1Cu);                    /* 0x0CEA16 jsr $bd5d8 */
    d0 = (uint16_t)sub_bd5d8(m, r);
    if (d0 == 0x8000u)                               /* 0x0CEA1C beq */
        goto L_9CA;
    goto L_A2C;                                      /* 0x0CEA22 bra */

L_A24:
    d0 = (uint16_t)(d0 - 7u);                        /* 0x0CEA24 subq.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a4 + 0x10u))                   /* 0x0CEA26 cmp.w ; beq */
        goto L_9CA;

L_A2C:
    if ((int16_t)rd16(m, a4 + 0x08u) <= 0)           /* 0x0CEA2C tst.w ; ble */
        goto L_A64;
    wr32(m, a5 + 0x1BDCu, 0x00380000u);              /* 0x0CEA32 */
    wr32(m, a5 + 0x1BE0u, 0x00010000u);              /* 0x0CEA3A */
    /* 0x0CEA42 tst.w $1e(a4) ; 0x0CEA46 spl.b d0 ; 0x0CEA48 andi.w #$1,d0 */
    d0 = (uint16_t)(((int16_t)rd16(m, a4 + 0x1Eu) >= 0) ? 0x00FFu : 0x0000u);
    d0 &= 0x0001u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x1BD4u); /* 0x0CEA4C */
    if (((r->d[1] >> d0) & 1u) != 0u)                /* 0x0CEA50 btst.l d0,d1 ; bne */
        goto L_A64;
    wr32(m, a5 + 0x1BDCu, 0xFFC80000u);              /* 0x0CEA54 */
    wr32(m, a5 + 0x1BE0u, 0xFFFF0000u);              /* 0x0CEA5C */

L_A64:
    r->a[7] += 4u;                                   /* 0x0CEA64 rts */
}

/* 0x0CEB18: the platform-cell step, identical to the accepted Ea_0CEB18
 * except that its 0x0CEB90 beq lands on 0x0CEB9C (arrival), not on the rts:
 *   CEB88 move.w 0x10(a4),d0 ; CEB8C cmp.w 0x16(a4),d0 ; CEB90 beq.b $ceb9c
 * (0x0CEB92+0x0A), which the captures below exercise on every call. */
static void s_ceb18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    /* 0x0CEB18 move.w 0x22(a4),d0 ; 0x0CEB1C add.w 0x1E(a4),d0 ;
     * 0x0CEB20 clr.w 0x22(a4) ; 0x0CEB24 move.w d0,0x1A(a4) */
    d0 = (uint16_t)(rd16(m, a4 + 0x22u) + rd16(m, a4 + 0x1Eu));
    wr16(m, a4 + 0x22u, 0u);
    wr16(m, a4 + 0x1Au, d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 >= 0) {                          /* 0x0CEB28 bmi.b */
        r->d[1] = 0x0000003Au;                       /* 0x0CEB2A moveq #$3a,d1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu); /* 0x0CEB2C */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                  | (uint16_t)(0x003Au + rd16(m, a4 + 0x10u));  /* 0x0CEB30 */
        push_long(m, r, 0x000CEB3Au);                /* 0x0CEB34 jsr $bd516 */
        d0 = (uint16_t)sub_bd516(m, r);
        if (d0 == 0u)                                /* 0x0CEB3A beq.b */
            goto L_B88;
        wr16(m, a4 + 0x0Au, 0xFFFFu);                /* 0x0CEB3C */
        goto L_B9C;                                  /* 0x0CEB42 bra.b */
    }

    /* 0x0CEB44: falling delta, walk the column map 0x38 and 0x3E ahead. */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x10u); /* 0x0CEB44 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu); /* 0x0CEB48 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x10u) + 0x0038u);    /* 0x0CEB4C */
    push_long(m, r, 0x000CEB56u);                    /* 0x0CEB50 jsr $bd5d8 */
    d0 = (uint16_t)sub_bd5d8(m, r);
    if (d0 != 0x8000u)                               /* 0x0CEB56 bne.b */
        goto L_B78;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x10u); /* 0x0CEB5C */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);         /* 0x0CEB60/64 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a4 + 0x10u) + 0x003Eu);    /* 0x0CEB66 */
    push_long(m, r, 0x000CEB70u);                    /* 0x0CEB6A jsr $bd5d8 */
    d0 = (uint16_t)sub_bd5d8(m, r);
    if (d0 == 0x8000u)                               /* 0x0CEB70 beq.b */
        goto L_B80;
    goto L_B88;                                      /* 0x0CEB76 bra.b */

L_B78:
    d0 = (uint16_t)(d0 - 7u);                        /* 0x0CEB78 subq.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0x10u))  /* 0x0CEB7A cmp.w ; blt */
        goto L_B88;

L_B80:
    wr16(m, a4 + 0x0Au, 0x0001u);                    /* 0x0CEB80 */
    goto L_B9C;                                      /* 0x0CEB86 bra.b */

L_B88:
    d0 = rd16(m, a4 + 0x10u);                        /* 0x0CEB88 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a4 + 0x16u))                   /* 0x0CEB8C cmp.w ; beq $ceb9c */
        goto L_B9C;
    d0 = rd16(m, a4 + 0x1Au);                        /* 0x0CEB92 */
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) + d0)); /* 0x0CEB96 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                   /* 0x0CEB9A rts */
    return;

L_B9C:
    wr16(m, a4 + 0x1Eu, 0u);                         /* 0x0CEB9C clr.w */
    wr16(m, a4 + 0x1Au, 0u);                         /* 0x0CEBA0 */
    wr16(m, a4 + 0x04u, 0u);                         /* 0x0CEBA4 */
    wr16(m, a4 + 0x06u, 0x0080u);                    /* 0x0CEBA8 move.w #$80 */
    d0 = (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)); /* 0x0CEBAE/B2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    /* 0x0CEBB6 cmp2.w 0x0CEBD2(pc),d0: bounds {0x0000, 0x0070}; bcc 0x0CEBD0
     * leaves A4+0xA alone for a value inside the band. */
    if (cmp2_inside(m, 0x000CEBD4u, d0))
        goto L_BD0;
    wr16(m, a4 + 0x0Au, 0x0001u);                    /* 0x0CEBBE */
    if ((int16_t)d0 < (int16_t)rd16(m, 0x000CEBD4u))  /* 0x0CEBC4 cmp.w ; blt */
        goto L_BD0;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                    /* 0x0CEBCA */

L_BD0:
    r->a[7] += 4u;                                   /* 0x0CEBD0 rts */
}

int Ea_0CEA70(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000CEA74u);                    /* 0x0CEA70 bsr.w $ce944 */
    s_ce944(m, r);
    push_long(m, r, 0x000CEA78u);                    /* 0x0CEA74 bsr.w $ceb18 */
    s_ceb18(m, r);
    r->a[7] += 4u;                                   /* 0x0CEA78 rts */
    return 0;
}
