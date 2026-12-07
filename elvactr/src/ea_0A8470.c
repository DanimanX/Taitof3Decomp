/* ROM 0x0A8470: walk step of a walking actor.  Probe the tile 1 unit ahead
 * (0x0045B2); when the way is clear it moves the actor by the box offsets at
 * A0+0x18/A0+0x1A (A0 = the box record), marks A4+0x5E bit 4 and advances the
 * 4-frame animation counter at A4+0x94, then always finishes through the
 * object's step slot: `jmp ([$10,A4])`.
 *
 *   0A8470  jsr $45B2.w ; tst.w d0 ; ble tail
 *   0A8478  D0.w = (A0+0x18) ; A4+0x46 += D0.w
 *   0A8480  D0.w = (A0+0x1A) ; A4+0x4A += D0.w
 *   0A8488  bfset A4+0x5E{4} ; tst.w d0 ; beq tail
 *   0A8492  if (A4+0xCC) A4+0xCC-- ; A4+0x94++ ; if (A4+0x94 > 4)
 *           { A4+0x94 = 0 ; bsr 0xA827A }
 *   0A84B0  jmp ([$10,A4]) */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* CMP2.w: BCS means "outside" the SIGNED inclusive bounds {lo.w,hi.w}. */
static int cmp2_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return !((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi);
}

/* 0x000BD516: tile probe. Returns 1 when the map bit at the bucket for
 * (D0.w,D1.w) is set (Z clear on return). */
static int h_bd516(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1)
{
    uint16_t t = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));      /* 0x0BD516 */
    uint16_t u;
    uint32_t a0;

    t = (uint16_t)(int16_t)((int16_t)t >> 2);                 /* 0x0BD51A asr.w #2 */
    if ((uint16_t)t >= rd16(m, a5 + 0x099Cu))                 /* 0x0BD51C bcc */
        return 0;
    u = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));                /* 0x0BD522 */
    u = (uint16_t)(int16_t)((int16_t)u >> 1);                  /* 0x0BD526 asr.w #1 */
    if ((uint16_t)u >= rd16(m, a5 + 0x099Eu))                 /* 0x0BD528 bcc */
        return 0;
    a0 = rd32(m, a5 + 0x0994u);                               /* 0x0BD530 */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)                    /* 0x0BD534 adda.w */
         rd16(m, a0 + (uint32_t)((int32_t)(int16_t)u * 2));
    return (EA_MAP_BIT(m, a0, t)) != 0u;                        /* 0x0BD538 bftst {0:1} */
}

/* 0x000BD546: object-list collision probe.  Returns -1 when the tile bit is set
 * (the caller's `blt`: D0 is left at the probed X and N is set), else the
 * 0xBD546 code 0 (free), 1 (first box) or 2 (second box).  A0 ends at the hit
 * record on the list paths. */
static int h_bd546(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint16_t x, uint16_t y)
{
    uint16_t cnt;

    if (h_bd516(m, a5, x, y))                                 /* 0x0BD550 bne */
        return -1;
    if ((int16_t)rd16(m, 0x41B818u) < 0)                      /* 0x0BD552 bmi */
        return 0;

    cnt = rd16(m, 0x41B818u);                                 /* 0x0BD55E */
    uint32_t a1 = 0x41B81Cu;                                  /* 0x0BD564 */
    for (;;) {
        uint32_t a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        if (cmp2_inside(x, rd16(m, a0 + 0x34u), rd16(m, a0 + 0x36u)) &&   /* 0x0BD56C */
            cmp2_inside(y, rd16(m, a0 + 0x3Cu), rd16(m, a0 + 0x3Eu)))     /* 0x0BD574 */
            return 1;                                         /* 0x0BD5A6 moveq #1 */
        if (rd32(m, a0 + 0x24u) != 0u) {                       /* 0x0BD57C tst.l ; beq */
            if (cmp2_inside(x, rd16(m, a0 + 0x24u), rd16(m, a0 + 0x26u)) && /* 0x0BD582 */
                cmp2_inside(y, rd16(m, a0 + 0x2Cu), rd16(m, a0 + 0x2Eu)))   /* 0x0BD58A */
                return 2;                                     /* 0x0BD59E moveq #2 */
        }
        if (cnt == 0u)                                        /* 0x0BD592 dbra d2 */
            return 0;
        cnt--;
    }
}

/* 0x000045B2: probe one unit below the actor; D0.w = 0xFFFF when the tile is
 * solid, else the collision code. D1.w = the probed Y. */
static void h_45b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t x = rd16(m, a4 + 0x46u);                /* 0x0045B2 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) + 1u); /* 0x0045B6/0x0045BA */
    int c = h_bd546(m, r, a5, x, y);                 /* 0x0045BC jsr $bd546 */

    r->d[1] = set_word(r->d[1], y);                  /* restored by the callee's movem.w */
    if (c < 0)                                       /* 0x0045C2 blt */
        r->d[0] = set_word(r->d[0], 0xFFFFu);        /* 0x0045D6 */
    else
        r->d[0] = set_word(r->d[0], (uint16_t)c);    /* 0x0045C6/0x0045CA */
    r->a[7] += 4u;                                   /* 0x0045E0 rts */
}

/* 0x000045E2: same probe, shifted 8 units in the facing direction. */
static void h_45e2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t x = rd16(m, a4 + 0x46u);                /* 0x0045E2 */
    uint16_t y = rd16(m, a4 + 0x4Au);                /* 0x0045E6 */
    int c;

    if (rd16(m, a4 + 0xACu) != 0u)                   /* 0x0045EA tst.w ; beq */
        x = (uint16_t)(x + 8u);                      /* 0x0045F0 */
    else
        x = (uint16_t)(x - 8u);                      /* 0x0045F4 addi.w #$fff8 */
    c = h_bd546(m, r, a5, x, y);                     /* 0x0045F8 */
    r->d[1] = set_word(r->d[1], y);
    if (c < 0)                                       /* 0x0045FE blt */
        r->d[0] = set_word(r->d[0], 0xFFFFu);        /* 0x004612 */
    else
        r->d[0] = set_word(r->d[0], (uint16_t)c);    /* 0x004602/0x004606 */
    r->a[7] += 4u;                                   /* 0x00461A rts */
}

/* 0x0000456E: widen the low edge of A4+0xC0 with the 0x0BDB38 answer. */
static void h_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);
    uint16_t y = rd16(m, a4 + 0x4Au);
    uint16_t lo = (uint16_t)(y - 0x28u);
    uint16_t hi = (uint16_t)(y - 2u);

    push_word(m, r, hi);                             /* 0x00457E */
    push_word(m, r, lo);                             /* 0x004580 */
    push_word(m, r, x);                              /* 0x004582 */
    push_long(m, r, 0x00458Au);                      /* 0x004584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));   /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                      /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 0x00458E rts */
}

/* 0x00004590: widen the high edge of A4+0xC2 with the 0x0BDD0E answer. */
static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);
    uint16_t y = rd16(m, a4 + 0x4Au);
    uint16_t lo = (uint16_t)(y - 0x28u);
    uint16_t hi = (uint16_t)(y - 2u);

    push_word(m, r, hi);                             /* 0x0045A0 */
    push_word(m, r, lo);                             /* 0x0045A2 */
    push_word(m, r, x);                              /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                      /* 0x0045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));   /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                      /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 0x0045B0 rts */
}

/* 0x00004466: refresh the actor's ground box: probe 8 units above, store the
 * surface at A4+0xBE and the record's four words at A4+0xC0..0xC6, walk
 * A4+0x4A towards the surface, then widen the A4+0xC0/0xC2 limits. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));       /* 0x004466 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u)); /* 0x004472 */
    push_long(m, r, 0x00447Cu);                             /* 0x004476 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);                 /* 0x00447C */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));                  /* 0x004480 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));             /* 0x004484 */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));             /* 0x00448A */
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));             /* 0x004490 */
    if ((uint16_t)r->d[0] != rd16(m, a4 + 0x4Au)) {         /* 0x004496 cmp.w ; beq */
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au))
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }
    push_long(m, r, r->d[0]);                               /* 0x0044B0 movem.l d0 */
    push_long(m, r, 0x0044B8u);                             /* 0x0044B4 bsr.w $456e */
    h_456e(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);             /* 0x0044BE */
    push_long(m, r, 0x0044C6u);                             /* 0x0044C2 bsr.w $4590 */
    h_4590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);             /* 0x0044CC */
    r->d[0] = rd32(m, r->a[7]);                             /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 8u;                                          /* 0x0044D4 rts */
}

/* 0x000A832A: refresh the ground box, then tell whether the actor's forward
 * edge has reached the box (D0.w = 0xFFFF) or not (D0.w = 0). */
static void h_a832a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;

    push_long(m, r, 0x0A832Eu);                             /* 0x0A832A jsr $4466.w */
    h_4466(m, r);

    d0 = rd16(m, a4 + 0x46u);                               /* 0x0A832E */
    if (rd16(m, a4 + 0xACu) != 0u) {                        /* 0x0A8332 bne */
        d0 = (uint16_t)(d0 + 6u);                           /* 0x0A8348 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC6u));   /* 0x0A834A */
        d0 = (uint16_t)(d0 - rd16(m, a4 + 0xC2u));          /* 0x0A834E */
        if ((int16_t)d0 >= 0) {                             /* 0x0A8352 blt -> 0 */
            r->d[0] = set_word(r->d[0], 0xFFFFu);           /* 0x0A8354 */
            return;                                         /* 0x0A8358 rts */
        }
    } else {
        d0 = (uint16_t)(d0 - 6u);                           /* 0x0A8338 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC4u));   /* 0x0A833C */
        d0 = (uint16_t)(d0 - rd16(m, a4 + 0xC0u));          /* 0x0A8340 */
        if ((int16_t)d0 <= 0) {                             /* 0x0A8344 bgt -> 0 */
            r->d[0] = set_word(r->d[0], 0xFFFFu);           /* 0x0A8354 */
            return;                                         /* 0x0A8358 rts */
        }
    }
    r->d[0] = set_word(r->d[0], 0u);                        /* 0x0A835A clr.w d0 */
    /* 0x0A835C rts */
}

/* 0x003FDE: dispatch through the object's step slots (0x3FE4 is the two-level
 * form: its body jumps through A4+0x18). */
static int tail_3fde(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t target = rd32(m, a4 + 0x14u);

    if (target == 0x003FE4u)
        target = rd32(m, a4 + 0x18u);
    switch (target) {
    case 0x003FF0u: return Ea_003FF0(m, r);
    case 0x0A8BA4u: return Ea_0A8BA4(m, r);
    default: return -1;
    }
}

/* 0x000A889E: refresh the ground box, test the forward edge and finish through
 * 0x003FDE; when the edge is free it also installs the walk script. */
static int h_a889e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0A88A2u);                             /* 0x0A889E bsr.w $a832a */
    h_a832a(m, r);
    push_long(m, r, 0x0A88A6u);                             /* 0x0A88A2 jsr $45e2.w */
    h_45e2(m, r);
    if ((uint16_t)r->d[0] == 0u) {                          /* 0x0A88A6 tst.w ; bne */
        wr32(m, a4 + 0x1Cu, 0x000A8DC0u);                   /* 0x0A88AA */
        r->a[0] = a4 + 0x34u;                               /* 0x0A88B2 */
        wr32(m, a4 + 0x20u, r->a[0]);                       /* 0x0A88B6 */
        wr16(m, a4 + 0x44u, 0u);                            /* 0x0A88BA */
    }
    return tail_3fde(m, r);                                 /* 0x0A88BE jmp $3fde.w */
}

/* 0x003FD8: `jmp ([$10,A4])`, the object's step slot. */
static int tail_3fd8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x10u);

    switch (target) {
    case 0x0A889Eu: return h_a889e(m, r);
    default: return -1;
    }
}

/* 0x000A827A: drop the two "edge" bits of the ground box flags at A4+0x5E. */
static void h_a827a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x01u)); /* 0x0A827A {7:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x02u)); /* 0x0A8280 {6:1} */
    /* 0x0A8286 rts */
}

static int ea_0a8470_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0A8474u);                     /* 0x0A8470 jsr $45b2.w */
    h_45b2(m, r);
    if ((int16_t)(uint16_t)r->d[0] <= 0)            /* 0x0A8474 tst.w ; ble */
        return tail_3fd8(m, r);                     /* 0x0A84B0 jmp ([$10,a4]) */

    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x18u));  /* 0x0A8478 */
    wr16(m, a4 + 0x46u,
         (uint16_t)(rd16(m, a4 + 0x46u) + (uint16_t)r->d[0])); /* 0x0A847C */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x1Au));   /* 0x0A8480 */
    wr16(m, a4 + 0x4Au,
         (uint16_t)(rd16(m, a4 + 0x4Au) + (uint16_t)r->d[0])); /* 0x0A8484 */

    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x08u)); /* 0x0A8488 bfset {4:1} */
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0A848E tst.w ; beq */
        return tail_3fd8(m, r);

    if (rd16(m, a4 + 0xCCu) != 0u)                  /* 0x0A8492 tst.w ; beq */
        wr16(m, a4 + 0xCCu, (uint16_t)(rd16(m, a4 + 0xCCu) - 1u)); /* 0x0A8498 */
    wr16(m, a4 + 0x94u, (uint16_t)(rd16(m, a4 + 0x94u) + 1u));  /* 0x0A849C */
    if ((int16_t)rd16(m, a4 + 0x94u) <= 4)          /* 0x0A84A0 cmpi.w #4 ; ble */
        return tail_3fd8(m, r);
    wr16(m, a4 + 0x94u, 0u);                        /* 0x0A84A8 clr.w */
    push_long(m, r, 0x0A84B0u);                     /* 0x0A84AC bsr.w $a827a */
    h_a827a(m, r);
    return tail_3fd8(m, r);                         /* 0x0A84B0 jmp ([$10,a4]) */
}

/* 0x0A8470 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0A8470(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0a8470_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
