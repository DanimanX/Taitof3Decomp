/* ROM 0x0A8688: per-frame step of the elevator-panel actor. It runs the
 * ground/wall test 0x00468A; when that reports a contact it re-arms the script
 * pointer A4+0x1C with 0x0A9486, resets the A4+0x34 work block in A4+0x20 and
 * clears A4+0x44. It then tail-jumps through the object's step slot
 * 0x003FD8 = jmp ([$10,A4]), whose decoded bodies are the horizontal-step
 * variants 0x0A8900 / 0x0A8906 / 0x0A890C / 0x0A8912 and the fall/land variant
 * 0x0A89B8; every one of them ends in the shared 0x003FDE -> 0x003FE4 ->
 * (A4+0x18) chain, i.e. the verified 0x0A8BA4 body.
 *
 *   0A8688  jsr $468a.w ; tst.w d0 ; beq.b 0A86A4
 *   0A8690  move.l #$a9486,$1c(a4) ; lea $34(a4),a0 ; move.l a0,$20(a4)
 *   0A86A0  clr.w $44(a4)
 *   0A86A4  jmp $3fd8.w
 *
 * Tail jumps push no return address: the final rts pops our caller's PC. */
#include "ea_auto.h"

/* cmp2.w bounds pair {lo, hi} at addr: 1 when v is outside the signed range. */
static int cmp2_out_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x0BD516: solid-tile bit of the map grid at (D0.w,D1.w). The grid origin is
 * A5+0x998/0x99A (one step = 4 columns / 2 rows), the row list base is the
 * long at A5+0x994 and each row's bitmap hangs off its leading word. Returns
 * 1 when the bit under D0.w is set, 0 when clear or out of range. */
static int solid_tile(const f3mem_t *m, uint32_t a5, uint16_t x, uint16_t y,
                      uint32_t *a0p)
{
    uint16_t col = (uint16_t)((int16_t)(uint16_t)(x - rd16(m, a5 + 0x998u)) >> 2);
    uint16_t row;
    uint32_t table, a0;
    uint16_t bit;

    if (col >= rd16(m, a5 + 0x99Cu))               /* 0x0BD51C cmp.w / bcc */
        return 0;                                  /* 0x0BD542 moveq #$0,d0 */
    row = (uint16_t)((int16_t)(uint16_t)(y - rd16(m, a5 + 0x99Au)) >> 1);
    if (row >= rd16(m, a5 + 0x99Eu))               /* 0x0BD528 cmp.w / bcc */
        return 0;
    table = rd32(m, a5 + 0x994u);                  /* 0x0BD530 movea.l $994(a5),a0 */
    a0 = table + (uint32_t)(int32_t)(int16_t)rd16(m, table + 2u * (uint32_t)row);
    *a0p = a0;
    bit = (uint16_t)(col & 0x1Fu);                 /* 0x0BD538 bftst (a0){d0:1} */
    return (rd8(m, a0 + (uint32_t)(bit >> 3)) & (uint8_t)(0x80u >> (bit & 7u))) != 0;
}

/* 0x0BD546: solid bitmap first, then the live object boxes at 0x41B81C (count
 * 0x41B818, bit 15 = no list). Returns 1 = map tile solid, 2 = inside the
 * +0x34/+0x3C box, 3 = inside the +0x24/+0x2C box, 0 = no hit. A0 leaks out
 * as the tile bitmap / the last record examined. */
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
        if (rd32(m, a0 + 0x24u) != 0u             /* 0x0BD57C tst.l / beq */
            && !cmp2_out_w(m, a0 + 0x24u, x)       /* 0x0BD582 / bcs */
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

/* 0x0BD546 as the callers see it: a solid tile hands back the caller's own D0
 * (0x0BD54C bne $bd59c), everything else is 0 / 1 / 2. */
static uint32_t call_BD546(const f3mem_t *m, uint32_t d0v, uint16_t d1w, uint32_t *a0io)
{
    uint16_t hit = box_probe(m, F3_A5, (uint16_t)d0v, d1w, a0io);

    switch (hit) {
    case 1u: return d0v;                           /* tile solid: D0 unchanged */
    case 2u: return 1u;                            /* 0x0BD5AA moveq #$1,d0 */
    case 3u: return 2u;                            /* 0x0BD5A2 moveq #$2,d0 */
    default: return 0u;                            /* 0x0BD59A moveq #$0,d0 */
    }
}

/* 0x00468A: ground / wall hit test; stores -1, 0 or 1 in A4+0x62 and returns
 * it in D0. D2 is saved and restored; D1 and A0/A1 are left as the ROM leaves
 * them. */
static void S_468A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2_saved = r->d[2];
    uint16_t d0w, d1w, d2w;
    uint32_t a0 = r->a[0], a1 = r->a[1];

    d0w = rd16(m, a4 + 0x46u);                                   /* 0x00468E */
    d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + 1u);                  /* 0x004692..0x004696 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    r->d[0] = call_BD546(m, r->d[0], d1w, &a0);                  /* 0x004698 */
    r->a[0] = a0;
    d0w = (uint16_t)r->d[0];
    if (d0w == 0u)
        goto ret0;                                               /* 0x00469E beq */
    if ((int16_t)d0w > 0) {
        a1 = a0;                                                 /* 0x0046AE movea.l a0,a1 */
    } else {
        d0w = 0xFFFFu;                                           /* 0x0046A6 */
        r->d[0] = set_word(r->d[0], d0w);
    }
    r->a[1] = a1;
    d2w = d0w;                                                   /* 0x0046B0 move.w d0,d2 */

    a0 = rd32(m, a4 + 4u);                                       /* 0x0046B2 */
    d0w = (uint16_t)(rd16(m, a0 + 2u) - rd16(m, a0));            /* 0x0046B6..0x0046BA */
    if (d0w == 0u)
        goto ret0;                                               /* 0x0046BC beq */
    d0w = (uint16_t)((int16_t)d0w >> 1);                         /* 0x0046BE asr.w #1 */
    d0w = (uint16_t)(d0w + rd16(m, a0));                         /* 0x0046C0 */
    d1w = rd16(m, a0 + 4u);                                      /* 0x0046C2 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    r->d[0] = call_BD546(m, r->d[0], d1w, &a0);                  /* 0x0046C6 */
    r->a[0] = a0;
    d0w = (uint16_t)r->d[0];
    if (d0w == 0u)
        goto ret0;                                               /* 0x0046CC beq */
    if ((int16_t)d0w > 0) {
        if (d0w == 2u || (int16_t)d2w >= 0)                      /* 0x0046E0..0x0046E8 */
            goto ret0;
        a1 = a0;                                                 /* 0x0046EA movea.l a0,a1 */
        r->a[1] = a1;
        if ((int16_t)rd16(m, a1 + 0x1Au) <= 0)                   /* 0x0046EC ble */
            goto ret0;
        d0w = 1u;                                                /* 0x0046F2 */
    } else {
        if (d2w == 1u || (int16_t)d2w <= 0)                      /* 0x0046D4..0x0046DC */
            goto ret0;
        r->a[1] = a1;                                            /* 0x0046FE uses a1 from 0x0046AE */
        if ((int16_t)rd16(m, a1 + 0x1Au) >= 0)                   /* 0x0046FE bge */
            goto ret0;
        d0w = 0xFFFFu;                                           /* 0x004704 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x62u, d0w);                                    /* 0x0046F6 / 0x004708 */
    r->d[2] = d2_saved;                                          /* 0x004714 movem.l (a7)+,d2 */
    r->a[7] += 4u;
    return;

ret0:
    r->d[0] = set_word(r->d[0], 0u);                             /* 0x004710 move.w #0,d0 */
    r->d[2] = d2_saved;
    r->a[7] += 4u;                                               /* 0x004718 rts */
}

/* 0x0045B2: is the actor's footing blocked? Probe (x, y+1); the answer lands
 * in D0.w as -1 (negative x answered by the terrain), 0, 1 or 2. */
static void S_45B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x0045B2 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) + 1u);          /* 0x0045B6..0x0045BA */

    r->d[0] = set_word(r->d[0], x);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = call_BD546(m, r->d[0], y, &a0);      /* 0x0045BC jsr $bd546.l */
    r->a[0] = a0;
    if ((int16_t)(uint16_t)r->d[0] < 0)            /* 0x0045C2 blt */
        r->d[0] = set_word(r->d[0], 0xFFFFu);      /* 0x0045D6 */
    else if ((uint16_t)r->d[0] == 0u)              /* 0x0045C6 beq */
        r->d[0] = 0u;                              /* 0x0045DC moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0x0045E0 rts */
}

/* ---- 0x00456E / 0x004590: (x, y-0x28..y-2) range lookups, answer key into
 * D0.w and the answer record pointer into A0. */
static void S_456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);
    uint16_t y = rd16(m, a4 + 0x4Au);
    uint16_t lo = (uint16_t)(y - 0x28u);
    uint16_t hi = (uint16_t)(y - 2u);

    push_word(m, r, hi);
    push_word(m, r, lo);
    push_word(m, r, x);
    push_long(m, r, 0x00458Au);
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

static void S_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);
    uint16_t y = rd16(m, a4 + 0x4Au);
    uint16_t lo = (uint16_t)(y - 0x28u);
    uint16_t hi = (uint16_t)(y - 2u);

    push_word(m, r, hi);
    push_word(m, r, lo);
    push_word(m, r, x);
    push_long(m, r, 0x0045ACu);
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* 0x004466: refresh the actor's ground box: probe 8 units above, store the
 * surface in A4+0xBE and the record's four words in A4+0xC0..0xC6, walk
 * A4+0x4A onto the surface, then widen the A4+0xC0/0xC2 limits. */
static void S_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));            /* 0x004466 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u)); /* 0x00446A..0x004472 */
    push_long(m, r, 0x00447Cu);                                  /* 0x004476 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);                      /* 0x00447C */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));                       /* 0x004480..0x004490 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));
    if ((int16_t)(uint16_t)r->d[0] != (int16_t)rd16(m, a4 + 0x4Au)) { /* 0x004496 */
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au))
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }
    push_long(m, r, r->d[0]);                                     /* 0x0044B0 movem.l d0,-(a7) */
    S_456E(m, r);                                                 /* 0x0044B4 bsr $456e */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);                  /* 0x0044BE */
    S_4590(m, r);                                                 /* 0x0044C2 bsr $4590 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);                  /* 0x0044CC */
    r->d[0] = rd32(m, r->a[7]);                                   /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;                                                /* 0x0044D4 rts */
}

/* The four step bodies the 0x003FD8 slot can hold; all of them end in the
 * 0x003FDE -> 0x003FE4 -> (A4+0x18) tail chain. */
static int s_step_body(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    uint32_t a4 = r->a[4];

    if (entry == 0x000A8900u) {                                  /* 0x0A8900 */
        r->d[7] = set_word(r->d[7], 0x0010u);
        goto L8918;
    }
    if (entry == 0x000A8906u) {                                  /* 0x0A8906 */
        r->d[7] = set_word(r->d[7], 0x0018u);
        goto L897E;
    }
    if (entry == 0x000A890Cu) {                                  /* 0x0A890C */
        r->d[7] = set_word(r->d[7], 0x0018u);
        goto L8918;
    }
    if (entry == 0x000A8912u) {                                  /* 0x0A8912 */
        r->d[7] = set_word(r->d[7], 0x0018u);
        goto L897E;
    }
    if (entry != 0x000A89B8u)                                    /* 0x0A89B8 */
        goto unknown;

    push_long(m, r, 0x0A89BCu);                                  /* 0x0A89B8 jsr $4466 */
    S_4466(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x4Au)));
    if ((int16_t)(uint16_t)r->d[0] < 0)                          /* 0x0A89C0 blt */
        goto L89C8;
    if ((int16_t)(uint16_t)r->d[0] < 0x0020)                     /* 0x0A89C2 blt */
        goto L8A04;

L89C8:
    push_long(m, r, 0x0A89CCu);                                  /* 0x0A89C8 jsr $45b2 */
    S_45B2(m, r);
    if ((uint16_t)r->d[0] != 0u)                                 /* 0x0A89CC tst.w/bne */
        goto L8A04;
    wr32(m, a4 + 0x68u, 0x00010000u);                            /* 0x0A89D0 */
    r->d[0] = 0x000A92CAu;                                       /* 0x0A89D8 */
    if (rd16(m, a4 + 0x62u) == 2u)                               /* 0x0A89DE beq */
        r->d[0] = 0x000A9302u;                                   /* 0x0A89EE */
    else if (rd16(m, a4 + 0x62u) == 4u)                          /* 0x0A89E6 bne */
        r->d[0] = 0x000A9302u;
    wr32(m, a4 + 0x1Cu, r->d[0]);                                /* 0x0A89F4 */
    r->a[0] = a4 + 0x34u;                                        /* 0x0A89F8 lea */
    wr32(m, a4 + 0x20u, r->a[0]);                                /* 0x0A89FC */
    wr16(m, a4 + 0x44u, 0u);                                     /* 0x0A8A00 */
    goto L8A04;

L8918:
    r->d[0] = 0u;                                                /* 0x0A8918 moveq */
    r->d[1] = 0u;                                                /* 0x0A891A moveq */
    if (rd16(m, a4 + 0xACu) != 0u) {                             /* 0x0A891C beq */
        push_long(m, r, 0x0A8926u);                              /* 0x0A8922 jsr $4512 */
        (void)Ea_004512(m, r);
    } else {
        push_long(m, r, 0x0A892Cu);                              /* 0x0A8928 jsr $4540 */
        (void)Ea_004540(m, r);
    }
    if ((int16_t)(uint16_t)r->d[0] < 0x0008)                     /* 0x0A892C blt */
        goto tail;
    push_long(m, r, 0x0A8936u);                                  /* 0x0A8932 jsr $4466 */
    S_4466(m, r);
    r->d[0] = rd32(m, a4 + 0x64u);                               /* 0x0A8936 */
    if (rd16(m, a4 + 0xACu) != 0u)                               /* 0x0A893A beq */
        r->d[0] = 0u - r->d[0];                                  /* 0x0A8940 neg.l */
    wr32(m, a4 + 0x46u, rd32(m, a4 + 0x46u) + r->d[0]);          /* 0x0A8942 add.l */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));            /* 0x0A8946 */
    if (rd16(m, a4 + 0xACu) == 0u)                               /* 0x0A894A beq */
        goto L8968;
    goto L8950;

L897E:
    r->d[0] = 0u;                                                /* 0x0A897E moveq */
    r->d[1] = 0u;                                                /* 0x0A8980 moveq */
    if (rd16(m, a4 + 0xACu) == 0u) {                             /* 0x0A8982 bne */
        push_long(m, r, 0x0A898Cu);                              /* 0x0A8988 jsr $4512 */
        (void)Ea_004512(m, r);
    } else {
        push_long(m, r, 0x0A8992u);                              /* 0x0A898E jsr $4540 */
        (void)Ea_004540(m, r);
    }
    if ((int16_t)(uint16_t)r->d[0] < 0x0008)                     /* 0x0A8992 blt */
        goto tail;
    push_long(m, r, 0x0A899Cu);                                  /* 0x0A8998 jsr $4466 */
    S_4466(m, r);
    r->d[0] = rd32(m, a4 + 0x64u);                               /* 0x0A899C */
    if (rd16(m, a4 + 0xACu) != 0u)                               /* 0x0A89A0 beq */
        r->d[0] = 0u - r->d[0];                                  /* 0x0A89A6 neg.l */
    wr32(m, a4 + 0x46u, rd32(m, a4 + 0x46u) + r->d[0]);          /* 0x0A89A8 add.l */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));            /* 0x0A89AC */
    if (rd16(m, a4 + 0xACu) != 0u)                               /* 0x0A89B0 bne */
        goto L8968;
    goto L8950;

L8950:
    if ((int16_t)rd16(m, a4 + 0xC4u) >= 0)                       /* 0x0A8950 bge */
        goto tail;
    r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7])); /* 0x0A8956 neg.w d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xC0u)));
    if ((int16_t)(uint16_t)r->d[0] >= 0)                         /* 0x0A895E bge */
        goto tail;
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x0A8960 neg.w */
    wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + (uint16_t)r->d[0]));
    goto tail;

L8968:
    if ((int16_t)rd16(m, a4 + 0xC6u) >= 0)                       /* 0x0A8968 bge */
        goto tail;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xC2u)));
    if ((int16_t)(uint16_t)r->d[0] <= 0)                         /* 0x0A8974 ble */
        goto tail;
    wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) - (uint16_t)r->d[0]));

tail:
    /* 0x0A897A / 0x0A8A04: jmp $3fde.w -> 0x3FDE jmp ([$14,a4]) ->
     * 0x3FE4 jmp ([$18,a4]) -> the object's current step body. */
    {
        uint32_t fn = rd32(m, a4 + 0x14u);

        if (fn == 0x00003FE4u) {
            fn = rd32(m, a4 + 0x18u);
            if (fn == 0x000A8BA4u)
                return Ea_0A8BA4(m, r);
        }
    }
    goto unknown;

L8A04:
    goto tail;

unknown:
    r->a[7] += 4u;
    return -1;
}

static int ea_0a8688_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x000A868Cu);                                /* 0x0A8688 jsr $468a.w */
    S_468A(m, r);

    if ((uint16_t)r->d[0] != 0u) {                               /* 0x0A868C tst.w/beq */
        wr32(m, a4 + 0x001Cu, 0x000A9486u);                      /* 0x0A8690 */
        r->a[0] = a4 + 0x0034u;                                  /* 0x0A8698 lea */
        wr32(m, a4 + 0x0020u, r->a[0]);                          /* 0x0A869C */
        wr16(m, a4 + 0x0044u, 0u);                               /* 0x0A86A0 */
    }

    /* 0x0A86A4 jmp $3fd8.w = jmp ([0x10,A4]) with the thunk slots skipped */
    {
        uint32_t t = rd32(m, a4 + 0x10u);

        for (int hop = 0; hop < 4; ++hop) {
            if (t == 0x00003FDEu) {                              /* jmp ([$14,a4]) */
                t = rd32(m, a4 + 0x14u);
            } else if (t == 0x00003FE4u) {                       /* jmp ([$18,a4]) */
                t = rd32(m, a4 + 0x18u);
            } else {
                break;
            }
        }
        if (t == 0x000A8BA4u)
            return Ea_0A8BA4(m, r);
        return s_step_body(m, r, t);
    }
}

/* 0x0A8688 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0A8688(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0a8688_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
