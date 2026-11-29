/* ROM 0x16425C: enter the "hooked/grabbed" state when the object at A4 is
 * standing inside one of the interaction rectangles registered at 0x41B81C,
 * then rebuild its collision box (A5-0xAE4..-0xADC) from its own geometry,
 * mark the box active (bits 0/1 at A5-0xAD8), run the box overlap pass and
 * finally the A4+0x46/+0x4A cull test.
 *
 *   16425C  D0.W = w[A4+0x46] ; 164260 D1.W = w[A4+0x4A] ; 164264 D1.W -= 8
 *   164268  jsr 0x0BD546              ; rectangle probe (D0/D1 restored)
 *   16426E  beq.w 0x164286            ; nothing hit -> skip the state change
 *   164272  l[A4+0x1C] = 0x1643C4     ; next script
 *   16427A  A0 = A4+0x34 ; l[A4+0x20] = A0 ; w[A4+0x44] = 0
 *   164286  A2 = A5+0x3794 ; jsr 0x1503F8       ; collision box from geometry
 *   164290  bset.b #0,A5-0xAD8 ; 164296 bset.b #1,A5-0xAD8
 *   16429C  jsr 0x0A66FE              ; mark overlapping cells
 *   1642A2  jsr 0x14F348              ; off-screen despawn test
 *   1642A8  jmp 0x3AAC                ; shared object tail (already verified)
 *
 * 0x0BD546 reports its result in the flags (Z set = "nothing"), so the class
 * it returns here is 1 when the caller's `beq.w` must be taken. */
#include "ea_auto.h"

/* ---- 0x0A6954: hand the block at A4+4 back to the A5-0xAE8 free list ---- */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, a0, a1;

    d0 = rd32(m, a4 + 0x04u);                       /* 0x0A6954 move.l $4(a4),d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x0A6958 beq.b 0x0A6974 */
        r->a[7] += 4u;
        return;
    }
    a1 = d0;                                        /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, a5 - 0x0AE8u);                     /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;
    wr32(m, a0, a1);                                /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a5 - 0x0AE8u, a0);                      /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                         /* 0x0A6966 move.b #0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                        /* 0x0A696C move.l #0,$4(a4) */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0A6974 rts */
}

/* ---- 0x0039F0: unlink the object from the A5-0x60E6 list and park it on
 * the spare chain at A5-0x60EE ---- */
static void s_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d0;

    push_long(m, r, r->d[1]);                       /* 0x0039F0 movem.l d1,-(a7) */
    d0 = rd32(m, a4 + 0x34u);                       /* 0x0039F4 move.l $34(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x0039F8 bne.b 0x003A0A */
        a0 = d0;                                    /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));   /* 0x003A0C */
        goto l3a12;
    }
    d0 = rd32(m, a4 + 0x38u);                       /* 0x0039FA move.l $38(a4),d0 */
    r->d[0] = d0;
    wr32(m, a5 - 0x60E6u, d0);                      /* 0x0039FE */
    if (d0 == 0u)                                   /* 0x003A02 bne.b 0x003A12 */
        wr32(m, a5 - 0x60E2u, 0u);                  /* 0x003A04 clr.l -$60e2(a5) */

l3a12:
    d0 = rd32(m, a4 + 0x38u);                       /* 0x003A12 move.l $38(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x003A16 beq.b 0x003A22 */
        a0 = d0;                                    /* 0x003A18 movea.l d0,a0 */
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));   /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu) - 4u;                /* 0x003A28 movea.l -$60ee(a5),a0 */
    wr32(m, a0, a4);                                /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a5 - 0x60EEu, a0);                      /* 0x003A2E */
    r->a[0] = a0;
    if (rd32(m, a4 + 0x04u) != 0u) {                /* 0x003A32 tst.l $4(a4) ; beq */
        push_long(m, r, 0x00003A40u);               /* 0x003A3A jsr 0x0A6954 */
        s_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u,                          /* 0x003A40 subq.w #1,-$60f0(a5) */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
    r->d[1] = rd32(m, r->a[7]);                     /* 0x003A44 movem.l (a7)+,d1 */
    r->a[7] += 8u;                                  /* + rts */
}

/* ---- 0x15073C: clear the long the object points at through +0xD6 ---- */
static void s_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;

    push_long(m, r, r->a[1]);                       /* 0x15073C movem.l d0-d2/a0-a1 */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd32(m, a4 + 0x00D6u) != 0u) {              /* 0x150740 tst.l $d6(a4) ; beq */
        a0 = rd32(m, a4 + 0x00D6u);                 /* 0x150748 */
        wr32(m, a0, 0u);                            /* 0x15074C clr.l (a0) */
        r->a[0] = a0;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x15074E movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 24u;                                 /* + rts (0x150752) */
}

static void s_14FA3C(const f3mem_t *m, f3regs_t *r);

/* ---- 0x14F41E: run the 0x14FA3C chain walk for the object passed as the
 * stack argument, then release and unlink it ---- */
static void s_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t arg = rd32(m, sp + 4u);                /* 0x14F424 movea.l $8(a6),a4 */

    push_long(m, r, r->a[6]);                       /* 0x14F41E link a6,#0 */
    r->a[6] = r->a[7];
    push_long(m, r, r->a[4]);                       /* 0x14F422 move.l a4,-(a7) */
    r->a[4] = arg;
    push_long(m, r, 0x0014F42Cu);                   /* 0x14F428 jsr 0x14FA3C(pc) */
    s_14FA3C(m, r);
    push_long(m, r, 0x0014F434u);                   /* 0x14F42E jsr 0x3B96 */
    Ea_003B96(m, r);
    push_long(m, r, 0x0014F43Au);                   /* 0x14F434 jsr 0x39F0 */
    s_0039F0(m, r);
    r->a[4] = rd32(m, r->a[7]);                     /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]);                     /* 0x14F43C unlk a6 */
    r->a[7] += 8u;                                  /* + 0x14F43E rts */
}

/* ---- 0x14FA3C: walk the A4+0x38 chain and dispose of every node that
 * belongs back to A4 and still has bit 14 of its +0x5E flags set ---- */
static void s_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;

    if (rd32(m, a4 + 0x0040u) != 0u) {              /* 0x14FA3C tst.l $40(a4) ; beq */
        push_long(m, r, 0x0014FA48u);               /* 0x14FA44 jsr 0x15073C(pc) */
        s_15073C(m, r);
    }
    a0 = rd32(m, a4 + 0x0038u);                     /* 0x14FA4A movea.l $38(a4),a0 */
    r->a[0] = a0;
    for (;;) {
        if (a0 == 0u)                               /* 0x14FA4E tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x003Cu) != a4)            /* 0x14FA54 cmpa.l $3c(a0),a4 ; bne */
            break;
        if (rd32(m, a0) == 0u)                      /* 0x14FA5C tst.l (a0) ; beq */
            break;
        if ((rd16(m, a0 + 0x005Eu) & 0x0002u) == 0u) /* 0x14FA62 bftst $5e(a0){14:1} */
            break;
        push_long(m, r, r->a[1]);                   /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        push_long(m, r, a0);
        push_long(m, r, r->d[0]);
        push_long(m, r, a0);                        /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x0014FA76u);               /* 0x14FA72 jsr 0x14F41E(pc) */
        s_14F41E(m, r);
        r->a[7] += 4u;                              /* 0x14FA76 lea $4(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        a0 = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        a0 = rd32(m, a0 + 0x0038u);                 /* 0x14FA7E movea.l $38(a0),a0 */
        r->a[0] = a0;
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x14FA84 rts */
}

/* ---- 0x14F348: despawn the object once it leaves the X/Y view window
 * (-16..336 / -16..239, cmp2 bounds at 0x14F38A / 0x14F38E) ---- */
static void s_14F348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;
    int16_t lo, hi;

    d0 = rd16(m, a4 + 0x0046u);                     /* 0x14F348 move.w $46(a4),d0 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));    /* 0x14F34C sub.w $1bc4(a5) */
    r->d[0] = set_word(r->d[0], d0);
    lo = (int16_t)rd16(m, 0x0014F38Au);             /* 0x14F350 cmp2.w 0x14F38A */
    hi = (int16_t)rd16(m, 0x0014F38Cu);
    if ((int16_t)d0 < lo || (int16_t)d0 > hi)       /* 0x14F356 bcs.b 0x14F36C */
        goto l_despawn;
    d0 = rd16(m, a4 + 0x004Au);                     /* 0x14F358 move.w $4a(a4),d0 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC6u));    /* 0x14F35C */
    r->d[0] = set_word(r->d[0], d0);
    lo = (int16_t)rd16(m, 0x0014F38Eu);             /* 0x14F360 cmp2.w 0x14F38E */
    hi = (int16_t)rd16(m, 0x0014F390u);
    if ((int16_t)d0 < lo || (int16_t)d0 > hi)       /* 0x14F366 bcs.b 0x14F36C */
        goto l_despawn;
    r->d[0] = 0u;                                   /* 0x14F368 moveq #0,d0 */
    r->a[7] += 4u;                                  /* 0x14F36A rts */
    return;

l_despawn:
    push_long(m, r, 0x0014F370u);                   /* 0x14F36C bsr.w 0x14FA3C */
    s_14FA3C(m, r);
    wr32(m, a4 + 0x000Cu, 0x00003B96u);             /* 0x14F370 move.l #$3b96,$c(a4) */
    r->a[0] = a4 + 0x0034u;                         /* 0x14F378 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x14F37C */
    wr16(m, a4 + 0x0044u, 1u);                      /* 0x14F380 move.w #1,$44(a4) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x14F386 moveq #$ff,d0 */
    r->a[7] += 4u;                                  /* 0x14F388 rts */
}

/* ---- 0x1503F8: rebuild the A5-0xAE4..-0xADC box from the A4 geometry ---- */
static void s_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1;

    if (rd16(m, a4 + 0x00ACu) != 0u)                 /* 0x1503F8 tst.w $ac(a4) ; bne */
        d0 = rd16(m, a4 + 0x0072u);                  /* 0x150404 move.w $72(a4),d0 */
    else
        d0 = rd16(m, a4 + 0x0070u);                  /* 0x1503FE move.w $70(a4),d0 */
    d0 = set_word(d0, d0);                           /* (word value in d0) */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x0AE4u, d0);                       /* 0x150408 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0076u));     /* 0x15040C add.w $76(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x0AE2u, d0);                       /* 0x150410 */
    d0 = rd16(m, a4 + 0x0074u);                      /* 0x150414 move.w $74(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x0AE0u, d0);                       /* 0x150418 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0078u));     /* 0x15041C add.w $78(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x0ADEu, d0);                       /* 0x150420 */

    d0 = rd16(m, a4 + 0x0046u);                      /* 0x150424 move.w $46(a4),d0 */
    d1 = rd16(m, a4 + 0x004Au);                      /* 0x150428 move.w $4a(a4),d1 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0052u));     /* 0x15042C add.w $52(a4),d0 */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x0054u));     /* 0x150430 add.w $54(a4),d1 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    wr16(m, a5 - 0x0ADCu, d0);                       /* 0x150434 */
    wr16(m, a5 - 0x0AE4u,                            /* 0x150438 add.w d0,-$ae4(a5) */
         (uint16_t)(rd16(m, a5 - 0x0AE4u) + d0));
    wr16(m, a5 - 0x0AE2u,                            /* 0x15043C */
         (uint16_t)(rd16(m, a5 - 0x0AE2u) + d0));
    wr16(m, a5 - 0x0AE0u,                            /* 0x150440 add.w d1,-$ae0(a5) */
         (uint16_t)(rd16(m, a5 - 0x0AE0u) + d1));
    wr16(m, a5 - 0x0ADEu,                            /* 0x150444 */
         (uint16_t)(rd16(m, a5 - 0x0ADEu) + d1));
    wr16(m, a5 - 0x0AD8u, 0u);                       /* 0x150448 move.w #0,-$ad8(a5) */
    if (rd16(m, a4 + 0x00CCu) != 0u)                 /* 0x15044E tst.w $cc(a4) ; beq */
        wr8(m, a5 - 0x0AD8u,                         /* 0x150456 bset.b #2 */
            (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u));
    r->a[7] += 4u;                                   /* 0x15045C rts */
}

/* ---- 0x0A6870: flag record A0 when the (D0,D1) point falls inside one of
 * its two rectangles, writing the D5 attribute bits to A0+0x10 ---- */
static void s_0A6870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2], d3 = (uint16_t)r->d[3];
    uint8_t d5 = (uint8_t)r->d[5];
    uint32_t p;

    /* rectangle 1: x in [w+0, w+2], y in [w+4, w+6] */
    if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x02u) ||
        (int16_t)d1 > (int16_t)rd16(m, a0 + 0x06u) ||
        (int16_t)d2 < (int16_t)rd16(m, a0 + 0x00u) ||
        (int16_t)d3 < (int16_t)rd16(m, a0 + 0x04u)) {
        /* 0x0A68AC rectangle 2: x in [w+8, w+A], y in [w+C, w+E] */
        if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x0Au) &&
            (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x0Eu) &&
            (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x08u) &&
            (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x0Cu)) {
            p = a0 + 0x10u;
            wr8(m, p, (uint8_t)((rd8(m, p) | 0x04u) & 0xFEu & 0xFDu)); /* bset #2,bclr #0,bclr #1 */
            wr8(m, p, d5);                          /* 0x0A68D6 move.b d5,$10(a0) */
            if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u) /* 0x0A68DA btst.b #2 */
                wr8(m, p, (uint8_t)(rd8(m, p) | 0x08u)); /* 0x0A68E2 bset.b #3 */
        }
        r->a[7] += 4u;                              /* 0x0A68E8 rts */
        return;
    }
    p = a0 + 0x10u;
    wr8(m, p, (uint8_t)((rd8(m, p) | 0x04u) & 0xFEu & 0xFDu)); /* 0x0A6886..0x0A6892 */
    wr8(m, p, d5);                                  /* 0x0A6898 move.b d5,$10(a0) */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)       /* 0x0A689C btst.b #2 */
        wr8(m, p, (uint8_t)(rd8(m, p) | 0x08u));     /* 0x0A68A4 bset.b #3 */
    r->a[7] += 4u;                                  /* 0x0A68AA rts */
}

/* ---- 0x0A6854: run the 0x0A6870 rectangle pass over the 96 records of the
 * table at A5-0x1568 (0x18 bytes each) ---- */
static void s_0A6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x1568u;
    uint16_t d7 = 0x005Fu;
    int hit;

    for (;;) {
        hit = rd8(m, a0 + 0x13u) != 0u;             /* 0x0A685A tst.b $13(a0) ; beq */
        if (hit) {
            r->a[0] = a0;
            push_long(m, r, 0x000A6866u);           /* 0x0A6862 bsr.w 0x0A6870 */
            s_0A6870(m, r);
        }
        a0 = r->a[0] + 0x18u;                       /* 0x0A6866 lea $18(a0),a0 */
        r->a[0] = a0;
        d7 = (uint16_t)(d7 - 1u);                   /* 0x0A686A dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = set_word(r->d[7], d7);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0A686E rts */
}

/* ---- 0x0A66FE: feed the freshly built box to the rectangle pass and the
 * 16-entry cell pass ---- */
static void s_0A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A66FE movem.l d2-d5/d7,-(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x0AE4u)); /* 0x0A6702 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x0AE0u)); /* 0x0A6706 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 - 0x0AE2u)); /* 0x0A670A */
    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x0ADEu)); /* 0x0A670E */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x0ADCu)); /* 0x0A6712 */
    r->d[5] &= 0xFFFF0000u;                             /* 0x0A6716 clr.w d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)           /* 0x0A6718 btst.b #0 */
        r->d[5] |= 0x0010u;                             /* 0x0A6720 ori.w #$10 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0u)           /* 0x0A6724 btst.b #1 */
        r->d[5] |= 0x0040u;                             /* 0x0A672C ori.w #$40 */
    push_long(m, r, 0x000A6734u);                       /* 0x0A6730 bsr.w 0x0A6854 */
    s_0A6854(m, r);
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u) {         /* 0x0A6734 btst.b #0 ; beq */
        push_long(m, r, 0x000A6740u);                   /* 0x0A673C bsr.w 0x0A6ACE */
        Ea_0A6ACE(m, r);
    }
    r->d[2] = rd32(m, r->a[7] + 0u);                    /* 0x0A6740 movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[7] += 24u;                                     /* + rts (0x0A6744) */
}

/* cmp2.w (ea),Dn: Z-outside test -- 1 when v lies outside the signed
 * inclusive bounds {w[ea], w[ea+2]}. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ---- 0x0BD516: solid-bit probe of the 0x994 column map cell at (D0,D1).
 * Entered by bsr, so it pops its own return address. ---- */
static uint16_t s_0BD516b(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint32_t a0;
    uint16_t probe;

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));    /* 0x0BD516 sub.w $998(a5),d0 */
    d0 = (uint16_t)((int16_t)d0 >> 2);              /* 0x0BD51A asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x099Cu)) {              /* 0x0BD51C bcc -> 0 */
        *a0_out = r->a[0];
        r->a[7] += 4u;                              /* 0x0BD544 rts */
        return 0u;
    }
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));    /* 0x0BD522 sub.w $99a(a5),d1 */
    d1 = (uint16_t)((int16_t)d1 >> 1);              /* 0x0BD526 asr.w #1 */
    if (d1 >= rd16(m, a5 + 0x099Eu)) {              /* 0x0BD528 bcc -> 0 */
        *a0_out = r->a[0];
        r->a[7] += 4u;                              /* 0x0BD544 rts */
        return 0u;
    }
    a0 = rd32(m, a5 + 0x0994u);                     /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)              /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
          rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 2));
    *a0_out = a0;
    /* 0x0BD538 bftst (a0){D0:1} (ext word 0x0801): the ext.l'd D0 is the bit
     * offset from the MSB of the cell block; the field is one bit wide. */
    {
        int32_t off = (int32_t)d0;                  /* 0x0BD52E ext.l d0 */
        uint32_t ea = a0 + (uint32_t)(off >> 3);
        unsigned bit = (unsigned)off & 7u;

        probe = ((rd8(m, ea) & (uint8_t)(0x80u >> bit)) != 0u) ? 0xFFFFu : 0u;
    }
    r->a[7] += 4u;                                  /* 0x0BD540 rts */
    return probe;
}

/* ---- 0x0BD546: rectangle probe.  D0/D1 are restored by the movem.w pair;
 * the result only exists as the condition codes (Z set = "nothing hit").
 * Returns 1 when Z is set, 0 otherwise. ---- */
static int s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint16_t probe, d2w;
    uint32_t a0, a1;

    push_word(m, r, d1w);                           /* 0x0BD546 movem.w d0-d1,-(a7) */
    push_word(m, r, d0w);
    push_long(m, r, 0x000BD54Cu);                   /* 0x0BD54A bsr.b 0x0BD516 */
    probe = s_0BD516b(m, r, &a0);
    /* 0x0BD54C movem.w (a7)+,d0-d1: MAME/Musashi restores a word with
     * MAKE_INT_16, i.e. the word is SIGN-EXTENDED into the whole register. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->a[0] = a0;

    if (probe != 0u) {                              /* 0x0BD550 bne.b 0x0BD59C */
        r->a[7] += 4u;
        return 0;                                   /* Z clear */
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {        /* 0x0BD552 tst.w ; 0x0BD558 bmi */
        r->d[0] = 0u;                               /* 0x0BD59A moveq #0,d0 */
        r->a[0] = a0;
        r->a[7] += 4u;
        return 1;                                   /* Z set */
    }
    push_long(m, r, r->a[1]);                       /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                     /* 0x0BD55E move.w $41b818,d2 */
    a1 = 0x0041B81Cu;                               /* 0x0BD564 lea $41b81c,a1 */
    for (;;) {
        a0 = rd32(m, a1);                           /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!cmp2_out(m, a0 + 0x0034u, d0w)) {      /* 0x0BD56C cmp2.w ; bcs 0x0BD57C */
            if (!cmp2_out(m, a0 + 0x003Cu, d1w)) {  /* 0x0BD574 cmp2.w ; bcc 0x0BD5A6 */
                r->d[2] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;                       /* 0x0BD5A6 moveq #1,d0 */
                r->a[0] = a0;
                r->a[7] += 4u;
                return 0;                           /* Z clear */
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {          /* 0x0BD57C tst.l $24(a0) ; beq */
            if (!cmp2_out(m, a0 + 0x0024u, d0w)) {  /* 0x0BD582 cmp2.w ; bcs */
                if (!cmp2_out(m, a0 + 0x002Cu, d1w)) { /* 0x0BD58A cmp2.w ; bcc 0x0BD59E */
                    r->d[2] = rd32(m, r->a[7] + 0u);
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;                   /* 0x0BD59E moveq #2,d0 */
                    r->a[0] = a0;
                    r->a[7] += 4u;
                    return 0;                       /* Z clear */
                }
            }
        }
        d2w = (uint16_t)(d2w - 1u);                 /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;
    }
    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                                   /* 0x0BD59A moveq #0,d0 */
    r->a[0] = a0;
    r->a[7] += 4u;
    return 1;                                       /* Z set */
}

int Ea_16425C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w, d1w;
    int zset;

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x16425C move.w $46(a4),d0 */
    d1w = (uint16_t)(rd16(m, a4 + 0x004Au) - 8u);   /* 0x164260/0x164264 subi.w #8 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0016426Eu);                   /* 0x164268 jsr 0x0BD546 */
    zset = s_0BD546(m, r);

    if (!zset) {                                    /* 0x16426E beq.w 0x164286 */
        wr32(m, a4 + 0x001Cu, 0x001643C4u);         /* 0x164272 move.l #$1643c4,$1c(a4) */
        r->a[0] = a4 + 0x0034u;                     /* 0x16427A lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x16427E move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x164282 clr.w $44(a4) */
    }
    r->a[2] = a5 + 0x3794u;                         /* 0x164286 lea $3794(a5),a2 */
    push_long(m, r, 0x00164290u);                   /* 0x16428A jsr 0x1503F8 */
    s_1503F8(m, r);
    wr8(m, a5 - 0x0AD8u,                            /* 0x164290 bset.b #0 */
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x01u));
    wr8(m, a5 - 0x0AD8u,                            /* 0x164296 bset.b #1 */
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u));
    push_long(m, r, 0x001642A2u);                   /* 0x16429C jsr 0xA66FE */
    s_0A66FE(m, r);
    push_long(m, r, 0x001642A8u);                   /* 0x1642A2 jsr 0x14F348 */
    s_14F348(m, r);
    Ea_003AAC(m, r);                                /* 0x1642A8 jmp 0x3AAC */
    return 0;
}
