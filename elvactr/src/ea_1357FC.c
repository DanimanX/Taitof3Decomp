/* ROM 0x1357FC: drive the nine music tracks at A5+0x362E (8 bytes each: the
 * note counter word, then the remaining-duration word). A track whose counter
 * is still negative is skipped; otherwise its duration is decremented, and when
 * it reaches zero the sequencer sends sound 0x22 through 0x002F3A, bumps the
 * counter and reloads the duration from the 0x13583E table (a negative entry
 * latches the counter to -1, retiring the track). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at A5-0x7E18.
 * The word at A5-0x7E1C selects the sign of the correction and A5-0x7E1A is
 * the modulation depth. Pops its own return address; D0 is never touched. */
static void h_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);
    int16_t m16 = (int16_t)rd16(m, a5 - 0x7E1Au);
    uint16_t sub = (uint16_t)(d0 - 0x20u);             /* 0x003716/0x003728 subi.w #$20 */
    int32_t s = (int32_t)(int16_t)d0 - 0x20;
    int n = (int)(sub >> 15) & 1;                      /* N of the subi.w result */
    int v = (s < -32768 || s > 32767);                 /* V of the subi.w result */
    int16_t res;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                 /* 0x003710 tst.w ; bne */
        if (n == v) {                                  /* 0x00371A bge -> 0x373C */
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;   /* 0x00371C muls.w */
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);                   /* 0x003720 asr.w #8 */
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16); /* 0x003722 */
        }
    } else {
        if (sub == 0u || n != v) {                     /* 0x00372C ble -> 0x373C */
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;   /* 0x00372E muls.w */
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);                   /* 0x003732 asr.w #8 */
            lo = (int16_t)(uint16_t)(0u - (uint16_t)lo); /* 0x003734 neg.w */
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16); /* 0x003736 */
        }
    }
    /* 0x003740 andi.b #$7f,d0 ; 0x003744 move.b d0,-$7e18(a5) */
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)res & 0x7Fu));
    r->a[7] += 4u;                                     /* 0x00374C rts */
}

/* 0x003024: the same 0x381/0x486 record pair as 0x002F8E (the command byte is
 * masked to 7 bits and never takes the D2 replay), then a third record 0x488
 * carrying (A0)+2. Pops its own return address. */
static void h_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0;

    r->d[0] = 0u;                                      /* 0x003024 moveq #$0,d0 */
    d0 = rd8(m, a0);                                   /* 0x003026 move.b (a0),d0 */
    d0 &= 0x7Fu;                                       /* 0x003028 andi.w #$7f,d0 */
    r->d[0] = wset(r->d[0], (uint16_t)d0);
    wr8(m, a5 - 0x7EACu + d0, rd8(m, a0));             /* 0x003030 move.b (a0),(a2,d0.w) */

    wr16(m, a5 - 0x7E2Cu, 0x0381u);                    /* 0x003038 move.w #$381,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x00303C move.b (a0),(a2)+ */
    push_long(m, r, 0x003042u);                        /* 0x00303E bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                         /* 0x003042 clr.w -$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                         /* 0x003046 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));             /* 0x00304A move.b $1(a0),-$7e19(a5) */
    push_long(m, r, 0x003054u);                        /* 0x003050 bsr.w $3706 */
    h_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);                    /* 0x003058 move.w #$486,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x00305C move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));        /* 0x00305E move.b -$7e18(a5),(a2)+ */
    push_long(m, r, 0x003066u);                        /* 0x003062 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);                    /* 0x00306A move.w #$488,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x00306E move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));             /* 0x003070 move.b $2(a0),(a2)+ */
    push_long(m, r, 0x003078u);                        /* 0x003074 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    r->a[7] += 4u;                                     /* 0x003078 rts */
}

/* 0x00307A: the "note" command. (A0) picks a 8-byte page (index = ((cmd-1)<<3)
 * + (A0)+2), (A0)+1 is the pan source, the word table A5-0x6152 and the byte
 * table A5-0x6171 hold that page's pitch and volume, and the trailing byte at
 * (A0)+6 (0 -> 1) is scaled by 0x3C into the pitch word. Pops its own return
 * address; the two PEA addresses are pushed and popped in ROM order. */
static void h_307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0, ea_word, ea_byte;

    r->d[0] = 0u;                                      /* 0x00307A moveq #$0,d0 */
    d0 = rd8(m, a0);                                   /* 0x00307C move.b (a0),d0 */
    d0 = (uint16_t)(d0 - 1u);                          /* 0x00307E subi.w #$1,d0 */
    d0 = (uint16_t)(d0 << 3);                          /* 0x003082 asl.w #$3,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x003084 */
    r->d[0] = d0;
    /* 0x003088 pea $9eae(a5,d0.w*2) / 0x00308E pea $9e8f(a5,d0.w): both are
     * full-format indexed words, so the d16 is signed. */
    ea_word = a5 + (uint32_t)(int32_t)(int16_t)(uint16_t)0x9EAEu
              + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2);
    ea_byte = a5 + (uint32_t)(int32_t)(int16_t)(uint16_t)0x9E8Fu
              + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    push_long(m, r, ea_word);                          /* 0x003088 */
    push_long(m, r, ea_byte);                          /* 0x00308E */

    /* 0x003094 tst.w / 0x00309A beq.b $30b8 ; 0x00309C move.b / 0x0030A2 beq.b */
    if (rd16(m, ea_word) != 0u) {
        uint16_t vol = rd8(m, ea_byte);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | vol;
        if (vol != 0u) {
            wr16(m, a5 - 0x7E2Cu, 0x058Fu);            /* 0x0030A8 move.w #$58f,(a2)+ */
            wr8(m, a5 - 0x7E2Au, rd8(m, a0));          /* 0x0030AC move.b (a0),(a2)+ */
            wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));     /* 0x0030AE move.b $2(a0),(a2)+ */
            wr8(m, a5 - 0x7E28u, (uint8_t)vol);        /* 0x0030B2 move.b d0,(a2)+ */
            push_long(m, r, 0x0030B8u);                /* 0x0030B4 bsr.w $2e8c */
            (void)Ea_002E8C(m, r);
        }
    }

    wr16(m, a5 - 0x7E2Cu, 0x068Du);                    /* 0x0030BC move.w #$68d,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x0030C0 move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));             /* 0x0030C2 move.b $2(a0),(a2)+ */
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));             /* 0x0030C6 move.b $3(a0),(a2)+ */
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));             /* 0x0030CA move.b $4(a0),(a2)+ */
    push_long(m, r, 0x0030D2u);                        /* 0x0030CE bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                    /* 0x0030D2 move.w #$ffff,-$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                         /* 0x0030D8 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));             /* 0x0030DC move.b $1(a0),-$7e19(a5) */
    push_long(m, r, 0x0030E6u);                        /* 0x0030E2 bsr.w $3706 */
    h_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);                    /* 0x0030EA move.w #$68e,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x0030EE move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));             /* 0x0030F0 move.b $2(a0),(a2)+ */
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));             /* 0x0030F4 move.b $5(a0),(a2)+ */
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));        /* 0x0030F8 move.b -$7e18(a5),(a2)+ */
    push_long(m, r, 0x003100u);                        /* 0x0030FC bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    r->a[2] = rd32(m, r->a[7]);                        /* 0x003100 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));                  /* 0x003102 move.b $5(a0),(a2) */
    r->a[2] = rd32(m, r->a[7]);                        /* 0x003106 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    d0 = rd8(m, a0 + 6u);                              /* 0x003108 moveq #0 / 0x00310A */
    d0 = (uint16_t)(int16_t)(int8_t)d0;                /* 0x00310E ext.w d0 */
    r->d[0] = wset(r->d[0], (uint16_t)d0);
    if ((int16_t)d0 >= 0) {                            /* 0x003110 bmi.b $311a */
        if ((int16_t)d0 == 0)                          /* 0x003112 bne.b $3116 */
            d0 = 1u;                                   /* 0x003114 moveq #$1,d0 */
        d0 = (uint16_t)((int16_t)d0 * 0x3Cu);          /* 0x003116 muls.w #$3c,d0 */
        r->d[0] = wset(r->d[0], (uint16_t)d0);
    }
    wr16(m, r->a[2], (uint16_t)d0);                    /* 0x00311A move.w d0,(a2) */
    r->a[7] += 4u;                                     /* 0x00311C rts */
}

/* 0x002F3A: sound id D0.w (the word arg at SP+4) -> command. Gated by the
 * A5-0x7EB0 byte and the count at ROM 0x8334; the id indexes the A5-0x7EB4
 * record table, the record's first byte is the command, and the 0x2F84 word
 * table maps it to one of the five handlers (0x2F8E, 0x3024, 0x307A, 0x311E,
 * 0x3134 = bare rts). D0-D2/A0-A2 are restored, the 0xC000480 sound index is
 * written back doubled. */
static int h_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t id;
    int ret = 0;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    id = rd16(m, r->a[7] + 0x1Cu);                     /* 0x002F44 move.w $1c(a7),d0 */
    r->d[0] = wset(r->d[0], id);
    if (rd8(m, a5 - 0x7EB0u) == 0u                 /* 0x002F3E tst.b / 0x002F42 bne */
        && (int16_t)id >= 0                        /* 0x002F48 bmi.b */
        && (int16_t)id <= (int16_t)rd16(m, 0x8334u)) { /* 0x002F4A cmp.w d2,d0 / 0x002F52 bgt */
        uint32_t a1 = 0x00C00000u;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A / 0x002F5E */
        uint32_t a0 = rd32(m, a5 - 0x7EB4u);           /* 0x002F60 movea.l -$7eb4(a5),a0 */
        uint16_t target;
        uint32_t cmd;

        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F64 */
        r->a[1] = a1;
        r->d[1] = wset(r->d[1], d1);
        r->a[0] = a0 + 1u;                             /* 0x002F6A move.b (a0)+,d0 */
        cmd = rd8(m, a0);                              /* 0x002F68 moveq #0 / 0x002F6A */
        r->d[0] = cmd;
        target = rd16(m, 0x002F84u
                      + (uint32_t)((int32_t)(int16_t)(uint16_t)cmd * 2)); /* 0x002F6C */
        push_long(m, r, 0x002F78u);                    /* 0x002F74 jsr $2f84(pc,d0.w) */
        switch (0x002F84u + (uint32_t)(int32_t)(int16_t)target) {
        case 0x002F8Eu: (void)Ea_002F8E(m, r); break;   /* path 0x002F94 */
        case 0x003024u: h_3024(m, r); break;
        case 0x00307Au: h_307A(m, r); break;
        case 0x00311Eu: (void)Ea_00311E(m, r); break;   /* the 0x3124 copy loop */
        case 0x003134u: r->a[7] += 4u; break;           /* 0x003134 bare rts */
        default: ret = -1; break;
        }
        /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
        r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]));
        wr16(m, a1 + 0x480u, (uint16_t)r->d[1]);
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                     /* 0x002F82 rts */
    return ret;
}

int Ea_1357FC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a4 = a5 + 0x362Eu;

    r->d[7] = wset(r->d[7], 8u);                   /* 0x135800 move.w #$8,d7 */
    for (;;) {
        uint16_t before, after, dur;
        int n, v;

        if ((int16_t)rd16(m, a4) < 0)              /* 0x135804 tst.w / 0x135806 bmi.w */
            goto next;

        before = rd16(m, a4 + 2u);                 /* 0x13580A subq.w #$1,$2(a4) */
        after = (uint16_t)(before - 1u);
        wr16(m, a4 + 2u, after);
        n = (int)(after >> 15) & 1;
        v = (before == 0x8000u) ? 1 : 0;
        if (after != 0u && n == v)                 /* 0x13580E bgt.w */
            goto next;

        push_word(m, r, 0x0022u);                  /* 0x135812 move.w #$22,-(a7) */
        push_long(m, r, 0x13581Cu);                /* 0x135816 jsr $2f3a.l */
        if (h_2F3A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x13581C addq.l #$2,a7 */

        wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u)); /* 0x13581E addq.w #$1,(a4) */
        r->d[0] = wset(r->d[0], rd16(m, a4));      /* 0x135820 move.w (a4),d0 */
        /* 0x135822 move.w $13583e(pc,d0.w),$2(a4) */
        dur = rd16(m, 0x13583Eu
                   + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2));
        wr16(m, a4 + 2u, dur);
        if ((int16_t)dur < 0)                      /* 0x13582C bpl.w $135834 */
            wr16(m, a4, 0xFFFFu);                  /* 0x135830 move.w #$ffff,(a4) */
next:
        a4 += 8u;                                  /* 0x135834 lea $8(a4),a4 */
        /* 0x135838 dbra d7,$135804 */
        after = (uint16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = wset(r->d[7], after);
        if (after == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                 /* 0x13583C rts */
    return 0;
}
