/* ROM 0x15FA74: re-arm the object in A4 for its next state. When the +0xBC
 * limit has already passed the +0x4A position (D0 > +0x4A, signed) the object
 * is handed to the floating-move step 0x14F78E. Otherwise a pending contact
 * (+0xC6 non-zero) selects the handler pointer +0xC(a4) = 0x15FABE, and a clear
 * +0xC6 selects +0xC(a4) = 0x3A9A plus +0x18(a4) = 0x15FB1A; both set the state
 * word +0x44 = 1 and leave through the tail dispatcher 0x3A9A
 * (`movea.l $10(a4),a0 ; jmp (a0)`), i.e. down the slot chain +0x10
 * (0x3AA0 -> +0x14) -> (0x3AA6 -> +0x18) to the object's step. No return
 * address is pushed for these jumps: the stack still holds ours, so the last
 * routine of the chain pops it.
 *
 *   15FA74  d0 = $bc(a4) ; cmp.w $4a(a4),d0 ; bgt.w 15FAB8
 *   15FA80  tst.l $c6(a4) ; bne.w 15FAA4
 *   15FA88  $c(a4) = $3a9a ; $18(a4) = $15fb1a ; $44(a4) = 1 ; jmp $3a9a.l
 *   15FAA4  $c(a4) = $15fabe ; $44(a4) = 1 ; jmp $3a9a.l
 *   15FAB8  jmp $14f78e.l
 *
 * The steps this object reaches at the end of the chain (0x15FB70, 0x15FB36,
 * 0x15FB1A) hand it to the generic object step 0x3AAC, so they are translated
 * here as static helpers together with the sprite-box refresh 0x1503F8 and the
 * box scan 0x0A66FE/0x0A6854/0x0A6870 they run first. */
#include "ea_auto.h"

/* 0x1503F8: refresh the sprite box words A5-0xAE4..A5-0xADC (+0x40751C) of the
 * object in A4 - two size words from +0x70/+0x72 and +0x74, then the +0x46/+0x4A
 * origin plus +0x52/+0x54 - and clear the flag byte A5-0xAD8, setting bit 2
 * when +0xCC is non-zero. Entered by jsr, so it pops its own return address. */
static void s_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    d0 = (rd16(m, a4 + 0x00ACu) != 0u) ? rd16(m, a4 + 0x0072u)  /* 0x1503F8 tst.w/bne */
                                       : rd16(m, a4 + 0x0070u); /* 0x1503FE */
    wr16(m, a5 - 0x0AE4u, (uint16_t)d0);                     /* 0x150408 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0076u));             /* 0x15040C */
    wr16(m, a5 - 0x0AE2u, (uint16_t)d0);                     /* 0x150410 */
    d0 = rd16(m, a4 + 0x0074u);                              /* 0x150414 */
    wr16(m, a5 - 0x0AE0u, (uint16_t)d0);                     /* 0x150418 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0078u));             /* 0x15041C */
    wr16(m, a5 - 0x0ADEu, (uint16_t)d0);                     /* 0x150420 */
    d0 = rd16(m, a4 + 0x0046u);                              /* 0x150424 */
    d1 = rd16(m, a4 + 0x004Au);                              /* 0x150428 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0052u));             /* 0x15042C */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x0054u));             /* 0x150430 */
    wr16(m, a5 - 0x0ADCu, (uint16_t)d0);                     /* 0x150434 */
    wr16(m, a5 - 0x0AE4u, (uint16_t)(rd16(m, a5 - 0x0AE4u) + d0)); /* 0x150438 */
    wr16(m, a5 - 0x0AE2u, (uint16_t)(rd16(m, a5 - 0x0AE2u) + d0)); /* 0x15043C */
    wr16(m, a5 - 0x0AE0u, (uint16_t)(rd16(m, a5 - 0x0AE0u) + d1)); /* 0x150440 */
    wr16(m, a5 - 0x0ADEu, (uint16_t)(rd16(m, a5 - 0x0ADEu) + d1)); /* 0x150444 */
    wr16(m, a5 - 0x0AD8u, 0u);                               /* 0x150448 */
    if (rd16(m, a4 + 0x00CCu) != 0u)                         /* 0x15044E beq */
        wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u)); /* 0x150456 bset.b #2 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;        /* .w results */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
    r->a[7] += 4u;                                           /* 0x15045C rts */
}

/* 0x0A6870: test one 0x18-byte record in A0 against the box (D0,D1)-(D2,D3).
 * On a hit the +0x10 record byte is set from D5 (plus bit 3 when the A5-0xAD8
 * flag byte has bit 2). Two boxes are tested: +0..+7 first (setting bit 0 in
 * +0x10), then +0x8..+0xF (bit 0 clear). Entered by bsr, pops its own address. */
static void s_a6870(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2], d3 = (uint16_t)r->d[3];
    uint8_t d5 = (uint8_t)r->d[5];
    int hit_a = (int16_t)d0 <= (int16_t)rd16(m, a0 + 0x02u) &&  /* 0x0A6870 bgt */
                (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x06u) &&  /* 0x0A6876 bgt */
                (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x00u) &&  /* 0x0A687C blt */
                (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x04u);    /* 0x0A6880 blt */

    if (!hit_a) {
        int hit_b = (int16_t)d0 <= (int16_t)rd16(m, a0 + 0x0Au) && /* 0x0A68AC bgt */
                    (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x0Eu) && /* 0x0A68B2 bgt */
                    (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x08u) && /* 0x0A68B8 blt */
                    (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x0Cu);   /* 0x0A68BE blt */

        if (!hit_b) {                                        /* 0x0A68E8 rts */
            r->a[7] += 4u;
            return;
        }
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));       /* 0x0A68C4 bset */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x01u));       /* 0x0A68CA bset */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u));      /* 0x0A68D0 bclr */
    } else {
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));       /* 0x0A6886 bset */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x01u));      /* 0x0A688C bclr */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u));      /* 0x0A6892 bclr */
    }
    wr8(m, a0 + 0x10u, d5);                                  /* 0x0A6898/0x0A68D6 move.b d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)                /* 0x0A689C/0x0A68DA btst.b #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A68A4/0x0A68E2 bset #3 */
    r->a[7] += 4u;                                           /* 0x0A68AA/0x0A68E8 rts */
}

/* 0x0A6854: walk the 96 stage records at A5-0x1568 (stride 0x18) and re-test
 * every active one (byte +0x13 non-zero) through 0x0A6870. A0 ends one record
 * past the block, A5-0xC68 = 0x407398. Entered by bsr, pops its own address. */
static void s_a6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                              /* 0x0A6854 lea */
    uint32_t d7 = 0x0000005Fu;                               /* 0x0A6858 moveq #$5f */
    int i;

    for (i = 0; i < 96; i++) {                               /* 0x0A685A..0x0A686A dbra */
        if (rd8(m, a0 + 0x13u) != 0u) {                      /* 0x0A685A tst.b $13(a0) */
            push_long(m, r, 0x0A6862u);                      /* 0x0A6862 bsr.w $0A6870 */
            s_a6870(m, r, a0);
        }
        a0 += 0x18u;                                         /* 0x0A6866 lea $18(a0) */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);
    }
    r->d[7] = d7;                                            /* DBcc ends at -1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                           /* 0x0A686E rts */
}

/* 0x0A66FE: build the sprite flags word D5 from the A5-0xAD8 byte (bit 0 ->
 * 0x10, bit 1 -> 0x40) over the box words 0x1503F8 just wrote and run the
 * 96-record scan 0x0A6854. Bit 0 of that byte also runs 0x0A6ACE, which is not
 * translated (controls never reach it from the paths above). D2-D5/D7 are
 * restored on the way out. Entered by jsr, pops its own return address. */
static int s_a66fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5_in = r->d[5];
    uint32_t d5 = r->d[5] & 0xFFFF0000u;                     /* 0x0A6716 clr.w d5 */
    uint32_t d7 = r->d[7];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x0AE4u); /* 0x0A6702 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x0AE0u); /* 0x0A6706 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a5 - 0x0AE2u); /* 0x0A670A */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a5 - 0x0ADEu); /* 0x0A670E */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a5 - 0x0ADCu); /* 0x0A6712 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)                /* 0x0A6718 btst/beq */
        d5 |= 0x10u;                                         /* 0x0A6720 ori.w #$10 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0u)                /* 0x0A6724 btst/beq */
        d5 |= 0x40u;                                         /* 0x0A672C ori.w #$40 */
    r->d[5] = d5;

    push_long(m, r, 0x0A6734u);                              /* 0x0A6730 bsr.w $0A6854 */
    s_a6854(m, r);

    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)                /* 0x0A6734 btst/beq */
        return -1;                                           /* 0x0A673C bsr $0A6ACE */

    r->d[2] = d2;                                            /* 0x0A6740 movem.l (a7)+ */
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5_in;
    r->d[7] = d7;
    r->a[7] += 4u;                                           /* 0x0A6744 rts */
    return 0;
}

/* 0x15FB8E / 0x15FB54 / 0x15FB1E: the shared tail every step below ends with -
 * point A2 at the A5+0x3794 sprite scratch block, refresh the box (0x1503F8),
 * set bit 1 of the A5-0xAD8 flag byte, queue the record (0x0A66FE) and jump to
 * the generic object step 0x3AAC. */
static int s_tail_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[2] = a5 + 0x3794u;                                  /* 0x15FB8E lea $3794(a5),a2 */
    push_long(m, r, 0x15FB98u);                              /* 0x15FB92 jsr $1503F8 */
    s_1503F8(m, r);
    wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u)); /* 0x15FB98 bset.b #1 */
    push_long(m, r, 0x15FBA4u);                              /* 0x15FB9E jsr $0A66FE */
    if (s_a66fe(m, r) < 0)
        return -1;
    return Ea_003AAC(m, r);                                  /* 0x15FBA4 jmp $3AAC.l */
}

/* 0x15FB70: step of the object state that owns the script word at +0x1C. When
 * the 0x150302 probe reports contact (D0 non-zero) the script +0x1C is reset to
 * 0x15F9B4, the state word +0x20 is pointed at +0x34 and +0x44 is cleared. */
static int s_15FB70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x15FB76u);                              /* 0x15FB70 jsr $150302 */
    if (Ea_150302(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {                                     /* 0x15FB76 beq.w $15FB8E */
        wr32(m, a4 + 0x001Cu, 0x0015F9B4u);                  /* 0x15FB7A */
        r->a[0] = a4 + 0x0034u;                              /* 0x15FB82 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);                      /* 0x15FB86 */
        wr16(m, a4 + 0x0044u, 0u);                           /* 0x15FB8A clr.w */
    }
    return s_tail_step(m, r);
}

/* 0x15FB36: the same step for the neighbouring state, which on contact resets
 * the script word +0x1C to 0x15F956. */
static int s_15FB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x15FB3Cu);                              /* 0x15FB36 jsr $150302 */
    if (Ea_150302(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {                                     /* 0x15FB3C beq.w $15FB54 */
        wr32(m, a4 + 0x001Cu, 0x0015F956u);                  /* 0x15FB40 */
        r->a[0] = a4 + 0x0034u;                              /* 0x15FB48 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);                      /* 0x15FB4C */
        wr16(m, a4 + 0x0044u, 0u);                           /* 0x15FB50 clr.w */
    }
    return s_tail_step(m, r);
}

/* 0x15FB1A: the step 0x15FA74 installs in +0x18 - no probe, straight tail. */
static int s_15FB1A(const f3mem_t *m, f3regs_t *r)
{
    return s_tail_step(m, r);
}

/* 0x003A9A: movea.l $10(a4),a0 ; jmp (a0), continuing through the slot words
 * 0x003AA0 (-> +0x14) and 0x003AA6 (-> +0x18) down to the object's step. Only
 * the entries this object family uses are resolved; anything else stays
 * undecompiled. */
static int s_slot(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t t)
{
    if (t == 0x00003AA0u) {                                  /* 0x003AA0 movea.l $14(a4),a0 */
        t = rd32(m, a4 + 0x0014u);
        r->a[0] = t;
    }
    if (t == 0x00003AA6u) {                                  /* 0x003AA6 movea.l $18(a4),a0 */
        t = rd32(m, a4 + 0x0018u);
        r->a[0] = t;
    }
    switch (t) {                                             /* jmp (a0) */
    case 0x00003AACu: return Ea_003AAC(m, r);                /* generic object step */
    case 0x00003B96u: return Ea_003B96(m, r);                /* 0x003B96 clr.l (a4) ; rts */
    case 0x001550F4u: return Ea_1550F4(m, r);                /* controller hand-off */
    case 0x0015FB70u: return s_15FB70(m, r);
    case 0x0015FB36u: return s_15FB36(m, r);
    case 0x0015FB1Au: return s_15FB1A(m, r);
    default: return -1;
    }
}

int Ea_15FA74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;
    int rc;

    d0 = rd16(m, a4 + 0x00BCu);                              /* 0x15FA74 move.w $bc(a4),d0 */
    r->d[0] = d0;                                            /* a .w move clears the upper word */

    if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x004Au)) {      /* 0x15FA78 cmp.w / 15FA7C bgt.w */
        rc = Ea_14F78E(m, r);                                /* 0x15FAB8 jmp $14F78E.l (tail) */
        if (rc >= 0)
            return rc;
        /* 0x14F78E did all its work and stopped on its own tail jmp 0x3A9A,
         * leaving the +0x10 slot pointer in A0. */
        return s_slot(m, r, a4, r->a[0]);
    }

    if (rd32(m, a4 + 0x00C6u) != 0u) {                       /* 0x15FA80 tst.l / 15FA84 bne.w */
        wr32(m, a4 + 0x000Cu, 0x00015FABEu);                 /* 0x15FAA4 move.l #$15fabe,$c(a4) */
    } else {
        wr32(m, a4 + 0x000Cu, 0x00003A9Au);                  /* 0x15FA88 move.l #$3a9a,$c(a4) */
        wr32(m, a4 + 0x0018u, 0x0015FB1Au);                  /* 0x15FA90 move.l #$15fb1a,$18(a4) */
    }
    wr16(m, a4 + 0x0044u, 1u);                               /* 0x15FA98 / 15FAAC move.w #1,$44(a4) */

    r->a[0] = rd32(m, a4 + 0x0010u);                         /* 0x003A9A movea.l $10(a4),a0 */
    return s_slot(m, r, a4, r->a[0]);
}
