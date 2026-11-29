/* ROM 0x15A10C: (re)arm 40 fx slots of 0x24 bytes each starting at A2+2.  Each
 * slot gets the -1 sentinel, a random handler from the 0x15A1F4 table (offsets
 * +4..+7 in the first 20 slots, +0..+3 in the last 20), the A4+0x46/0x4A
 * position with its depth biased by -0x40000, a random velocity/drift pair from
 * the 0x1338 generator and the handler's +2 long at +0xE; the counter at
 * A2+0x5AE counts the slots armed. */
#include "ea_auto.h"

/* The 16 handler pointers at 0x15A1F4 (+index*4); the index register is D0.w
 * sign-extended and scaled by 4. */

/* ROM 0x15A260: two 0x1338 draws, the first one's low word in the high half. */
static void sub_15A260(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d1;

    push_long(m, r, r->d[1]);                   /* 0x15A260 movem.l d1,-(a7) */
    push_long(m, r, 0x0015A26Au);               /* 0x15A264 jsr 0x1338 */
    Ea_001338(m, r);
    d1 = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);   /* 0x15A26A move.w d0,d1 */
    d1 = (d1 << 16) | (d1 >> 16);               /* 0x15A26C swap d1 */
    d1 &= 0xFFFF0000u;                          /* 0x15A26E clr.w d1 */
    push_long(m, r, 0x0015A27Cu);               /* 0x15A270 jsr 0x1338 */
    Ea_001338(m, r);
    /* 0x15A276 andi.l #0xFFFF,d0 ; 0x15A27C or.l d1,d0 */
    r->d[0] = (r->d[0] & 0x0000FFFFu) | d1;
    r->d[1] = rd32(m, sp - 4u);                 /* 0x15A27E movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                          /* 0x15A282 rts pops the return address */
}

/* ROM 0x15A214: velocity (+0x18) = ((rng & 0x7F000) | 0x10000), negated when
 * the next draw is non-negative; drift (+0x1C) = rng | 0xFFF80000; the mode
 * word at +0x16 = (rng & 7) | 1. */
static void sub_15A214(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a1 = r->a[1];

    push_long(m, r, 0x0015A218u);               /* 0x15A214 bsr 0x15A260 */
    sub_15A260(m, r);
    /* 0x15A218 andi.l #0x7F000,d0 ; 0x15A21E ori.l #0x10000,d0 */
    r->d[0] = (r->d[0] & 0x0007F000u) | 0x00010000u;
    wr32(m, a1 + 0x18u, r->d[0]);               /* 0x15A224 move.l d0,0x18(a1) */
    push_long(m, r, 0x0015A22Eu);               /* 0x15A228 jsr 0x1338 */
    Ea_001338(m, r);
    if ((int32_t)r->d[0] < 0)                   /* 0x15A22E tst.l d0 ; 0x15A230 bmi */
        goto l15A238;
    /* 0x15A234 neg.l 0x18(a1) */
    wr32(m, a1 + 0x18u, (uint32_t)(0u - rd32(m, a1 + 0x18u)));
l15A238:
    push_long(m, r, 0x0015A23Cu);               /* 0x15A238 bsr 0x15A260 */
    sub_15A260(m, r);
    /* 0x15A23C andi.l #0xFFFFFFFF,d0 ; 0x15A242 ori.l #0xFFF80000,d0 */
    r->d[0] = r->d[0] | 0xFFF80000u;
    wr32(m, a1 + 0x1Cu, r->d[0]);               /* 0x15A248 move.l d0,0x1C(a1) */
    push_long(m, r, 0x0015A252u);               /* 0x15A24C jsr 0x1338 */
    Ea_001338(m, r);
    /* 0x15A252 andi.w #7,d0 ; 0x15A256 ori.w #1,d0 ; 0x15A25A move.w d0,0x16(a1) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 7u) | 1u);
    wr16(m, a1 + 0x16u, (uint16_t)r->d[0]);
    r->a[7] += 4u;                              /* 0x15A25E rts */
}

int Ea_15A10C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a2 = r->a[2];
    uint32_t a3, d0;
    uint16_t d1w;

    wr16(m, a2 + 0x5AEu, 0u);                   /* 0x15A10C move.w #0,0x5AE(a2) */
    d1w = 0x13u;                                /* 0x15A112 move.w #0x13,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x13u;
    r->a[1] = a2 + 2u;                          /* 0x15A116 lea 2(a2),a1 */

    for (;;) {                                  /* 0x15A11A */
        wr16(m, r->a[1], 0xFFFFu);              /* move.w #0xFFFF,(a1) */
        push_long(m, r, 0x0015A124u);           /* 0x15A11E jsr 0x1338 */
        Ea_001338(m, r);
        /* 0x15A124 andi.w #3,d0 ; 0x15A128 addi.w #4,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 3u) + 4u);
        wr16(m, r->a[1] + 0x22u, 0xFFFFu);      /* 0x15A12C move.w #0xFFFF,0x22(a1) */
        /* 0x15A132 movea.l (0x15A1F4,d0.w*4),a3 */
        a3 = rd32(m, 0x0015A1F4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
        r->a[3] = a3;
        wr32(m, r->a[1] + 0x12u, a3);           /* 0x15A13A move.l a3,0x12(a1) */
        /* 0x15A13E move.l 0x46(a4),0x2(a1) */
        wr32(m, r->a[1] + 0x02u, rd32(m, a4 + 0x46u));
        /* 0x15A144 move.l 0x4A(a4),d0 ; 0x15A148 subi.l #0x40000,d0 */
        d0 = rd32(m, a4 + 0x4Au) - 0x00040000u;
        wr32(m, r->a[1] + 0x06u, d0);           /* 0x15A14E move.l d0,0x6(a1) */
        r->d[0] = d0;
        push_long(m, r, 0x0015A156u);           /* 0x15A152 bsr 0x15A214 */
        sub_15A214(m, r);
        /* 0x15A156 move.l 0x2(a3),0xE(a1) */
        wr32(m, r->a[1] + 0x0Eu, rd32(m, a3 + 2u));
        wr16(m, r->a[1] + 0x20u, 0x0050u);      /* 0x15A15C move.w #0x50,0x20(a1) */
        /* 0x15A162 addq.w #1,0x5AE(a2) */
        wr16(m, a2 + 0x5AEu, (uint16_t)(rd16(m, a2 + 0x5AEu) + 1u));
        r->a[1] += 0x24u;                       /* 0x15A166 adda.l #0x24,a1 */
        d1w = (uint16_t)(d1w - 1u);             /* 0x15A16C dbra d1 */
        if (d1w == 0xFFFFu)
            break;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x13u;  /* 0x15A170 move.w #0x13,d1 */
    d1w = 0x13u;
    for (;;) {                                  /* 0x15A174 */
        wr16(m, r->a[1], 0xFFFFu);              /* move.w #0xFFFF,(a1) */
        push_long(m, r, 0x0015A17Eu);           /* 0x15A178 jsr 0x1338 */
        Ea_001338(m, r);
        /* 0x15A17E andi.w #3,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 3u);
        wr16(m, r->a[1] + 0x22u, 0u);           /* 0x15A182 move.w #0,0x22(a1) */
        /* 0x15A188 movea.l (0x15A1F4,d0.w*4),a3 */
        a3 = rd32(m, 0x0015A1F4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
        r->a[3] = a3;
        wr32(m, r->a[1] + 0x12u, a3);           /* 0x15A190 move.l a3,0x12(a1) */
        /* 0x15A194 move.l 0x46(a4),0x2(a1) */
        wr32(m, r->a[1] + 0x02u, rd32(m, a4 + 0x46u));
        /* 0x15A19A move.l 0x4A(a4),d0 ; 0x15A19E subi.l #0x40000,d0 */
        d0 = rd32(m, a4 + 0x4Au) - 0x00040000u;
        wr32(m, r->a[1] + 0x06u, d0);           /* 0x15A1A4 move.l d0,0x6(a1) */
        r->d[0] = d0;
        push_long(m, r, 0x0015A1ACu);           /* 0x15A1A8 bsr 0x15A214 */
        sub_15A214(m, r);
        /* 0x15A1AC move.l 0x2(a3),0xE(a1) */
        wr32(m, r->a[1] + 0x0Eu, rd32(m, a3 + 2u));
        wr16(m, r->a[1] + 0x20u, 0x0050u);      /* 0x15A1B2 move.w #0x50,0x20(a1) */
        /* 0x15A1B8 addq.w #1,0x5AE(a2) */
        wr16(m, a2 + 0x5AEu, (uint16_t)(rd16(m, a2 + 0x5AEu) + 1u));
        r->a[1] += 0x24u;                       /* 0x15A1BC adda.l #0x24,a1 */
        d1w = (uint16_t)(d1w - 1u);             /* 0x15A1C2 dbra d1 */
        if (d1w == 0xFFFFu)
            break;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                              /* 0x15A1C6 rts */
    return 0;
}
