/* ROM 0x14F78E: vertical/horizontal move of a "floating" object with solid
 * collision. If +0x4A has not reached the +0xBC limit yet the +0x68 velocity
 * (plus +0x90) is integrated into it, otherwise +0x4A is clamped to +0xBC and
 * +0x4C/+0x68 are cleared. The previous contact (+0xC6) is dropped, the probe
 * 0x0BD546 re-tests the new (x,y), a hit is stored back into +0xC6, and its
 * +0x18/+0x1A correction words push +0x46/+0x4A. Then 0x14F550 re-samples the
 * map span and 0x14F5BA applies the +0x64 x velocity with the +0xBE/+0xC0
 * wall clamp, ending in the tail dispatch 0x3A9A through *(A4+0x10).
 *
 *   14F78E  d0 = $4a(a4) ; cmp.w $bc(a4),d0 ; bge 14F7A8
 *   14F79A  d1 = $68(a4) ; add.l $90(a4),d1 ; $68(a4) = d1 ; bra 14F7B6
 *   14F7A8  $4a(a4) = $bc(a4) ; clr.w $4c(a4) ; clr.l $68(a4)
 *   14F7B6  a0 = $c6(a4) ; $c6(a4) = 0 ; d1 = $4a(a4) ; d0 = $46(a4)
 *   14F7CA  jsr 0BD546 ; ble +6 ; $c6(a4) = a0
 *   14F7D8  if ($c6(a4)) { a0 = $c6(a4) ; $46(a4) += $18(a0) ; $4a(a4) += $1a(a0) }
 *   14F7F4  push $4a(a4), $46(a4) ; jsr 14F550 ; addq.w #4,a7 ; jsr 14F5BA
 *   14F806  jmp 3A9A */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: the C flag is set when v is outside the signed bounds pair. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD516: probe the tile map at (D0.w,D1.w); returns non-zero (and leaves
 * the flags N=1/Z=0) when the tile's bit 0 is set. Off-map returns 0. */
static int Sub_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0 = r->a[0];

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));  /* 0x0BD516 sub.w */
    d0 = (uint16_t)((int16_t)d0 >> 2);            /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {  /* 0x0BD51C cmp/bcc */
        r->d[0] = 0u;                             /* 0x0BD542 moveq #0,d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[0] = a0;
        return 0;
    }
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));  /* 0x0BD522 sub.w */
    d1 = (uint16_t)((int16_t)d1 >> 1);            /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {  /* 0x0BD528 cmp/bcc */
        r->d[0] = 0u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[0] = a0;
        return 0;
    }

    {                                             /* 0x0BD52E ext.l d0 */
        uint32_t d0x = (uint32_t)(int32_t)(int16_t)d0;
        int set;

        a0 = rd32(m, a5 + 0x0994u);               /* 0x0BD530 movea.l $994(a5),a0 */
        a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(
                 m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 2)); /* 0x0BD534 adda.w */
        /* 0x0BD538 bftst (a0){0:1}: ext word 0x0801 has bit 11 set, so the bit
         * offset comes from D0 (the ext.l'd column, width 1), counted from the
         * MSB of the byte at A0. */
        set = (rd8(m, a0 + (uint32_t)((int32_t)d0x >> 3))
               & (0x80u >> ((unsigned)d0x & 7u))) != 0u;
        /* 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
        r->d[0] = (d0x & 0xFFFF0000u) | (set ? 0xFFFFu : 0x0000u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[0] = a0;
        return set;
    }
}

/* 0x0BD546: tile probe + world-object box scan. Returns 1 when the ROM's
 * following `ble` would be taken (no usable hit: D0 <= 0 or the tile hit
 * path that leaves N set); returns 0 when D0.w = 1/2 with A0 = the object. */
static int Sub_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0s = r->d[0], d1s = r->d[1];
    uint16_t d2;
    uint32_t a0, a1;

    if (Sub_0BD516(m, r)) {                       /* 0x0BD54A bsr */
        r->a[7] += 4u;                            /* 0x0BD59C rts */
        return 1;                                 /* 0x0BD550 bne -> 0x0BD59C */
    }
    /* 0x0BD54C movem.w (a7)+,d0-d1 restores the low words; the flags above
     * (Z set) survive, so the scan below always runs. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(d0s);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(d1s);

    if ((int16_t)rd16(m, 0x41B818u) < 0) {        /* 0x0BD552 tst.w/bmi */
        r->d[0] = 0u;                             /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;                            /* 0x0BD59C rts */
        return 1;
    }

    d2 = rd16(m, 0x41B818u);                      /* 0x0BD55E move.w, dbra count */
    a1 = 0x41B81Cu;                               /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                         /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        if (!outside(m, a0 + 0x0034u, (uint16_t)r->d[0]) &&   /* 0x0BD56C bcs */
            !outside(m, a0 + 0x003Cu, (uint16_t)r->d[1])) {   /* 0x0BD574 bcc */
            r->d[0] = 1u;                         /* 0x0BD5A6 moveq #1,d0 */
            r->a[7] += 4u;                        /* 0x0BD5A4 rts */
            return 0;
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {        /* 0x0BD57C tst.l/beq */
            if (!outside(m, a0 + 0x0024u, (uint16_t)r->d[0]) && /* 0x0BD582 bcs */
                !outside(m, a0 + 0x002Cu, (uint16_t)r->d[1])) { /* 0x0BD58A bcc */
                r->d[0] = 2u;                     /* 0x0BD59E moveq #2,d0 */
                r->a[7] += 4u;                    /* 0x0BD5A4 rts */
                return 0;
            }
        }
        if (d2 == 0u)                             /* 0x0BD592 dbra d2 */
            break;
        d2 = (uint16_t)(d2 - 1u);
    }
    r->d[0] = 0u;                                 /* 0x0BD59A moveq #0,d0 */
    r->a[7] += 4u;                                /* 0x0BD59C rts */
    return 1;
}

/* 0x14F550: sample the map span at (x,y) through 0x0BD9F2 into +0xBC..+0xC4,
 * then re-run the 0x0BD546 probe and keep the contact in +0xC6. */
static void Sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    r->d[1] = rd16(m, a4 + 0x004Au);              /* 0x14F550 move.w (clears upper) */
    r->d[0] = rd16(m, a4 + 0x0046u);              /* 0x14F554 */
    push_long(m, r, 0x14F55Eu);                   /* 0x14F558 jsr $0BD9F2 */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);     /* 0x14F55E move.w d0,$bc(a4) */
    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x0u));    /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x2u));    /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x4u));    /* 0x14F56Cu */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x6u));    /* 0x14F572 */
    r->d[1] = (uint16_t)r->d[0];                  /* 0x14F578 move.w d0,d1 */
    r->d[0] = rd16(m, a4 + 0x0046u);              /* 0x14F57A move.w (clears upper) */
    push_long(m, r, 0x14F584u);                   /* 0x14F57E jsr $0BD546 */
    if (Sub_0BD546(m, r))                         /* 0x14F584 ble.w $14F58E */
        wr32(m, a4 + 0x00C6u, 0u);                /* 0x14F58E move.l #0,$c6(a4) */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);           /* 0x14F588 move.l a0,$c6(a4) */
    r->a[7] += 4u;                                /* 0x14F596 rts */
}

/* 0x14F5BA: integrate the +0x64 velocity into +0x46 and clamp it to the
 * +0xBE/+0xC0 walls when +0xC2/+0xC4 allow it, then integrate +0x68 into
 * +0x4A. */
static void Sub_14F5BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    d0 = rd32(m, a4 + 0x0064u);                   /* 0x14F5BA move.l $64(a4),d0 */
    wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + d0); /* 0x14F5BE add.l */

    d0 = rd16(m, a4 + 0x0046u);                   /* 0x14F5C2 move.w $46(a4),d0 */
    if ((int16_t)d0 >= (int16_t)rd16(m, a4 + 0x00BEu)) { /* 0x14F5C6 bge */
        d0 = rd16(m, a4 + 0x0046u);               /* 0x14F5E0 */
        if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x00C0u) && /* 0x14F5E4 ble */
            rd16(m, a4 + 0x00C4u) != 0u) {        /* 0x14F5EC beq */
            wr16(m, a4 + 0x0046u, rd16(m, a4 + 0x00C0u)); /* 0x14F5F4 */
        }
    } else if (rd16(m, a4 + 0x00C2u) != 0u) {     /* 0x14F5CE beq */
        wr16(m, a4 + 0x0046u, rd16(m, a4 + 0x00BEu)); /* 0x14F5D6 */
    }

    d0 = rd32(m, a4 + 0x0068u);                   /* 0x14F5FA move.l $68(a4),d0 */
    wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + d0); /* 0x14F5FE add.l */
    r->d[0] = d0;
    r->a[7] += 4u;                                /* 0x14F602 rts */
}

int Ea_14F78E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;

    d0 = rd16(m, a4 + 0x004Au);                   /* 0x14F78E move.w $4a(a4),d0 */
    if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0x00BCu)) { /* 0x14F792 bge.w */
        d1 = rd32(m, a4 + 0x0068u);               /* 0x14F79A */
        d1 = d1 + rd32(m, a4 + 0x0090u);          /* 0x14F79E */
        wr32(m, a4 + 0x0068u, d1);                /* 0x14F7A2 */
        r->d[1] = d1;
    } else {
        wr16(m, a4 + 0x004Au, rd16(m, a4 + 0x00BCu)); /* 0x14F7A8 */
        wr16(m, a4 + 0x004Cu, 0u);                /* 0x14F7AE clr.w */
        wr32(m, a4 + 0x0068u, 0u);                /* 0x14F7B2 clr.l */
    }
    r->d[0] = (uint16_t)d0;                       /* 0x14F78E move.w clears upper */

    a0 = rd32(m, a4 + 0x00C6u);                   /* 0x14F7B6 movea.l $c6(a4),a0 */
    wr32(m, a4 + 0x00C6u, 0u);                    /* 0x14F7BA move.l #0,$c6(a4) */
    d1 = rd16(m, a4 + 0x004Au);                   /* 0x14F7C2 move.w (clears upper) */
    d0 = rd16(m, a4 + 0x0046u);                   /* 0x14F7C6 move.w (clears upper) */
    r->d[1] = d1;
    r->d[0] = d0;

    push_long(m, r, 0x14F7D0u);                   /* 0x14F7CA jsr $0BD546 */
    if (!Sub_0BD546(m, r))                        /* 0x14F7D0 ble.w $14F7D8 */
        wr32(m, a4 + 0x00C6u, a0);                /* 0x14F7D4 move.l a0,$c6(a4) */

    if (rd32(m, a4 + 0x00C6u) != 0u) {            /* 0x14F7D8 tst.l/beq.w */
        a0 = rd32(m, a4 + 0x00C6u);               /* 0x14F7E0 movea.l */
        r->a[0] = a0;
        d0 = rd16(m, a0 + 0x0018u);               /* 0x14F7E4 */
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + d0)); /* 0x14F7E8 */
        d0 = rd16(m, a0 + 0x001Au);               /* 0x14F7EC */
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + d0)); /* 0x14F7F0 */
    }

    /* 0x14F7F4: push the (x,y) args, then jsr 0x14F550 and drop them. */
    push_word(m, r, rd16(m, a4 + 0x004Au));
    push_word(m, r, rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x14F800u);                   /* 0x14F7FC jsr $14F550 */
    Sub_14F550(m, r);
    r->a[7] += 4u;                                /* 0x14F800 addq.w #4,a7 */
    push_long(m, r, 0x14F806u);                   /* 0x14F802 jsr $14F5BA */
    Sub_14F5BA(m, r);

    r->a[0] = rd32(m, a4 + 0x0010u);              /* 0x003A9A movea.l $10(a4),a0 */
    switch (r->a[0]) {                            /* 0x003A9E jmp (a0) */
    case 0x1550F4u: return Ea_1550F4(m, r);
    case 0x003AACu: return Ea_003AAC(m, r);
    case 0x003B96u: return Ea_003B96(m, r);
    default: return -1;
    }
}
