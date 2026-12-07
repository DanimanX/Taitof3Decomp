/* ROM 0x0B0470: footing probe of the actor at A4. 0x0045B2 probes (x, y+1);
 * a positive answer adds the probed record's step (+0x18/+0x1A at A0) to the
 * actor's position, sets the "moved" bit A4+0x5E{4:1} and, while the delta-y
 * is non-zero, runs the A4+0xE4 hold timer and the A4+0x94 cadence counter
 * (over 4 -> clear it, 0x0B025A drops the A4+0x5E bits 7/6). Every exit
 * tail-jumps into the handler dispatch 0x3FD8 -> *A4+0x10 (0x0B0A24:
 * refresh the ground box, then 0x3FDE -> *A4+0x14 -> 0x3FE4 -> *A4+0x18). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w bounds pair {lo, hi} at addr: 1 when v is outside the signed range. */
static int cmp2_out_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x00456E: hand (x, y-0x28..y-2) to the 0x0BDB38 range lookup, then pop the
 * answer key into D0.w and the answer record pointer into A0. Pops its own
 * return address. */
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
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x00458E rts */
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
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0045B0 rts */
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
    /* 0x004496 cmp.w $4a(a4),d0 ; 0x00449A beq ; 0x00449C blt -> down, else up */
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
    /* 0x0044B8 cmp.w $c0(a4),d0 ; 0x0044BC ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);    /* 0x0044BE */
    /* 0x0044C2 bsr.w $4590 */
    push_long(m, r, 0x0044C6u);
    h_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; 0x0044CA bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);    /* 0x0044CC */
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* 0x0BD516: solid-tile bit of the map grid at (D0.w,D1.w). The grid origin is
 * A5+0x998/0x99A (one step = 4 columns / 2 rows), the row list base is the
 * long at A5+0x994 and each row's bitmap hangs off its leading word. Returns
 * 1 when the bit under D0.w mod 32 is set, 0 when clear or out of range. */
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

/* 0x0BD546: solid bitmap first, then the live object boxes at 0x41B81C (count
 * 0x41B818, bit 15 = no list). Returns 1 = map tile solid, 2 = inside the
 * +0x34/+0x3C box, 3 = inside the +0x24/+0x2C box, 0 = no hit. D2/A1 are
 * saved; A0 leaks out as the tile bitmap / the last record examined. */
static uint16_t box_probe(const f3mem_t *m, uint32_t a5, uint16_t x, uint16_t y,
                          uint32_t *a0p)
{
    uint32_t a0 = *a0p;
    uint16_t n;

    if (solid_tile(m, a5, x, y, &a0)) {            /* 0x0BD54C bne.b $bd59c */
        *a0p = a0;
        return 1u;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {         /* 0x0BD552 tst.w / bmi */
        *a0p = a0;
        return 0u;                                 /* 0x0BD59A moveq #$0,d0 */
    }
    n = rd16(m, 0x41B818u);
    for (;;) {                                     /* 0x0BD56A movea.l (a1)+,a0 */
        a0 = rd32(m, 0x41B81Cu + 4u * (uint32_t)(uint16_t)(rd16(m, 0x41B818u) - n));
        if (!cmp2_out_w(m, a0 + 0x34u, x)) {       /* 0x0BD56C cmp2 / bcs */
            if (!cmp2_out_w(m, a0 + 0x3Cu, y)) {   /* 0x0BD574 / bcc $bd5a6 */
                *a0p = a0;
                return 2u;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; beq $bd592 */
        if (rd32(m, a0 + 0x24u) != 0u
            && !cmp2_out_w(m, a0 + 0x24u, x)       /* 0x0BD582 / bcs $bd592 */
            && !cmp2_out_w(m, a0 + 0x2Cu, y)) {    /* 0x0BD58A / bcc $bd59e */
            *a0p = a0;
            return 3u;
        }
        if (n == 0u)                               /* 0x0BD592 dbra d2 */
            break;
        n = (uint16_t)(n - 1u);
    }
    *a0p = a0;
    return 0u;
}

/* 0x0045B2: is the actor's footing blocked? Probes (x, y+1); the answer lands
 * in D0.w as -1 (solid map tile), 0 (nothing), 1 or 2 (live box). D0's upper
 * word keeps the actor x it was loaded from, D1 keeps y+1, A0 leaks. */
static void h_45B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x0045B2 move.w $46(a4),d0 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) + 1u); /* 0x0045B6 / 0x0045BA addq.w */
    uint16_t hit = box_probe(m, r->a[5], x, y, &a0);

    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(x);                    /* D0/D1 restored by 0x0BD54C */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(y);
    r->a[0] = a0;
    /* 0x0045C2 blt.w $45d6 / 0x0045C6 beq.w $45dc / 0x0045CA cmpi.w #$2,d0:
     * every arm converges on 0x0045E0 rts. */
    if (hit == 1u)                                 /* tile bit set -> N, blt */
        r->d[0] = wset(r->d[0], 0xFFFFu);
    else if (hit == 0u)                            /* Z set -> beq */
        r->d[0] = 0u;                              /* 0x0045DC moveq #$0,d0 */
    else if (hit == 2u)                            /* 0x0045CA cmpi.w #$2,d0 */
        r->d[0] = 2u;
    else
        r->d[0] = 1u;
}

/* 0x0B025A: drop the A4+0x5E bits {7:1} and {6:1}, then return to 0x0B04B0. */
static void h_0B025A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & 0xFEu)); /* 0x0B025A bfclr {7:1} */
    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & 0xFDu)); /* 0x0B0260 bfclr {6:1} */
    r->a[7] += 4u;                                 /* 0x0B0266 rts */
}

/* 0x003FD8 / 0x003FDE / 0x003FE4: the object's handler dispatch, each slot a
 * plain `jmp ([d16,a4])`. Reaching 0x0B0A24 means refresh the ground box and
 * continue through 0x003FDE; the chain ends in a real rts that pops the
 * caller's return address (no return address is pushed by a tail jump). */
static int tail_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                           /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x10u);
            break;
        case 0x00003FDEu:                           /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x14u);
            break;
        case 0x00003FE4u:                           /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x18u);
            break;
        case 0x000B0A24u:                           /* jsr $4466 ; jmp $3fde */
            push_long(m, r, 0x000B0A28u);
            h_4466(m, r);
            t = rd32(m, a4 + 0x14u);                /* 0x0B0A28 jmp $3fde.w */
            break;
        case 0x00003FEAu: return Ea_003FEA(m, r);   /* 0x003FEA bsr $3ff4 */
        case 0x00003FF4u: return Ea_003FF4(m, r);   /* the physics body */
        case 0x000B0BE0u: return Ea_0B0BE0(m, r);   /* the actor's tick */
        default: return -1;                         /* handler not decompiled */
        }
    }
    return -1;
}

static int ea_0b0470_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t dy;

    push_long(m, r, 0x000B0474u);                  /* 0x0B0470 jsr $45b2.w */
    h_45B2(m, r);
    if ((int16_t)(uint16_t)r->d[0] <= 0)           /* 0x0B0474 tst.w / 0x0B0476 ble.b */
        goto dispatch;

    r->d[0] = wset(r->d[0], rd16(m, r->a[0] + 0x18u)); /* 0x0B0478 move.w $18(a0),d0 */
    wr16(m, a4 + 0x0046u,
         (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0])); /* 0x0B047C add.w */
    r->d[0] = wset(r->d[0], rd16(m, r->a[0] + 0x1Au)); /* 0x0B0480 move.w $1a(a0),d0 */
    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[0])); /* 0x0B0484 add.w */
    dy = (uint16_t)r->d[0];
    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) | 0x08u)); /* 0x0B0488 bfset {4:1} */
    if (dy == 0u)                                  /* 0x0B048E tst.w / 0x0B0490 beq.b */
        goto dispatch;
    if (rd16(m, a4 + 0x00E4u) != 0u)               /* 0x0B0492 tst.w / beq.b */
        wr16(m, a4 + 0x00E4u,
             (uint16_t)(rd16(m, a4 + 0x00E4u) - 1u)); /* 0x0B0498 subq.w #$1 */
    wr16(m, a4 + 0x0094u,
         (uint16_t)(rd16(m, a4 + 0x0094u) + 1u));  /* 0x0B049C addq.w #$1 */
    if ((int16_t)rd16(m, a4 + 0x0094u) <= 4)       /* 0x0B04A0 cmpi.w #$4 / ble.b */
        goto dispatch;
    wr16(m, a4 + 0x0094u, 0u);                     /* 0x0B04A8 clr.w $94(a4) */
    push_long(m, r, 0x000B04B0u);                  /* 0x0B04AC bsr.w $b025a */
    h_0B025A(m, r);

dispatch:
    return tail_dispatch(m, r, 0x00003FD8u);       /* 0x0B04B0 jmp $3fd8.w */
}

/* 0x0B0470 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0B0470(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0b0470_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
