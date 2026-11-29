/* ROM 0x131BC8: loop tail of the "find a free 0x20-byte slot and randomise it"
 * scanner.  The entry itself is only
 *
 *   131BC8  51c9 ff7e   dbra d1,0x131B48
 *   131BCC  4e75        rts
 *
 * i.e. the dbra that closes the inner scan (0x131B48) and the rts used when the
 * scan ran the whole D1 table without a free slot.  The slot filler branches to
 * 0x131BCE, which bumps D6 by 0x10 and loops the OUTER counter D7 back to the
 * re-arming head at 0x131AF4 (that head lives before the entry, so it is
 * translated here as well).  Registers are the caller's on entry:
 *   A2 = first slot to test, D2 = 0x20 slot stride, D1 = 0x9f scan limit,
 *   A0 = the three-word mode table at A5+0x34F4, A1 = handler table 0x131BD8.
 *
 * Per slot (0x131B48): a non-zero first word means "taken" -> A2 += 0x20 and
 * dbra D1; a zero word means "free" -> write six random fields and go to the
 * outer re-arm. */

#include "ea_auto.h"

/* 0x001338: Work-RAM LCG.  A5-0x785E = (A5-0x785E)*7 + 5, then D0 = swap16 of
 * that long.  muls.l #$7 uses Dh:Dl = D0:D0, so only the low long survives the
 * move.l back to Work RAM, and the addq.l/add/move.l all act on D0. */
static uint32_t Sub_001338(const f3mem_t *m, uint32_t a5)
{
    uint32_t addr = a5 - 0x785Eu;
    uint32_t d0 = rd32(m, addr);                            /* 0x001338 move.l -$785e(a5),d0 */
    d0 = (uint32_t)((int64_t)(int32_t)d0 * 7) + 5u;         /* 0x00133C muls.l #$7,d0 ; 0x001344 addq.l #$5,d0 */
    wr32(m, addr, d0);                                      /* 0x001346 move.l d0,-$785e(a5) */
    d0 = (d0 << 16) | (d0 >> 16);                           /* 0x00134A swap d0 */
    return d0;                                              /* 0x00134C rts */
}

/* The four handlers behind `movea.l (A1,D0.w*4),A2 ; jsr (A2)` at 0x131B1A /
 * 0x131B2A: entry 0 is a bare rts, the other three rotate the three words at
 * (A0) and leave the loaded word in D0.w. */
static uint32_t Sub_131BD8(const f3mem_t *m, uint32_t target, uint32_t a0, uint32_t d0)
{
    uint16_t v;

    switch (target) {
    case 0x00131BD6u:                                       /* bare rts: nothing */
        break;
    case 0x00131BE8u:                                       /* swap (A0)+0 and (A0)+2 */
        v = rd16(m, a0 + 2u);                               /* 0x131BE8 move.w $2(a0),d0 */
        wr16(m, a0 + 2u, rd16(m, a0 + 0u));                 /* 0x131BEC move.w (a0),$2(a0) */
        wr16(m, a0 + 0u, v);                                /* 0x131BF0 move.w d0,(a0) */
        d0 = (d0 & 0xFFFF0000u) | v;
        break;
    case 0x00131BF4u:                                       /* swap (A0)+2 and (A0)+4 */
        v = rd16(m, a0 + 4u);                               /* 0x131BF4 move.w $4(a0),d0 */
        wr16(m, a0 + 4u, rd16(m, a0 + 2u));                 /* 0x131BF8 move.w $2(a0),$4(a0) */
        wr16(m, a0 + 2u, v);                                /* 0x131BFE move.w d0,$2(a0) */
        d0 = (d0 & 0xFFFF0000u) | v;
        break;
    case 0x00131C04u:                                       /* swap (A0)+0 and (A0)+4 */
        v = rd16(m, a0 + 0u);                               /* 0x131C04 move.w (a0),d0 */
        wr16(m, a0 + 0u, rd16(m, a0 + 4u));                 /* 0x131C06 move.w $4(a0),(a0) */
        wr16(m, a0 + 4u, v);                                /* 0x131C0A move.w d0,$4(a0) */
        d0 = (d0 & 0xFFFF0000u) | v;
        break;
    default:
        break;
    }
    return d0;                                              /* 0x131BF2/0x131C02/0x131C0E rts */
}

int Ea_131BC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t w;

    /* 0x131BC8 dbra d1,0x131B48 -- entered here, so the first scan step is
     * taken before the "taken?" test. */
    d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu);
    if ((d1 & 0xFFFFu) == 0xFFFFu)
        goto lab_131BCC;                                    /* 0x131BCC rts: table full */

lab_131B48:
    if (rd16(m, a2) != 0u) {                                /* 0x131B48 tst.w (a2) */
        /* 0x131B4A bne.w 0x131BC6 */
        a2 += d2;                                           /* 0x131BC6 adda.l d2,a2 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu);    /* 0x131BC8 dbra d1,0x131B48 */
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            goto lab_131BCC;                                /* 0x131BCC rts */
        goto lab_131B48;
    }

    /* Free slot: build the record at (A2). */
    wr16(m, a2 + 0u, d3 & 0xFFFFu);                         /* 0x131B4E move.w d3,(a2) */

    d0 = Sub_001338(m, a5);                                 /* 0x131B50 jsr 0x1338 */
    d0 &= 0x00000003u;                                      /* 0x131B56 andi.l #$3,d0 */
                                                            /* 0x131B5C divu.w #$2,d0 */
    w = d0 & 0xFFFFu;
    d0 = ((((w % 2u) & 0xFFFFu) << 16) | ((w / 2u) & 0xFFFFu));
    d0 = (d0 << 16) | (d0 >> 16);                           /* 0x131B60 swap d0 */
    wr16(m, a2 + 2u, d0 & 0xFFFFu);                         /* 0x131B62 move.w d0,$2(a2) */

    d0 = Sub_001338(m, a5);                                 /* 0x131B66 jsr 0x1338 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x0003u);   /* 0x131B6C andi.w #$3,d0 */
    wr16(m, a2 + 4u, d0 & 0xFFFFu);                         /* 0x131B70 move.w d0,$4(a2) */
    wr16(m, a2 + 6u, d5 & 0xFFFFu);                         /* 0x131B74 move.w d5,$6(a2) */

    d0 = Sub_001338(m, a5);                                 /* 0x131B78 jsr 0x1338 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x003Fu);   /* 0x131B7E andi.w #$3f,d0 */
    d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) - 0x50u) & 0xFFFFu); /* 0x131B82 subi.w #$50,d0 */
    wr16(m, a2 + 8u, d0 & 0xFFFFu);                         /* 0x131B86 move.w d0,$8(a2) */

    d0 = Sub_001338(m, a5);                                 /* 0x131B8A jsr 0x1338 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x000Fu);   /* 0x131B90 andi.w #$f,d0 */
    d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) + (d6 & 0xFFFFu)) & 0xFFFFu); /* 0x131B94 add.w d6,d0 */
    wr16(m, a2 + 0x0Cu, d0 & 0xFFFFu);                      /* 0x131B96 move.w d0,$c(a2) */

    d0 = Sub_001338(m, a5);                                 /* 0x131B9A jsr 0x1338 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);        /* 0x131BA0 ext.l d0 */
    d0 = d0 << 4;                                           /* 0x131BA2 lsl.l #$4,d0 */
    d0 += 0x00180000u;                                      /* 0x131BA4 addi.l #$180000,d0 */
    wr32(m, a2 + 0x10u, d0);                                /* 0x131BAA move.l d0,$10(a2) */

    d0 = Sub_001338(m, a5);                                 /* 0x131BAE jsr 0x1338 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);        /* 0x131BB4 ext.l d0 */
    d0 = d0 << 2;                                           /* 0x131BB6 lsl.l #$2,d0 */
    d0 += 0xFFFC0000u;                                      /* 0x131BB8 addi.l #$fffc0000,d0 */
    wr32(m, a2 + 0x14u, d0);                                /* 0x131BBE move.l d0,$14(a2) */

    /* 0x131BC2 bra.w 0x131BCE */
    d6 = (d6 & 0xFFFF0000u) | (((d6 & 0xFFFFu) + 0x10u) & 0xFFFFu); /* 0x131BCE addi.w #$10,d6 */
    d7 = (d7 & 0xFFFF0000u) | ((d7 - 1u) & 0xFFFFu);        /* 0x131BD2 dbra d7,0x131AF4 */
    if ((d7 & 0xFFFFu) == 0xFFFFu)
        goto lab_131BCC;                                    /* 0x131BD6 rts */

    /* Outer-loop head: 0x131AF4 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34F2u);        /* 0x131AF4 move.w $34f2(a5),d0 */
    if ((d0 & 0x8000u) != 0u) {
        /* 0x131AF8 bpl.w 0x131B36 not taken: rebuild the mode table, then let
         * two random handlers permute it. */
        wr16(m, a0 + 0u, 1u);                               /* 0x131AFC move.w #$1,(a0) */
        wr16(m, a0 + 2u, 2u);                               /* 0x131B00 move.w #$2,$2(a0) */
        wr16(m, a0 + 4u, 3u);                               /* 0x131B06 move.w #$3,$4(a0) */

        d0 = Sub_001338(m, a5);                             /* 0x131B0C jsr 0x1338 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x0003u); /* 0x131B12 andi.w #$3,d0 */
        a2 = rd32(m, a1 + (d0 & 0xFFFFu) * 4u);             /* 0x131B16 movea.l (a1,d0.w*4),a2 */
        d0 = Sub_131BD8(m, a2, a0, d0);                     /* 0x131B1A jsr (a2) */

        d0 = Sub_001338(m, a5);                             /* 0x131B1C jsr 0x1338 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x0003u); /* 0x131B22 andi.w #$3,d0 */
        a2 = rd32(m, a1 + (d0 & 0xFFFFu) * 4u);             /* 0x131B26 movea.l (a1,d0.w*4),a2 */
        d0 = Sub_131BD8(m, a2, a0, d0);                     /* 0x131B2A jsr (a2) */

        wr16(m, a5 + 0x34F2u, 2u);                          /* 0x131B2C move.w #$2,$34f2(a5) */
        d0 = (d0 & 0xFFFF0000u) | 2u;                       /* 0x131B32 move.w #$2,d0 */
    }

    /* 0x131B36 move.w (a0,d0.w*2),d3 -- d0.w is the mode index */
    d3 = (d3 & 0xFFFF0000u) |
         rd16(m, a0 + ((uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu)) * 2u);
    /* 0x131B3A subq.w #$1,$34f2(a5) */
    wr16(m, a5 + 0x34F2u, (uint16_t)(rd16(m, a5 + 0x34F2u) - 1u));
    a2 = a5 - 0x4F70u;                                      /* 0x131B3E lea -$4f70(a5),a2 */
    d2 = 0x20u;                                             /* 0x131B42 moveq #$20,d2 */
    d1 = (d1 & 0xFFFF0000u) | 0x009Fu;                      /* 0x131B44 move.w #$9f,d1 */
    goto lab_131B48;

lab_131BCC:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                                      /* the rts pops the caller's PC */
    return 0;
}
