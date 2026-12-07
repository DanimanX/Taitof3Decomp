/* ROM 0x0AF0E8: re-arm the actor's state block and hand control to the current
 * state handler through the object's own function pointers.
 *
 *   0AF0E8  bsr.w $0AEED8                    (foot/edge test)
 *   0AF0EC  tst.w D0 ; beq 0AF118            (0 = already clear, skip)
 *   0AF0F0  D0 = 6, D1 = 7 ; if 0xAC(a4) != 0 -> D0 = 7, D1 = 6
 *   0AF0FE  bfset 0x5E(a4){0:1} ; long 0xAF5CC -> 0x1C(a4)
 *   0AF10C  A0 = a4+0x34 ; 0x20(a4) = A0 ; word 0x44(a4) = 0
 *   0AF118  jmp $3FDE.w                      -> jmp ([$14,a4])
 *
 * 0x3FDE is a jump through the object's state pointer at A4+0x14 (0x0AF32A in
 * the capture); that handler ends at 0x3FE4 -> jmp ([$18,a4]) = 0x0AF456, which
 * ends at 0x3FEA (bsr 0x3FF4 then the 0x3FB6 epilogue: A6 = 0x3FBE, the same
 * value parked at (a4), rts). Both indirect targets are translated below. */
#include "ea_auto.h"

static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: true when v is outside the signed bounds {lo,hi} at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD5B6: row lookup with (D0.w = row-coordinate, D1.w = column). */
static void h_0BD5B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, a0;

    r->a[7] -= 2u;                                  /* 0x0BD5B6 move.w d2,-(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[2]);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x099Au)));
    d0 = set_word(d0, asr_w((uint16_t)d0, 1));       /* 0x0BD5BC */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu))       /* 0x0BD5BE bcc */
        goto off;
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x0998u)));
    d2 = set_word(d2, asr_w((uint16_t)d2, 2));       /* 0x0BD5CA */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu))       /* 0x0BD5CC bcc */
        goto off;
    a0 = rd32(m, a5 + 0x098Cu);                      /* 0x0BD5D2 movea.l $98c(a5),a0 */
    goto walk;

off:
    d0 = set_word(r->d[0], 0x8000u);                 /* 0x0BD612 move.w #$8000,d0 */
    a0 = 0x000BD5AEu;                                /* 0x0BD616 movea.l #$bd5ae,a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
    return;

walk:
    d1 = set_word(r->d[1], (uint16_t)r->d[1]);
    d0 = set_word(d0, rd16(m, a0 + sx16((uint16_t)d0) * 2u)); /* 0x0BD5F8 */
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));         /* 0x0BD5FC neg.w */
    a0 += sx16(rd16(m, a0 + sx16((uint16_t)d0) - 2u));        /* 0x0BD5FE adda.w -$2(a0,d0.w) */
    a0 -= 4u;                                                 /* 0x0BD602 */
    do {
        a0 += 4u;                                             /* 0x0BD604 */
    } while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0));   /* 0x0BD608 blt */
    d0 = set_word(d0, rd16(m, a0));                           /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += sx16(rd16(m, a0));                                  /* 0x0BD60C adda.w (a0),a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);     /* move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
}

/* ROM 0x0BD620: the same walk with the tables at A5+0x990 / A5+0x988. */
static void h_0BD620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, a0;

    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)r->d[2]);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x099Au)));
    d0 = set_word(d0, asr_w((uint16_t)d0, 1));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu))
        goto off;
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x0998u)));
    d2 = set_word(d2, asr_w((uint16_t)d2, 2));
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu))
        goto off;
    a0 = rd32(m, a5 + 0x0990u);
    goto walk;

off:
    d0 = set_word(r->d[0], 0x7FFFu);                 /* 0x0BD67C move.w #$7fff,d0 */
    a0 = 0x000BD5AEu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
    return;

walk:
    d1 = set_word(r->d[1], (uint16_t)r->d[1]);
    d0 = set_word(d0, rd16(m, a0 + sx16((uint16_t)d0) * 2u));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
    a0 += sx16(rd16(m, a0 + sx16((uint16_t)d0) - 2u));
    a0 -= 4u;
    do {
        a0 += 4u;                                             /* 0x0BD66E */
    } while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0));   /* 0x0BD672 bgt */
    d0 = set_word(d0, rd16(m, a0));
    a0 += 2u;
    a0 += sx16(rd16(m, a0));
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
}

/* ROM 0x04412: returns the Z flag (set when the arg D0.w < the looked-up key),
 * D0/D1/D2 restored. A0 = the row record (left by 0x0BD5B6). */
static int h_04412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0s = r->d[0], d1s = r->d[1], d2s = r->d[2];
    uint32_t d0, d1, d2;
    int z;

    d2 = set_word(d2s, (uint16_t)d0s);                /* 0x044416 move.w d0,d2 */
    d0 = set_word(d0s, rd16(m, a4 + 0x46u));          /* 0x044418 */
    d1 = set_word(d1s, (uint16_t)(rd16(m, a4 + 0x4Au) - 2u)); /* 0x04441C/0x044420 */
    {                                                  /* 0x044422 exg.l d1,d0 */
        uint32_t t = d0; d0 = d1; d1 = t;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x04442Au);                       /* 0x044424 jsr $bd5b6.l */
    h_0BD5B6(m, r);
    d0 = r->d[0];
    z = (int16_t)(uint16_t)d2 > (int16_t)(uint16_t)d0;  /* 0x04442A cmp.w ; ble -> -1 */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->d[2] = d2s;
    r->a[7] += 4u;                                    /* 0x04443A rts */
    return z;
}

/* ROM 0x0443C: mirror of 0x04412 through 0x0BD620; Z set when arg > key. */
static int h_0443C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0s = r->d[0], d1s = r->d[1], d2s = r->d[2];
    uint32_t d0, d1, d2;
    int z;

    d2 = set_word(d2s, (uint16_t)d0s);
    d0 = set_word(d0s, rd16(m, a4 + 0x46u));
    d1 = set_word(d1s, (uint16_t)(rd16(m, a4 + 0x4Au) - 2u));
    {
        uint32_t t = d0; d0 = d1; d1 = t;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x04444Eu);                       /* 0x04444E jsr $bd620.l */
    h_0BD620(m, r);
    d0 = r->d[0];
    z = (int16_t)(uint16_t)d2 < (int16_t)(uint16_t)d0;  /* 0x044454 cmp.w ; bge -> -1 */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->d[2] = d2s;
    r->a[7] += 4u;
    return z;
}

/* ROM 0x0456E: probe (0x46(a4), 0x4A(a4)-0x28) through 0x0BDB38. */
static void h_0456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    d2 = set_word(r->d[2], (uint16_t)d1);
    d1 = set_word(d1, (uint16_t)(d1 - 0x0028u));
    d2 = set_word(d2, (uint16_t)(d2 - 2u));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x00458Au);
    Ea_0BDB38(m, r);
    r->d[0] = (uint16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* ROM 0x04590: same probe through 0x0BDD0E. */
static void h_04590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    d2 = set_word(r->d[2], (uint16_t)d1);
    d1 = set_word(d1, (uint16_t)(d1 - 0x0028u));
    d2 = set_word(d2, (uint16_t)(d2 - 2u));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x0045ACu);
    Ea_0BDD0E(m, r);
    r->d[0] = (uint16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* ROM 0x04466: ground probe and box latch (see ea_0B030A.c). */
static void h_04466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t a0;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    d1 = set_word(d1, (uint16_t)(d1 - 0x0008u));
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x00447Cu);
    Ea_0BD9F2(m, r);

    a0 = r->a[0];
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 0x00u));
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 0x02u));
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 0x04u));
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 0x06u));

    if ((int16_t)rd16(m, a4 + 0x4Au) == (int16_t)(uint16_t)r->d[0]) {
        /* same surface */
    } else if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au)) {
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u);
    } else {
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u);
    }

    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0044B8u);
    h_0456E(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);

    push_long(m, r, 0x0044C2u);
    h_04590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);

    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* bfset/bfextu memory helpers: the field is counted from the MSB of the
 * 32-bit read at the adjusted address. */
static void bfset_mem(const f3mem_t *m, uint32_t ea, unsigned off, unsigned width)
{
    uint32_t d;

    ea += off / 8u;
    off %= 8u;
    d = rd32(m, ea);
    d |= (0xFFFFFFFFu << (32u - width)) >> off;
    wr32(m, ea, d);
}

static int bftst_mem(const f3mem_t *m, uint32_t ea, unsigned off, unsigned width)
{
    ea += off / 8u;
    off %= 8u;
    return (rd32(m, ea) & ((0xFFFFFFFFu << (32u - width)) >> off)) != 0u;
}

/* ROM 0x004CB0: sound for the object's owner. */
static void h_004CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0s = r->d[0], a0s = r->a[0];
    uint32_t tbl;
    uint16_t d0;

    r->a[7] -= 8u;                                    /* 0x004CB0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, d0s);
    wr32(m, r->a[7] + 4u, a0s);

    a0 = rd32(m, r->a[4] + 0x04u);                    /* 0x004CB4 movea.l $4(a4),a0 */
    if ((rd8(m, a0 + 0x11u) & 0x01u) == 0u)           /* 0x004CB8 btst.b #0 */
        goto done;
    if ((rd8(m, a0 + 0x11u) & 0x02u) != 0u) {         /* 0x004CC2 btst.b #1 ; bne */
        tbl = 0x00004D58u;                            /* 0x004CE0 lea $4d58(pc),a0 */
        if ((rd8(m, tbl + 0x10u) & 0x08u) == 0u)       /* 0x004CE6 btst.b #3,$10(a0) */
            goto tail;
        tbl = 0x00004D68u;                            /* 0x004CEE */
    } else {
        tbl = 0x00004D50u;                            /* 0x004CCA */
        if ((rd8(m, tbl + 0x10u) & 0x08u) == 0u) {     /* 0x004CD0 */
            goto tail;
        }
        tbl = 0x00004D60u;                            /* 0x004CD8 */
    }

tail:
    d0 = (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u);      /* 0x004D14 addq.w #1 */
    wr16(m, a5 - 0x60B2u, d0);
    if ((int16_t)d0 >= 4) {                           /* 0x004D1C cmpi.w #4 ; blt */
        d0 = 0u;                                      /* 0x004D24 moveq #0 */
        wr16(m, a5 - 0x60B2u, 0u);                    /* 0x004D26 */
    }
    d0 = rd16(m, tbl + sx16(d0) * 2u);                /* 0x004D2A move.w (a0,d0.w*2),d0 */
    push_word(m, r, d0);                              /* 0x004D2E move.w d0,-(a7) */
    push_long(m, r, 0x004D36u);                       /* 0x004D30 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                    /* 0x004D36 lea 2(a7),a7 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                  /* 0x004D3A movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                    /* 0x004D3E rts */
}

/* ROM 0x003FB6: park the resume PC at object+0 and return to the caller. */
static void h_003FB6(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = 0x00003FBEu;                            /* 0x003FB6 lea $3fbe(pc),a6 */
    wr32(m, r->a[4], 0x00003FBEu);                    /* 0x003FBA move.l a6,(a4) */
    r->a[7] += 4u;                                    /* 0x003FBC rts */
}

/* ROM 0x0AF456: the "carry/attack" handler; ends at 0x3FEA (bsr 0x3FF4 then
 * the 0x3FB6 epilogue). */
static void h_0AF456(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0, d1;

    d0 = set_word(r->d[0], rd16(m, a4 + 0xCCu));       /* 0x0AF456 */
    if ((uint16_t)d0 != 0u) {                          /* 0x0AF45A beq */
        wr16(m, a4 + 0xCCu, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0AF45C subq.w #1 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)d0 - 1u));
    }

    push_long(m, r, 0x0AF460u);                        /* 0x0AF460 jsr $49f2.w */
    Ea_0049F2(m, r);
    if ((int16_t)(uint16_t)r->d[0] == 0)               /* 0x0AF464 tst.w ; beq */
        goto no_move;
    if ((int16_t)(uint16_t)r->d[0] < 0)                /* 0x0AF468 blt */
        goto check_bits;
    if ((int16_t)(uint16_t)r->d[1] < 0x20)             /* 0x0AF46A cmpi.w #$20 ; blt */
        goto no_move;
check_bits:
    if (bftst_mem(m, a4 + 0x5Eu, 11, 1)) {            /* 0x0AF470 */
        if (!bftst_mem(m, a4 + 0x5Eu, 1, 1))          /* 0x0AF478 ; beq -> 0x0AF498 */
            goto no_move;
    }
    wr32(m, a4 + 0x1Cu, 0x000AF880u);                  /* 0x0AF480 */
    r->a[0] = a4 + 0x34u;                              /* 0x0AF488 lea */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x0AF48C */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x0AF490 clr.w */
    goto tail;

no_move:
    if ((int16_t)rd16(m, a4 + 0x56u) < 0)              /* 0x0AF498 tst.w ; blt */
        goto tail;
    a0 = rd32(m, a4 + 0x04u);                          /* 0x0AF4A0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x10u) == 0u)                     /* 0x0AF4A4 tst.w ; beq */
        goto tail;
    wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u)); /* 0x0AF4AC */

    push_long(m, r, 0x0AF4B4u);                        /* 0x0AF4B0 jsr $4a50.w */
    Ea_004A50(m, r);
    push_long(m, r, 0x0AF4B8u);                        /* 0x0AF4B4 jsr $4cb0.w */
    h_004CB0(m, r);

    d0 = 2u;                                           /* 0x0AF4B8 moveq #2,d0 */
    wr32(m, a4 + 0x64u, 0x00028000u);                  /* 0x0AF4BA */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x54u));       /* 0x0AF4C2 */
    wr16(m, a4 + 0x54u, 0x000Au);                      /* 0x0AF4C6 */
    d1 = set_word(d1, (uint16_t)(d1 - 0x0Au));         /* 0x0AF4CC */
    wr16(m, a4 + 0x4Au, (uint16_t)(rd16(m, a4 + 0x4Au) + (uint16_t)d1)); /* 0x0AF4D0 */
    d1 = rd8(m, a0 + 0x10u);                           /* 0x0AF4D4 move.b $10(a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 1));  /* 0x0AF4D8 lsr.w #1 */
    d1 = set_word(d1, (uint16_t)(d1 & 1u));            /* 0x0AF4DA andi.w #1 */
    if (d1 != 0u)                                      /* 0x0AF4DE beq */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0AF4E0 addq.w #1 */
    wr16(m, a0 + 0x10u, 0u);                           /* 0x0AF4E2 clr.w */
    wr16(m, a4 + 0x56u, 0xFFFFu);                      /* 0x0AF4E6 */
    bfset_mem(m, a4 + 0x5Eu, 0, 1);                    /* 0x0AF4EC */

    push_word(m, r, 0x006Du);                          /* 0x0AF4F2 move.w #$6d,-(a7) */
    push_long(m, r, 0x0AF4FCu);                        /* 0x0AF4F6 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                     /* 0x0AF4FC lea 2(a7),a7 */
    wr16(m, a4 + 0x62u, (uint16_t)d0);                 /* 0x0AF500 move.w d0,$62(a4) */
    d0 = rd32(m, 0x000AF520u + sx16((uint16_t)d0) * 4u); /* 0x0AF504 */
    r->d[0] = d0;
    wr32(m, a4 + 0x1Cu, r->d[0]);                      /* 0x0AF50C move.l d0,$1c(a4) */
    r->a[0] = a4 + 0x34u;                              /* 0x0AF510 lea */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x0AF514 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x0AF518 clr.w */

tail:
    /* 0x0AF51C jmp $3fea.w -> bsr $3ff4 ; bra $3fb6 */
    push_long(m, r, 0x003FF0u);
    (void)Ea_003FF4(m, r);
    h_003FB6(m, r);
}

static int h_0AF32A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;
    int z;

    push_long(m, r, 0x0AF32Eu);                        /* 0x0AF32A jsr $49f2.w */
    Ea_0049F2(m, r);
    if ((int16_t)(uint16_t)r->d[0] != 0)               /* 0x0AF32E tst.w ; bne */
        goto tail;

    push_long(m, r, 0x0AF338u);                        /* 0x0AF334 jsr $4466.w */
    h_04466(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x4Au)) { /* 0x0AF338 ble */
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00002000u); /* 0x0AF33E */
        goto tail;
    }
    if (rd16(m, a4 + 0xCCu) != 0u)                     /* 0x0AF34A tst.w ; bne */
        goto tail;

    push_long(m, r, 0x0AF356u);                        /* 0x0AF352 jsr $471a.w */
    Ea_00471A(m, r);
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x4Au)));
    if ((int16_t)(uint16_t)d1 < 0)                     /* 0x0AF35A bge */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x0AF35C neg.w */
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d1 > 0x10)                  /* 0x0AF35E cmpi.w #$10 ; bgt */
        goto tail;

    d2 = set_word(r->d[2], 0u);                        /* 0x0AF366 clr.w d2 */
    r->d[2] = d2;
    d0 = r->d[0];
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0x46u)) { /* 0x0AF368 blt */
        push_long(m, r, 0x0AF38Eu);                    /* 0x0AF38A jsr $4412.w */
        z = h_04412(m, r);
        if (!z)                                        /* 0x0AF38E bne */
            goto tail;
        if ((int16_t)rd16(m, a4 + 0xC4u) < 0) {        /* 0x0AF392 tst.w ; bge */
            if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC0u)) /* 0x0AF398 blt */
                goto tail;
        }
    } else {
        d2 = d2 ^ 1u;                                  /* 0x0AF36E bchg.b #0,d2 */
        r->d[2] = d2;
        push_long(m, r, 0x0AF376u);                    /* 0x0AF372 jsr $443c.w */
        z = h_0443C(m, r);
        if (!z)                                        /* 0x0AF376 bne */
            goto tail;
        if ((int16_t)rd16(m, a4 + 0xC6u) < 0) {        /* 0x0AF37A tst.w ; bge */
            if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC2u)) /* 0x0AF380 bgt */
                goto tail;
        }
    }

    /* 0x0AF3A0 */
    if ((int16_t)rd16(m, a4 + 0xACu) != (int16_t)(uint16_t)r->d[2]) {
        wr32(m, a4 + 0x1Cu, 0x000AF5CCu);              /* 0x0AF3A6 */
        goto place;
    }
    d0 = r->d[0];                                      /* 0x0AF3B2 */
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0x46u)) {
        if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a4 + 0xC0u)) /* 0x0AF3CC bge */
            goto attack;
        wr32(m, a4 + 0x1Cu, 0x000AF590u);              /* 0x0AF3CE */
        goto place;
    }
    if ((int16_t)(uint16_t)d0 <= (int16_t)rd16(m, a4 + 0xC2u)) /* 0x0AF3BC ble */
        goto attack;
    wr32(m, a4 + 0x1Cu, 0x000AF590u);                  /* 0x0AF3BE */
    goto place;

attack:
    bfset_mem(m, a4 + 0x5Eu, 13, 1);                   /* 0x0AF3D8 bfset {13:1} */
    wr16(m, a4 + 0xCCu, 0x0046u);                      /* 0x0AF3DE */
    wr32(m, a4 + 0x68u, 0xFFFE2000u);                  /* 0x0AF3E4 */
    wr32(m, a4 + 0x64u, 0x0001C000u);                  /* 0x0AF3EC */
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x46u)));
    d1 = set_word(r->d[1], (uint16_t)d0);              /* 0x0AF3F8 move.w d0,d1 */
    if ((int16_t)(uint16_t)d0 >= 0) {                  /* 0x0AF3FA bge */
        /* keep */
    } else {
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0AF3FC neg.w */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x0AF3FE */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d0 > 0x30) {                /* 0x0AF400 bgt 0x0AF424 */
        wr32(m, a4 + 0x68u, 0u);                       /* 0x0AF424 */
        wr32(m, a4 + 0x64u, 0u);                       /* 0x0AF42C */
        wr32(m, a4 + 0x1Cu, 0x000AF5B4u);              /* 0x0AF434 */
        goto place;
    }
    if ((int16_t)(uint16_t)d0 > 0x20) {                /* 0x0AF406 bgt 0x0AF43E */
        wr32(m, a4 + 0x1Cu, 0x000AF6E0u);              /* 0x0AF43E */
        goto place;
    }
    d1 = set_word(d1, (uint16_t)(d1 & 0xFFFFu));       /* 0x0AF40C andi.l #$ffff */
    d1 = (d1 << 16) | (d1 >> 16);                      /* 0x0AF412 swap d1 */
    d1 = (uint32_t)((int32_t)d1 >> 6);                 /* 0x0AF414 asr.l #6 */
    r->d[1] = d1;
    wr32(m, a4 + 0x64u, d1);                           /* 0x0AF416 */
    wr32(m, a4 + 0x1Cu, 0x000AF6AAu);                  /* 0x0AF41A */

place:
    r->a[0] = a4 + 0x34u;                              /* 0x0AF446 lea */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x0AF44A */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x0AF44E clr.w */

tail:
    /* 0x0AF452 jmp $3fe4.w -> jmp ([$18,a4]) */
    if (rd32(m, a4 + 0x18u) == 0x000AF456u) {
        h_0AF456(m, r);
        return 0;
    }
    return -1;
}

/* ROM 0x0AEED8: foot probe test (see ea_0AEED8.c); D0.w = 0xFFFF blocked. */
static void h_0AEED8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0;

    push_long(m, r, 0x0AEEDCu);                        /* 0x0AEED8 jsr $4466.w */
    h_04466(m, r);

    d0 = (int16_t)rd16(m, a4 + 0x46u);                 /* 0x0AEEDC */
    if (rd16(m, a4 + 0xACu) == 0u) {                   /* 0x0AEEE0 tst.w $ac(a4) */
        d0 = (int16_t)(uint16_t)(d0 - 8);              /* 0x0AEEE6 addi.w #$fff8 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC4u));
        if (d0 > (int16_t)rd16(m, a4 + 0xC0u))         /* 0x0AEEEE sub.w ; bgt */
            goto zero;
    } else {
        d0 = (int16_t)(uint16_t)(d0 + 8);              /* 0x0AEEF6 addq.w #8 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xC6u));
        if (d0 < (int16_t)rd16(m, a4 + 0xC2u))         /* 0x0AEEFC sub.w ; blt */
            goto zero;
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);              /* 0x0AEF02 */
    r->a[7] += 4u;                                     /* 0x0AEF06 rts */
    return;

zero:
    r->d[0] = set_word(r->d[0], 0u);                   /* 0x0AEF08 clr.w d0 */
    r->a[7] += 4u;                                     /* 0x0AEF0A rts */
}

static int ea_0af0e8_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t p;

    push_long(m, r, 0x0AF0ECu);                        /* 0x0AF0E8 bsr.w $aeed8 */
    h_0AEED8(m, r);

    if ((int16_t)(uint16_t)r->d[0] != 0) {             /* 0x0AF0EC tst.w ; beq */
        r->d[0] = 6u;                                  /* 0x0AF0F0 moveq #6,d0 */
        r->d[1] = 7u;                                  /* 0x0AF0F2 moveq #7,d1 */
        if (rd16(m, a4 + 0xACu) != 0u) {               /* 0x0AF0F4 tst.w ; beq */
            r->d[0] = 7u;                              /* 0x0AF0FA */
            r->d[1] = 6u;                              /* 0x0AF0FC */
        }
        bfset_mem(m, a4 + 0x5Eu, (int)r->d[0], 1);       /* 0x0AF0FE bfset {d0:1} */
        wr32(m, a4 + 0x1Cu, 0x000AF5CCu);              /* 0x0AF104 */
        r->a[0] = a4 + 0x34u;                          /* 0x0AF10C lea */
        wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0AF110 */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x0AF114 clr.w */
    }

    /* 0x0AF118 jmp $3fde.w -> jmp ([$14,a4]) */
    p = rd32(m, a4 + 0x14u);
    if (p == 0x000AF32Au)
        return h_0AF32A(m, r);
    return -1;                                         /* target not translated */
}

/* 0x0AF0E8 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0AF0E8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0af0e8_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
