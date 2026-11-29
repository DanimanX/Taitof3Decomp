/* ROM 0x15C564: object state step entered on the caller's Z flag.  Z clear
 * re-arms the object at state 0x15C7E2 and stages six spawn records (0x11D
 * 0x121 0x123 0x120 0x124 0x126) through 0x00393C, then weighs the tiles
 * (0x15033C) and tail-jumps into 0x003AAC; Z set decrements +0x56 and, only
 * once that counter ran out, stages four records (0x11D 0x123 0x126 0x124),
 * re-arms at 0x15C2D4 and ticks 0x14F2E0 before 0x003AAC. */
#include "ea_auto.h"

/* 68020 bit-field accesses on Work RAM count the bit from the MSB of the
 * addressed byte ({0:1} = bit 7 = 0x80). */
static int bftst_b(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    return (rd8(m, addr) & mask) != 0;
}

/* cmp2.w: signed range test of v against the {lo,hi} pair at addr; the ROM's
 * bcs means "outside" (v < lo or v > hi). */
static int outside_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x0A6954: hand the anim block at $4(A4) back to the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, r->a[4] + 0x04u);        /* 0x0A6954 move.l $4(a4),d0 */

    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0A6958 beq.b $a6974 */
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C movea.l -$ae8(a5),a0 */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 move.l a0,-$ae8(a5) */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, r->a[4] + 0x04u, 0u);              /* 0x0A696C move.l #0,$4(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x0BD516: tile-grid probe. D0.w = 0xFFFF when the cell's bit 0 is set, 0
 * when it is clear or the point falls outside the grid. */
static void s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, base, off;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD51A asr.w #2 */
    r->d[0] = d0;
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {   /* 0x0BD51C bcc.b $bd542 */
        r->d[0] = 0u;                              /* 0x0BD542 moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD526 asr.w #1 */
    r->d[1] = d1;
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {   /* 0x0BD528 bcc.b $bd542 */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }
    d0 = set_word(d0, (uint16_t)d0);               /* 0x0BD52E ext.l d0 */
    r->d[0] = d0;
    base = rd32(m, a5 + 0x0994u);                  /* 0x0BD530 movea.l $994(a5),a0 */
    /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
    off = (uint32_t)(int32_t)(int16_t)rd16(m, base + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    r->a[0] = base + off;
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    if (bftst_b(m, r->a[0], 0x80u))
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    else
        r->d[0] = set_word(r->d[0], 0x0000u);
    r->a[7] += 4u;                                 /* 0x0BD540 rts */
}

/* 0x0BD546: look the probed point up in the 0x41B818 floor record list.
 * Returns 1 when the point is inside a record's +0x34 box, 2 for its +0x24
 * box, 0 when nothing matched; A0 = the record looked at. */
static uint32_t s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_d0 = r->d[0], save_d1 = r->d[1];
    uint32_t d0w, d1w, d2, a0, a1;
    int bit;

    /* 0x0BD546 movem.w d0-d1,-(a7) */
    r->a[7] -= 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    push_long(m, r, 0x0BD54Cu);                    /* 0x0BD54A bsr.b $bd516 */
    s_bd516(m, r);
    bit = ((uint16_t)r->d[0] != 0u);
    /* 0x0BD54C movem.w (a7)+,d0-d1 */
    r->d[0] = save_d0;
    r->d[1] = save_d1;
    r->a[7] += 4u;
    if (bit) {                                     /* 0x0BD550 bne.b $bd59c */
        r->a[7] += 4u;
        return r->d[0];
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 bmi.b $bd59a */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0u;
    }
    /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));  /* 0x0BD55E */
    a1 = 0x0041B81Cu;                              /* 0x0BD564 lea.l $41b81c.l,a1 */
    a0 = r->a[0];
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)r->d[1];
        if (!outside_w(m, a0 + 0x34u, d0w)) {      /* 0x0BD56C cmp2.w $34(a0),d0 */
            if (!outside_w(m, a0 + 0x3Cu, d1w)) {  /* 0x0BD574 cmp2.w $3c(a0),d1 */
                /* 0x0BD5A6 movem.l (a7)+,d2/a1 ; moveq #1,d0 */
                r->d[2] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;
                r->a[0] = a0;
                r->a[7] += 4u;
                return 1u;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {            /* 0x0BD57C tst.l $24(a0) */
            if (!outside_w(m, a0 + 0x24u, d0w)) {   /* 0x0BD582 */
                if (!outside_w(m, a0 + 0x2Cu, d1w)) { /* 0x0BD58A */
                    /* 0x0BD59E movem.l (a7)+,d2/a1 ; moveq #2,d0 */
                    r->d[2] = rd32(m, r->a[7] + 0u);
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;
                    r->a[0] = a0;
                    r->a[7] += 4u;
                    return 2u;
                }
            }
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0BD592 dbra */
        r->d[2] = d2;
        if ((int16_t)(uint16_t)d2 == -1)
            break;
    }
    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0u;
}

/* 0x14F550: copy the floor record under the object's origin into +0xBC..+0xC4
 * and remember the record in +0xC6 (or clear it). */
static void s_14f550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t res;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x14F550 move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F554 move.w $46(a4),d0 */
    push_long(m, r, 0x14F55Eu);                     /* 0x14F558 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);
    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);       /* 0x14F55E move.w d0,$bc(a4) */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0] + 0x00u)); /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x02u)); /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x04u)); /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x06u)); /* 0x14F572 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x14F578 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F57A */
    push_long(m, r, 0x14F584u);                     /* 0x14F57E jsr $bd546.l */
    res = s_bd546(m, r);
    if ((int32_t)res <= 0)                          /* 0x14F584 ble.w $14f58e */
        wr32(m, a4 + 0x00C6u, 0u);                  /* 0x14F58E */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);             /* 0x14F588 move.l a0,$c6(a4) */
    r->a[7] += 4u;                                  /* 0x14F596 rts */
}

/* 0x15033C: add the object's tile weight (ROM long table 0x783C indexed by
 * +0x5A - 0x101) to the accumulator at (A5-0x842, or A5+0x9A)+0x62, doubled
 * when the 0x15039A probe is negative and again when bit 7 of *(A4+4)+0x10 is
 * set; bit 5 of that byte skips the whole body. */
static void s_15033c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1, d0, d1;
    int probe;

    /* 0x15033C movem.l d0/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[0]);
    a0 = rd32(m, a4 + 0x0004u);                     /* 0x150340 movea.l $4(a4),a0 */
    r->a[0] = a0;
    a1 = a5 - 0x0842u;                              /* 0x150344 lea.l -$842(a5),a1 */
    r->a[1] = a1;
    if ((rd8(m, a0 + 0x0010u) & 0x20u) != 0u) {     /* 0x150348 btst.b #$5,$10(a0) */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x150394 movem.l (a7)+,d0/a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;                              /* 0x150398 rts */
        return;
    }
    if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u) {     /* 0x150350 btst.b #$3,$10(a0) */
        a1 = a5 + 0x009Au;                          /* 0x150358 lea.l $9a(a5),a1 */
        r->a[1] = a1;
    }
    a0 = 0x0000783Cu;                               /* 0x15035C lea.l $783c.l,a0 */
    r->a[0] = a0;
    d0 = 0u;                                        /* 0x150362 moveq #0,d0 */
    d0 = set_word(d0, rd16(m, a4 + 0x005Au));       /* 0x150364 move.w $5a(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0101u)); /* 0x150368 subi.w #$101 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x15036C */
    r->d[1] = d1;
    d0 = set_word(d0, rd16(m, a4 + 0x004Au));       /* 0x150370 move.w $4a(a4),d0 */
    r->d[0] = d0;
    push_long(m, r, a0);                            /* 0x150374 movem.l a0,-(a7) */
    push_long(m, r, 0x15037Cu);                     /* 0x150378 bsr.w $15039a */
    (void)Ea_15039A(m, r);
    probe = (r->d[0] != 0u);
    r->a[0] = rd32(m, r->a[7]);                     /* 0x15037C movem.l (a7)+,a0 */
    r->a[7] += 4u;
    if (probe)                                      /* 0x150380 beq.w $150386 */
        r->d[1] = r->d[1] << 1;                     /* 0x150384 asl.l #1,d1 */
    if ((rd8(m, r->a[0] + 0x0010u) & 0x80u) != 0u)  /* 0x150386 btst.b #$7,$10(a0) */
        r->d[1] = r->d[1] << 1;                     /* 0x15038E asl.l #1,d1 */
    wr32(m, r->a[1] + 0x0062u,                       /* 0x150390 add.l d1,$62(a1) */
         rd32(m, r->a[1] + 0x0062u) + r->d[1]);
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x150398 rts */
}

/* 0x003A4A: install the four fixed renderer slots on the object at A4, point
 * its step vector at 0x3A7A, set A6 to it and store it at (A4). */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);             /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);             /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);             /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);             /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                         /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                          /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                 /* 0x003A76 */
    r->a[7] += 4u;                                  /* 0x003A78 rts */
}

/* 0x154A1A / 0x154A3A: the initialiser of the spawn records staged here, both
 * table 0xA6352 entries.  variant 1 is the 0x154A1A entry (+0xAC = 1, D1
 * negated), variant 0 the 0x154A3A entry (+0xAC = 0); both continue at
 * 0x154A54.  Ends with the 0x3A4A install, whose rts returns to the caller. */
static void s_154a1a(const f3mem_t *m, f3regs_t *r, int variant)
{
    uint32_t a4 = r->a[4];
    uint32_t d1;

    push_long(m, r, 0x154A20u);                     /* 0x154A1A jsr $1338.l */
    (void)Ea_001338(m, r);
    d1 = r->d[0] & 0x0000F000u;                     /* 0x154A20 move.l d0,d1 */
    d1 |= 0x00010000u;                              /* 0x154A22 andi.l #$f000 ; 0x154A28 */
    if (variant != 0)                               /* 0x154A2E neg.l d1 (0x154A1A only) */
        d1 = 0u - d1;
    r->d[1] = d1;
    wr16(m, a4 + 0x00ACu, (uint16_t)variant);       /* 0x154A30 / 0x154A4E */
    push_long(m, r, 0x154A5Au);                     /* 0x154A54 jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                      /* 0x154A5A move.l #0,$4(a4) */
    wr32(m, a4 + 0x00DAu, d1);                      /* 0x154A62 move.l d1,$da(a4) */
    push_long(m, r, 0x154A6Cu);                     /* 0x154A66 jsr $1338.l */
    (void)Ea_001338(m, r);
    r->d[0] = (r->d[0] & 0x0000F000u) | 0x00030000u; /* 0x154A6C/0x154A72 */
    wr32(m, a4 + 0x00DEu, r->d[0]);                 /* 0x154A78 */
    wr32(m, a4 + 0x0064u, rd32(m, a4 + 0x00DAu));   /* 0x154A7C */
    wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x00DEu));   /* 0x154A82 */
    r->a[7] -= 2u;                                  /* 0x154A88 move.w $4a(a4),-(a7) */
    wr16(m, r->a[7], rd16(m, a4 + 0x004Au));
    r->a[7] -= 2u;                                  /* 0x154A8C move.w $46(a4),-(a7) */
    wr16(m, r->a[7], rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x154A96u);                     /* 0x154A90 jsr $14f550.l */
    s_14f550(m, r);
    r->a[7] += 4u;                                  /* 0x154A96 addq.w #4,a7 */
    wr16(m, a4 + 0x005Eu, 0u);                      /* 0x154A98 clr.w $5e(a4) */
    wr32(m, a4 + 0x0090u, 0x00002E00u);             /* 0x154A9C move.l #$2e00,$90(a4) */
    wr16(m, a4 + 0x0096u, 0x0046u);                 /* 0x154AA4 move.w #$46,$96(a4) */
    wr32(m, a4 + 0x001Cu, 0x00154B4Cu);             /* 0x154AAA move.l #$154b4c,$1c(a4) */
    wr16(m, a4 + 0x004Eu, 1u);                      /* 0x154AB2 move.w #$1,$4e(a4) */
    wr16(m, a4 + 0x0052u, 2u);                      /* 0x154AB8 move.w #$2,$52(a4) */
    wr16(m, a4 + 0x0054u, 8u);                      /* 0x154ABE move.w #$8,$54(a4) */
    wr16(m, a4 + 0x0056u, 0x0050u);                 /* 0x154AC4 move.w #$50,$56(a4) */
    r->a[0] = a4 + 0x0034u;                         /* 0x154ACA lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x154ACE */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x154AD2 clr.w $44(a4) */
    s_3a4a(m, r);                                   /* 0x154AD6 jmp $3a4a.l */
}

/* 0x00393C dispatches the new object's initialiser through the pointer table
 * at 0xA6352; the records staged here resolve to 0x154A1A / 0x154A3A, which
 * Ea_00393C does not know and treats as a bare rts.  Run that initialiser on
 * the object it returned in D0, then bring back what its exit movem restores
 * (D1 D2 A0 A1 A2 A4) and D0 = the object, as 0x0039B2's movem.l (a7)+,d0. */
static void s_type_init(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->d[0];
    uint32_t sd1, sd2, sa0, sa1, sa2, sa4;
    uint32_t init;

    if (obj == 0u)                                  /* 0x00394A bne -> a dry pool */
        return;
    init = rd32(m, 0x000A6352u                    /* 0x0039A2 lea.l $a6352.l,a0 */
               + (uint32_t)(uint16_t)((rd16(m, obj + 0x005Au) - 1u) & 0x00FFu) * 4u);
    if (init != 0x00154A1Au && init != 0x00154A3Au)
        return;                                     /* already run by Ea_00393C */
    sd1 = r->d[1];
    sd2 = r->d[2];
    sa0 = r->a[0];
    sa1 = r->a[1];
    sa2 = r->a[2];
    sa4 = r->a[4];
    r->a[4] = obj;
    push_long(m, r, 0x0039B2u);                     /* 0x0039B0 jsr (a1) */
    s_154a1a(m, r, init == 0x00154A1Au);
    r->d[0] = obj;                                  /* 0x0039B2 movem.l (a7)+,d0 */
    r->d[1] = sd1;                                  /* 0x0039BA movem.l (a7)+ */
    r->d[2] = sd2;
    r->a[0] = sa0;
    r->a[1] = sa1;
    r->a[2] = sa2;
    r->a[4] = sa4;
}

/* One staged spawn record: -0x60C6 = D3.w, -0x60C4 = D1.w, -0x60C2 = id, then
 * jsr 0x393C (plus the type initialiser its table dispatch reaches). */
static void stage_record(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint16_t id)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, id);
    push_long(m, r, ret);
    (void)Ea_00393C(m, r);
    s_type_init(m, r);
}

int Ea_15C564(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d1, d2, d3;
    /* 0x15C564 is the fall-through of the 0x15C542 driver block (it only got
     * its own entry because MAME executed a PC there), so the bne.w branches on
     * the CCR the caller left - the Z flag of 0x15C55E's btst.b #6,$10(a0).
     * That CCR is part of the entry register file: r->sr.  A capture that
     * records SR without a PC column (F3_SRCOL=1 without F3_EXITPC) is parsed by
     * tests/test_fn.c into r->pc and leaves r->sr 0, so take the CCR from
     * wherever the runner put it. */
    if ((((r->sr != 0u) ? r->sr : r->pc) & 0x4u) != 0u) {
        /* 0x15C568 subq.w #1,$56(a4) ; moveq #0,d0 ; bra $15c58c */
        wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
        r->d[0] = 0u;
        /* 0x15C58C bne.w $15c622 - D0 = 0, so not taken */
        if ((int16_t)rd16(m, a4 + 0x0056u) > 0)     /* 0x15C590 tst.w ; bgt */
            goto txt_14f2e0;
        /* 0x15C598..0x15C5AA: D3 = w[+46], D1 = w[+4A] - (1 + w[*(A4+8)])*4 */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], rd16(m, r->a[1]));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d2));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        stage_record(m, r, 0x15C5C0u, 0x011Du);     /* 0x15C5B4 */
        stage_record(m, r, 0x15C5D4u, 0x0123u);     /* 0x15C5C8 */
        stage_record(m, r, 0x15C5E8u, 0x0126u);     /* 0x15C5DC */
        stage_record(m, r, 0x15C5FCu, 0x0124u);     /* 0x15C5F0 */
        push_long(m, r, 0x15C602u);                 /* 0x15C5FC jsr $15033c */
        s_15033c(m, r);
        wr32(m, a4 + 0x001Cu, 0x0015C2D4u);         /* 0x15C602 */
        r->a[0] = a4 + 0x0034u;                     /* 0x15C60A lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x15C60E */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x15C612 clr.w $44(a4) */
    } else {
        /* 0x15C570: re-arm at 0x15C7E2; D0 = 1 makes 0x15C58C's bne.w taken. */
        wr32(m, a4 + 0x001Cu, 0x0015C7E2u);         /* 0x15C570 */
        r->a[0] = a4 + 0x0034u;                     /* 0x15C578 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x15C57C */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x15C580 clr.w $44(a4) */
        wr16(m, a4 + 0x0056u, 0u);                  /* 0x15C584 move.w #0,$56(a4) */
        r->d[0] = 1u;                               /* 0x15C58A moveq #1,d0 */
        /* 0x15C622 now carries on at 0x15C622: D3, D1 as in the other arm */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], rd16(m, r->a[1]));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d2));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        stage_record(m, r, 0x15C64Au, 0x011Du);     /* 0x15C63E */
        stage_record(m, r, 0x15C65Eu, 0x0121u);     /* 0x15C652 */
        stage_record(m, r, 0x15C672u, 0x0123u);     /* 0x15C666 */
        stage_record(m, r, 0x15C686u, 0x0120u);     /* 0x15C67A */
        stage_record(m, r, 0x15C69Au, 0x0124u);     /* 0x15C68E */
        stage_record(m, r, 0x15C6AEu, 0x0126u);     /* 0x15C6A2 */
        push_long(m, r, 0x15C6B4u);                 /* 0x15C6AE jsr $15033c */
        s_15033c(m, r);
        return Ea_003AAC(m, r);                     /* 0x15C6B4 jmp $3aac.l */
    }

txt_14f2e0:
    push_long(m, r, 0x15C61Cu);                     /* 0x15C616 jsr $14f2e0 */
    (void)Ea_14F2E0(m, r);
    return Ea_003AAC(m, r);                         /* 0x15C61C jmp $3aac.l */
}
