/* ROM 0x0A89B8: the same "descend to the floor" step as 0x0A89B8 for the
 * actors on script 0x0A92CA. 0x04466 refreshes the ground box; if the ground
 * track A4+0x4A is 0..0x1F from the probed surface the step dispatches right
 * away, otherwise 0x045B2 probes the solid map and the live boxes and, when
 * nothing blocks, the actor switches to script 0x0A92CA (0x0A9302 for states 2
 * and 4), arms A4+0x68 with 0x10000, points A4+0x20 at its own +0x34 and clears
 * A4+0x44. The step then tail-jumps through the object's handler slot
 * (0x03FDE -> *A4+0x14, or 0x03FE4 -> *A4+0x18). */
#include "ea_auto.h"

/* 0x00456E: hand (x, y-0x28..y-2) to the 0x0BDB38 range lookup, then pop the
 * answer key into D0.w and the answer record pointer into A0. */
static void h_456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x00456E */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004572 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x004578 subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00457C subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x00457E */
    push_word(m, r, lo);                           /* 0x004580 */
    push_word(m, r, x);                            /* 0x004582 */
    push_long(m, r, 0x00458Au);                    /* 0x004584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;                                 /* 0x00458E rts */
    r->a[7] += 4u;
}

/* 0x004590: the same lookup through 0x0BDD0E. */
static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004590 */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004594 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x00459A subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00459E subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x0045A0 */
    push_word(m, r, lo);                           /* 0x0045A2 */
    push_word(m, r, x);                            /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                    /* 0x0045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;                                 /* 0x0045B0 rts */
    r->a[7] += 4u;
}

/* 0x004466: refresh the actor's ground box. Probe 8 units above the actor,
 * store the surface at A4+0xBE and the record's four words at A4+0xC0..0xC6,
 * walk A4+0x4A by +0x18000 / -0x10000 (long) towards the surface, then widen
 * the A4+0xC0 / A4+0xC2 limits with the 0x0BDB38 / 0x0BDD0E answers. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x004466 move.w $46(a4),d0 ; 0x00446A move.w $4a(a4),d1 ;
     * 0x00446E addi.w #$0,d0 ; 0x004472 addi.w #$fff8,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u));
    push_long(m, r, 0x00447Cu);                    /* 0x004476 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);
    /* 0x00447C move.w d0,$be(a4) ; 0x004480..0x004490 the record words */
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));
    /* 0x004496 cmp.w $4a(a4),d0 ; beq ; blt -> down, else up */
    if ((int16_t)(uint16_t)r->d[0] != (int16_t)rd16(m, a4 + 0x4Au)) {
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au))
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }
    /* 0x0044B0 movem.l d0,-(a7) ; 0x0044B4 bsr.w $456e */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0044B8u);
    h_456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);    /* 0x0044BE */
    /* 0x0044C2 bsr.w $4590 */
    push_long(m, r, 0x0044C6u);
    h_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);    /* 0x0044CC */
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* cmp2.w bounds at addr: carry (bcs) means "outside". */
static int cmp2_out_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x0BD516: the solid-tile bit of the map grid at (D0.w,D1.w). The grid origin
 * is A5+0x998/0x99A (one step = 4 columns and 2 rows), the row list base is the
 * long at A5+0x994 and each row's bitmap is reached through its leading word
 * offset. Z is clear (1 here) when the bit under D0.w mod 32 is set. */
static int solid_tile(const f3mem_t *m, uint32_t a5, uint16_t x, uint16_t y,
                      uint32_t *a0p)
{
    uint16_t col = (uint16_t)((int16_t)(uint16_t)(x - rd16(m, a5 + 0x998u)) >> 2);
    uint16_t row;
    uint32_t table, a0;
    uint16_t bit;

    if (col >= rd16(m, a5 + 0x99Cu))               /* 0x0BD51C cmp.w / 0x0BD520 bcc */
        return 0;                                  /* 0x0BD542 moveq #$0,d0 */
    row = (uint16_t)((int16_t)(uint16_t)(y - rd16(m, a5 + 0x99Au)) >> 1);
    if (row >= rd16(m, a5 + 0x99Eu))               /* 0x0BD528 cmp.w / 0x0BD52C bcc */
        return 0;
    table = rd32(m, a5 + 0x994u);                  /* 0x0BD530 movea.l $994(a5),a0 */
    a0 = table + (uint32_t)(int32_t)(int16_t)rd16(m, table + 2u * (uint32_t)row);
    *a0p = a0;
    bit = (uint16_t)(col & 0x1Fu);                 /* 0x0BD538 bftst (a0){d0:1} */
    return (rd8(m, a0 + (uint32_t)(bit >> 3)) & (uint8_t)(0x80u >> (bit & 7u))) != 0;
}

/* 0x0BD546: the solid bitmap first, then the live object boxes at 0x41B81C
 * (count 0x41B818, bit 15 = no list): 1 = inside the +0x34/+0x3C box, 2 =
 * inside the +0x24/+0x2C box, 0 = no hit, and the untouched probe X when the
 * map tile is solid. D2/A1 are saved; A0 leaks out as the last record. */
static uint16_t box_probe(const f3mem_t *m, uint32_t a5, uint16_t x, uint16_t y,
                          uint32_t *a0p)
{
    uint32_t a0 = *a0p;
    uint16_t n;

    if (solid_tile(m, a5, x, y, &a0)) {            /* 0x0BD54C bne.b $bd59c */
        *a0p = a0;
        return x;                                  /* rts with D0 = the probe */
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {         /* 0x0BD552 tst.w / bmi */
        *a0p = a0;
        return 0;                                  /* 0x0BD59A moveq #$0,d0 */
    }
    n = rd16(m, 0x41B818u);
    for (;;) {                                     /* 0x0BD56A movea.l (a1)+,a0 */
        a0 = rd32(m, 0x41B81Cu + 4u * (uint32_t)(uint16_t)(rd16(m, 0x41B818u) - n));
        if (!cmp2_out_w(m, a0 + 0x34u, x)) {       /* 0x0BD56C cmp2 / bcs */
            if (!cmp2_out_w(m, a0 + 0x3Cu, y)) {   /* 0x0BD574 / bcc $bd5a6 */
                *a0p = a0;
                return 1;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; beq $bd592 */
        if (rd32(m, a0 + 0x24u) != 0u
            && !cmp2_out_w(m, a0 + 0x24u, x)       /* 0x0BD582 / bcs $bd592 */
            && !cmp2_out_w(m, a0 + 0x2Cu, y)) {    /* 0x0BD58A / bcc $bd59e */
            *a0p = a0;
            return 2;
        }
        if (n == 0u)                               /* 0x0BD592 dbra d2 */
            break;
        n = (uint16_t)(n - 1u);
    }
    *a0p = a0;
    return 0;
}

/* 0x0045B2: is the actor's footing blocked? Probes (x, y+1); a solid map tile
 * comes back as the probe X, a box hit as 1 or 2, nothing as 0. Negative probe
 * results read back as -1. */
static uint16_t h_45B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t d0 = box_probe(m, r->a[5], rd16(m, a4 + 0x46u),
                            (uint16_t)(rd16(m, a4 + 0x4Au) + 1u), &a0);

    r->a[0] = a0;
    if ((int16_t)d0 < 0)                           /* 0x0045C2 blt.w $45d6 */
        d0 = 0xFFFFu;                              /* 0x0045D6 move.w #$ffff,d0 */
    else if (d0 == 0u)                             /* 0x0045C6 beq.w $45dc */
        d0 = 0u;                                   /* 0x0045DC moveq #$0,d0 */
    /* 0x0045CA cmpi.w #$2,d0: both arms fall into the rts */
    return d0;
}

int Ea_0A89B8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0;

    push_long(m, r, 0x000B09A4u);                  /* 0x0A89B8 jsr $4466.w */
    h_4466(m, r);

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x4Au)));
    r->d[0] = d0;                                  /* 0x0A89BC sub.w $4a(a4),d0 */
    /* 0x0A89C0 blt.b $b09b0 (negative -> the probe path) ;
     * 0x0A89C2 cmpi.w #$20,#d0 ; 0x0A89C6 blt.b $b09ec (0..0x1F -> straight to
     * the dispatch) ; 0x20 and above fall through into the probe path too. */
    if ((int16_t)(uint16_t)d0 < 0
        || (int16_t)(uint16_t)d0 >= 0x20) {
        uint16_t hit;

        push_long(m, r, 0x000B09B4u);              /* 0x0A89C8 jsr $45b2.w */
        hit = h_45B2(m, r);
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u)                             /* 0x0A89CC tst.w / bne */
            goto dispatch;                         /* 0x0A89CE bne.b $b09ec */

        wr32(m, a4 + 0x68u, 0x00010000u);          /* 0x0A89D0 */
        d0 = 0x000A92CAu;                          /* 0x0A89D8 move.l #$b133c,d0 */
        if (rd16(m, a4 + 0x62u) == 2u              /* 0x0A89DE cmpi.w #$2 */
            || rd16(m, a4 + 0x62u) == 4u)          /* 0x0A89E6 cmpi.w #$4 */
            d0 = 0x000A9302u;                      /* 0x0A89EE move.l #$b136e,d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x1Cu, d0);                   /* 0x0A89F4 move.l d0,$1c(a4) */
        r->a[0] = a4 + 0x34u;                      /* 0x0A89F8 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);              /* 0x0A89FC move.l a0,$20(a4) */
        wr16(m, a4 + 0x44u, 0u);                   /* 0x0A8A00 clr.w $44(a4) */
    }

dispatch:
    /* 0x0A8A04 jmp $3fde.w: 0x03FDE jmp ([$14,a4]), and 0x03FE4 (the handler
     * slot's trampoline) jmp ([$18,a4]). A tail jump pushes no return address,
     * so the callee's rts pops ours. */
    {
        uint32_t target = rd32(m, a4 + 0x14u);
        for (unsigned hop = 0; hop < 4u && target == 0x00003FE4u; ++hop)
            target = rd32(m, a4 + 0x18u);
        if (target != 0x000A8BA4u)
            return -1;                             /* handler not decompiled */
        return Ea_0A8BA4(m, r);
    }
}
