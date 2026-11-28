/* ROM 0x0008EC: player-1 coin/service panel tick. When the panel is not held
 * in service mode (A5-0x7F33 = 0x4000CD) it needs the "credits enabled" bit
 * (bit 0 of A5-0x7F4C) and a credit count of at most 9, else the ROM prints a
 * message and hangs in the fatal loop at 0x10108. 0x0A98 first pays out one
 * queued service credit, then the two 5-byte panel records (A5-0x7F6A and
 * A5-0x7F66) are fed through 0x09BA: a debounced press counter at record+0,
 * the lamp bit pair at A5-0x7F38 (2 = 1 player start, 3 = 2 player start) and,
 * once the press counter reaches the record's divisor at record+2, a sound
 * (0x00E4 / 0x00E5 cue plus one credit added to A5-0x7F70). */
#include "ea_auto.h"

/* 0x00077C: append the byte pushed at 4(SP) to the 128-byte sound cue ring at
 * A5-0x8000 (0x400000), indexed by A5-0x7F80 (0x400080). The ring is full when
 * the next index equals the read index A5-0x7F7E (0x400082); D0 = 1 when the
 * byte was queued, 0 when it was dropped. */
static void Sub_077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t idx;

    r->a[0] = a5 - 0x8000u;                              /* 0x00077C lea -$8000(a5),a0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F80u));            /* 0x000780 move.w -$7f80(a5),d0 */
    idx = (uint16_t)d0;
    wr8(m, (a5 - 0x8000u) + (uint32_t)(int32_t)(int16_t)idx,
        rd8(m, r->a[7] + 4u));                           /* 0x000784 move.b $4(a7),(a0,d0.w) */
    d0 = set_word(d0, (uint16_t)(idx + 1u));             /* 0x00078A addq.w #1,d0 */
    if ((uint16_t)d0 == 0x0080u)                         /* 0x00078C cmpi.w #$80 */
        d0 = 0u;                                         /* 0x000792 moveq #0,d0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F7Eu)) {         /* 0x000794 cmp.w -$7f7e(a5),d0 */
        d0 = 0u;                                         /* 0x00079A moveq #0,d0 (full) */
    } else {
        wr16(m, a5 - 0x7F80u, (uint16_t)d0);             /* 0x00079E */
        d0 = 1u;                                         /* 0x0007A2 moveq #1,d0 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                       /* 0x0007A4 rts */
}

/* 0x000668: cue 0xE4 then the mute byte 0xFF. */
static void Sub_0668(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                       /* 0x000668 move.b #$e4,-(a7) */
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x000670u);                          /* 0x00066C bsr $77c */
    Sub_077C(m, r);
    r->a[7] += 2u;                                       /* 0x000670 addq.l #2,a7 */
    r->a[7] -= 2u;                                       /* 0x000672 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00067Au);                          /* 0x000676 bsr $77c */
    Sub_077C(m, r);
    r->a[7] += 2u;                                       /* 0x00067A addq.l #2,a7 */
    r->a[7] += 4u;                                       /* 0x00067C rts */
}

/* 0x00067E: cue 0xE5 then the mute byte 0xFF. */
static void Sub_067E(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                       /* 0x00067E move.b #$e5,-(a7) */
    wr8(m, r->a[7], 0xE5u);
    push_long(m, r, 0x000686u);                          /* 0x000682 bsr $77c */
    Sub_077C(m, r);
    r->a[7] += 2u;                                       /* 0x000686 addq.l #2,a7 */
    r->a[7] -= 2u;                                       /* 0x000688 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000690u);                          /* 0x00068C bsr $77c */
    Sub_077C(m, r);
    r->a[7] += 2u;                                       /* 0x000690 addq.l #2,a7 */
    r->a[7] += 4u;                                       /* 0x000692 rts */
}

/* 0x0009F4: advance the debounce counter at (A0) while the start bit (bit D2
 * of D1) is not held and the panel is not in service mode; a counter past 0x1E
 * falls into the fatal path at 0x0A2E. Any other case clears the counter. */
static int Sub_09F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc = 0;

    if (((r->d[1] >> (r->d[2] & 31u)) & 1u) == 0u) {     /* 0x0009F4 btst.l d2,d1 / bne */
        if (rd8(m, a5 - 0x7F33u) == 0u) {                /* 0x0009F8 tst.b -$7f33(a5) */
            uint8_t v = (uint8_t)(rd8(m, r->a[0]) + 1u); /* 0x0009FE addq.b #1,(a0) */

            wr8(m, r->a[0], v);
            if (v > 0x1Eu)                               /* 0x000A00 cmpi.b #$1e / bhi */
                rc = -1;                                 /* 0x000A04 to the 0x0A2E halt */
        } else {
            wr8(m, r->a[0], 0u);                         /* 0x000A08 clr.b (a0) */
        }
    } else {
        wr8(m, r->a[0], 0u);                             /* 0x000A08 clr.b (a0) */
    }
    r->a[7] += 4u;                                       /* 0x000A0A rts */
    return rc;
}

/* 0x0009BA: one panel record. (A0) = debounce counter, 1(A0) = pending credit
 * flag, 2(A0) = hold counter, (A2) = the credit divisor window {count, add},
 * (A4) = the lamp byte. D2 = the lamp bit, D3 = the released-key bits. */
static int Sub_09BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009BEu);                          /* 0x0009BA bsr $9f4 */
    rc = Sub_09F4(m, r);
    if (rc)
        return rc;                                       /* 0x000A04: the ROM never returns */
    if (((r->d[3] >> (r->d[2] & 31u)) & 1u) != 0u) {     /* 0x0009BE btst.l d2,d3 / beq */
        uint32_t a0 = r->a[0], a2 = r->a[2], a4 = r->a[4];
        uint32_t d0 = r->d[0];

        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) + 1u)); /* 0x0009C2 addq.b #1,$1(a0) */
        push_long(m, r, 0x0009CAu);                      /* 0x0009C6 jsr $668 */
        Sub_0668(m, r);
        wr8(m, a5 - 0x7F51u, 1u);                        /* 0x0009CA move.b #$1,-$7f51(a5) */
        wr8(m, a5 - 0x7F52u,                            /* 0x0009D0 addq.b #1,-$7f52(a5) */
            (uint8_t)(rd8(m, a5 - 0x7F52u) + 1u));
        wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u));       /* 0x0009D4 addq.w #1,(a4) */
        d0 = set_word(d0, rd16(m, a2));                  /* 0x0009D6 move.w (a2),d0 */
        if ((uint16_t)d0 == rd16(m, a4)) {               /* 0x0009D8 cmp.w (a4),d0 / bne */
            wr16(m, a4, 0u);                             /* 0x0009DC clr.w (a4) */
            d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x7F70u) + rd16(m, a2 + 2u)));
            if ((int16_t)(uint16_t)d0 > 9)               /* 0x0009E6 cmpi.w #9,d0 / ble */
                d0 = 9u;                                 /* 0x0009EC moveq #9,d0 */
            wr16(m, a5 - 0x7F70u, (uint16_t)d0);         /* 0x0009EE */
        }
        r->d[0] = d0;
    }
    r->a[7] += 4u;                                       /* 0x0009F2 rts */
    return 0;
}

/* 0x000A0C: hold counter at 2(A0). Below 5 the lamp bit D1 of (A4) is set,
 * below 10 it is cleared, at 10 the counter restarts and one pending credit at
 * 1(A0) is consumed. */
static void Sub_0A0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a4 = r->a[4];
    uint32_t d0;
    uint8_t v = (uint8_t)(rd8(m, a0 + 2u) + 1u);

    wr8(m, a0 + 2u, v);                                  /* 0x000A0C addq.b #1,$2(a0) */
    d0 = set_word(r->d[0], v);                           /* 0x000A10 move.b $2(a0),d0 */
    if ((int8_t)(uint8_t)(v - 5u) < 0) {                 /* 0x000A14 subq.b #5 / bge */
        uint8_t n = (uint8_t)(r->d[1] & 7u);
        d0 = set_word(d0, (uint16_t)(uint8_t)(v - 5u));
        wr8(m, a4, (uint8_t)(rd8(m, a4) | (uint8_t)(1u << n))); /* 0x000A18 bset.b d1,(a4) */
    } else if ((int8_t)(uint8_t)(v - 10u) < 0) {         /* 0x000A1C subq.b #5 / bge */
        uint8_t n = (uint8_t)(r->d[1] & 7u);
        d0 = set_word(d0, (uint16_t)(uint8_t)(v - 10u));
        wr8(m, a4, (uint8_t)(rd8(m, a4) & (uint8_t)~(1u << n))); /* 0x000A20 bclr.b d1,(a4) */
    } else {
        d0 = set_word(d0, (uint16_t)(uint8_t)(v - 10u));
        wr8(m, a0 + 2u, 0u);                             /* 0x000A24 clr.b $2(a0) */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u)); /* 0x000A28 subq.b #1,$1(a0) */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                       /* 0x000A2C rts */
}

/* 0x003706: derive the "volume" byte A5-0x7E18 (0x4001E8) from the master
 * volume A5-0x7F2A and the ramp value A5-0x7E1A, ramping down while
 * A5-0x7E1C is non-zero and up otherwise. Saves D0. */
static void Sub_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved = r->d[0];
    uint16_t d0;

    push_long(m, r, saved);                              /* 0x003706 movem.l d0,-(a7) */
    d0 = 0u;                                             /* 0x00370A moveq #0,d0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F2Au));            /* 0x00370C move.w -$7f2a(a5),d0 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                   /* 0x003710 tst.w -$7e1c(a5) */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0020u)); /* 0x003716 subi.w #$20 */
        if ((int16_t)(uint16_t)d0 < 0) {                 /* 0x00371A bge 0x373c */
            int16_t t = (int16_t)((int16_t)(uint16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((uint16_t)(t >> 8) + rd16(m, a5 - 0x7E1Au)));
        } else {
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au));    /* 0x00373C move.w -$7e1a(a5),d0 */
        }
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0020u)); /* 0x003728 subi.w #$20 */
        if ((int16_t)(uint16_t)d0 > 0) {                 /* 0x00372C ble 0x373c */
            int16_t t = (int16_t)((int16_t)(uint16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((uint16_t)(0u - (uint16_t)(t >> 8))
                                         + rd16(m, a5 - 0x7E1Au)));
        } else {
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au));    /* 0x00373C */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu));       /* 0x003740 andi.b #$7f / 0x003744 */
    r->d[0] = saved;                                     /* 0x003748 movem.l (a7)+,d0 */
    r->a[7] += 4u;                                       /* 0x00374C rts */
}

/* One 0x002E8C command block: the block lives at A5-0x7E2C, whose first byte is
 * the total byte count and whose remaining COUNT-1 bytes are the payload; the
 * block is copied into the DPRAM ring at A1+D1 by Ea_002E8C. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                    uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                                   /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* 0x002F3A: queue sound id (the word pushed at 4(SP)) into the DPRAM ring at
 * 0xC00000. The record table pointer at A5-0x7EB4 (0x40014C) gives a record
 * per id; the record's first byte selects one of the five handlers in the word
 * table at 0x2F84 (0x0A voice on, 0xA0 voice on + 0x88, 0xF6 note on, 0x19A raw
 * byte stream, 0x1B0 nothing). The ring index at 0xC00480 holds the byte
 * index doubled; A1 is left at 0xC00000. Returns -1 for a table entry this
 * file does not translate (only reachable with a corrupt record byte). */
static int Sub_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    push_movem(m, r, 0x0707u);                           /* 0x002F3A movem.l d0-d2/a0-a2 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                      /* 0x002F3E tst.b -$7eb0(a5) */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                       /* 0x002F44 move.w $1c(a7),d0 */
    if ((int16_t)id < 0)                                 /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u))     /* 0x002F4A cmp.w $8334.l / bgt */
        goto restore;
    {
        uint32_t a0;
        uint16_t d0;

        r->a[1] = 0x00C00000u;                           /* 0x002F54 lea.l $c00000.l,a1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x00C00480u) >> 1)); /* 0x002F5A/5E */
        a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x002F60 movea.l -$7eb4(a5),a0 */
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F64 (a0,d0.w*4) */
        d0 = (uint16_t)rd8(m, a0);                       /* 0x002F68/6A moveq #0/move.b (a0)+ */
        a0 += 1u;
        r->a[0] = a0;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u);  /* 0x002F6C move.w $2f84(pc,d0.w),d0 */
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                                    /* 0x002F8E: voice on */
        {
            uint8_t b[8];
            uint8_t snd = (uint8_t)rd8(m, a0);

            if ((snd & 0x80u) == 0u) {                   /* 0x002F92 bmi 0x2fd0 */
                wr8(m, a5 - 0x7EACu + (uint32_t)snd, snd); /* 0x002F98 move.b (a0),(a2,d0.w) */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0002FAAu, 3u, b);        /* 0x002FA6 bsr $2e8c */
                wr16(m, a5 - 0x7E1Cu, 0u);               /* 0x002FAA clr.w */
                wr16(m, a5 - 0x7E1Au, 0u);               /* 0x002FAE clr.w */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));   /* 0x002FB2 move.b $1(a0),-$7e19(a5) */
                Sub_3706(m, r);                          /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0002FCEu, 4u, b);        /* 0x002FCA bsr $2e8c */
            } else {                                     /* 0x002FD0: voice off */
                uint8_t v = (uint8_t)(snd & 0x7Fu);

                wr8(m, a5 - 0x7EACu + (uint32_t)v, snd); /* 0x002FD8 move.b (a0),(a2,d0.w) */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0002FE8u, 3u, b);        /* 0x002FE8 */
                wr16(m, a5 - 0x7E1Cu, 0u);               /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);               /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));   /* 0x002FF4 */
                Sub_3706(m, r);                          /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x000300Cu, 4u, b);        /* 0x00300C */
                b[1] = v;                                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x000301Eu, 4u, b);        /* 0x00301E */
            }
            break;
        }
        case 0x00A0u:                                    /* 0x003024: voice on + 0x88 */
        {
            uint8_t b[8];
            uint8_t snd = (uint8_t)rd8(m, a0);
            uint16_t v = (uint16_t)(snd & 0x7Fu);        /* 0x003028 andi.w #$7f,d0 */

            wr8(m, a5 - 0x7EACu + (uint32_t)v, snd);     /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x000303Eu, 3u, b);            /* 0x00303E */
            wr16(m, a5 - 0x7E1Cu, 0u);                   /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);                   /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));       /* 0x00304A */
            Sub_3706(m, r);                              /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x0003062u, 4u, b);            /* 0x003062 */
            b[0] = 0x88u; b[1] = snd;                    /* 0x00306A move.w #$488 */
            b[2] = rd8(m, a0 + 2u);                      /* 0x003070 move.b $2(a0),(a2)+ */
            snd_blk(m, r, 0x0003074u, 4u, b);            /* 0x003074 */
            break;
        }
        case 0x00F6u:                                    /* 0x00307A: note on */
        {
            uint8_t b[8];
            uint16_t d0 = (uint16_t)(uint8_t)(rd8(m, a0) - 1u); /* 0x00307C/7E subi.w #1 */
            uint32_t tbl1, tbl2;

            d0 = (uint16_t)((int16_t)d0 << 3);           /* 0x003082 asl.w #3,d0 */
            d0 = (uint16_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x003084 add.b $2(a0),d0 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2); /* 0x003088 pea */
            tbl1 = a5 - 0x6171u + (uint32_t)((int32_t)(int16_t)d0);     /* 0x00308E pea */
            if (rd16(m, tbl2) != 0u) {                   /* 0x003094 tst.w / beq 0x30b8 */
                uint8_t v = rd8(m, tbl1);                /* 0x00309C move.b (a2),d0 */

                if (v != 0u) {                           /* 0x0030A2 beq 0x30b8 */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x00030B4u, 5u, b);    /* 0x0030B4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x00030CEu, 6u, b);            /* 0x0030CE */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);              /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);                   /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));       /* 0x0030DC */
            Sub_3706(m, r);                              /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x00030FCu, 6u, b);            /* 0x0030FC */
            wr8(m, tbl1, rd8(m, a0 + 5u));               /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t sv = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A/0E ext.w */

                if (sv == 0)                             /* 0x003112 bne / 0x003114 */
                    sv = 1;
                if (sv > 0)                              /* 0x003110 bmi */
                    sv = (int16_t)(sv * 0x003Cu);        /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)sv);             /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                                    /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);           /* 0x003120 move.b (a0)+,d0 */
            uint16_t idx = (uint16_t)r->d[1];

            a0 += 1u;
            while (n != 0u) {                            /* 0x00312E dbra d0,$3124 */
                wr8(m, 0x00C00000u + (uint32_t)(idx & 0x03FFu), rd8(m, a0));
                a0 += 1u;                                /* 0x003124 move.b (a0)+,(a1,d1.w) */
                idx = (uint16_t)((idx + 1u) & 0x03FFu);  /* 0x003128/0x00312A */
                n = (uint16_t)(n - 1u);
            }
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], idx);
            break;
        }
        case 0x01B0u:                                    /* 0x003134: bare rts */
            break;
        default:
            rc = -1;                                     /* table entry not translated */
            break;
        }

        /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1). A1 is not saved,
         * so it leaks to the caller as 0xC00000. */
        d0 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, 0x00C00480u, d0);
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);                     /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                      /* 24 saved + the ret; the arg stays */
    return rc;
}

/* 0x000A98: pay out one queued service credit: A5-0x7F52 counts the credits,
 * A5-0x7F51 is the in-progress latch. While the panel is not in service mode
 * the payout also queues sound 2 through 0x2F3A, around the "already playing"
 * shadow byte at A5-0x7EB0. */
static int Sub_0A98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 - 0x7F52u) == 0u) {                    /* 0x000A98 tst.b -$7f52(a5) */
        r->a[7] += 4u;                                   /* 0x000AD4 rts */
        return 0;
    }
    if (rd8(m, a5 - 0x7F51u) != 0u) {                    /* 0x000A9E tst.b -$7f51(a5) */
        wr8(m, a5 - 0x7F51u,                            /* 0x000AD0 subq.b #1,-$7f51(a5) */
            (uint8_t)(rd8(m, a5 - 0x7F51u) - 1u));
        r->a[7] += 4u;                                   /* 0x000AD4 rts */
        return 0;
    }
    wr8(m, a5 - 0x7F51u, 1u);                            /* 0x000AA4 move.b #$1,-$7f51(a5) */
    wr8(m, a5 - 0x7F52u, (uint8_t)(rd8(m, a5 - 0x7F52u) - 1u)); /* 0x000AAA */
    if (rd8(m, a5 - 0x7F33u) != 0u) {                    /* 0x000AAE tst.b -$7f33(a5) */
        r->a[7] += 4u;                                   /* 0x000ACE rts */
        return 0;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)rd8(m, a5 - 0x7EB0u)); /* 0x000AB4 move.b */
    wr8(m, a5 - 0x7EB0u, 0u);                            /* 0x000AB8 sf.b -$7eb0(a5) */
    push_word(m, r, 0x0002u);                            /* 0x000ABC move.w #$2,-(a7) */
    push_long(m, r, 0x000AC6u);                          /* 0x000AC0 jsr $2f3a.l */
    rc = Sub_2F3A(m, r);
    r->a[7] += 2u;                                       /* 0x000AC6 lea.l $2(a7),a7 */
    wr8(m, a5 - 0x7EB0u, (uint8_t)(r->d[0] & 0xFFu));    /* 0x000ACA move.b d0,-$7eb0(a5) */
    r->a[7] += 4u;                                       /* 0x000ACE rts */
    return rc;
}

int Ea_0008EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 - 0x7F33u) == 0u) {                    /* 0x0008EC tst.b -$7f33(a5) / bne */
        if ((rd8(m, a5 - 0x7F4Cu) & 0x01u) == 0u) {      /* 0x0008F2 btst.b #0,-$7f4c(a5) */
            return -1;                                   /* 0x0008F8 beq.w 0x0A44: fatal */
        }
        if ((uint16_t)rd16(m, a5 - 0x7F70u) > 9u)        /* 0x0008FC cmpi.w #9 / bhi.w */
            return -1;                                   /* 0x000902 bhi.w 0x0A2E: fatal */
    }
    push_long(m, r, 0x00090Au);                          /* 0x000906 bsr.w $a98 */
    rc = Sub_0A98(m, r);
    if (rc)
        return rc;

    r->d[1] = set_word(r->d[1], (uint16_t)rd8(m, a5 - 0x7F4Cu)); /* 0x00090A move.b */
    r->d[3] = set_word(r->d[3], (uint16_t)rd8(m, a5 - 0x7F49u)); /* 0x00090E move.b */
    r->d[2] = 4u;                                        /* 0x000912 moveq #$4,d2 */
    r->a[0] = a5 - 0x7F6Au;                              /* 0x000914 lea -$7f6a(a5),a0 */
    r->a[2] = a5 - 0x7F5Cu;                              /* 0x000918 lea -$7f5c(a5),a2 */
    r->a[4] = a5 - 0x7F6Eu;                              /* 0x00091C lea -$7f6e(a5),a4 */
    push_long(m, r, 0x000924u);                          /* 0x000920 bsr.w $9ba */
    rc = Sub_09BA(m, r);
    if (rc)
        return rc;

    r->d[2] = 5u;                                        /* 0x000924 moveq #$5,d2 */
    r->a[0] = a5 - 0x7F66u;                              /* 0x000926 lea -$7f66(a5),a0 */
    r->a[2] = a5 - 0x7F58u;                              /* 0x00092A lea -$7f58(a5),a2 */
    r->a[4] = rd32(m, a5 - 0x7F62u);                     /* 0x00092E movea.l -$7f62(a5),a4 */
    push_long(m, r, 0x000936u);                          /* 0x000932 bsr.w $9ba */
    rc = Sub_09BA(m, r);
    if (rc)
        return rc;

    if ((r->d[3] & 0x0002u) != 0u) {                     /* 0x000936 btst.b #1,d3 / beq */
        if ((uint16_t)rd16(m, a5 - 0x7F70u) < 9u) {      /* 0x00093C cmpi.w #9 / bcc */
            wr16(m, a5 - 0x7F70u,                        /* 0x000944 addq.w #1,-$7f70(a5) */
                 (uint16_t)(rd16(m, a5 - 0x7F70u) + 1u));
            wr16(m, a5 - 0x7F54u,                        /* 0x000948 addq.w #1,-$7f54(a5) */
                 (uint16_t)(rd16(m, a5 - 0x7F54u) + 1u));
            wr8(m, a5 - 0x7F51u, 1u);                    /* 0x00094C move.b #$1,-$7f51(a5) */
            wr8(m, a5 - 0x7F52u,                         /* 0x000952 addq.b #1,-$7f52(a5) */
                (uint8_t)(rd8(m, a5 - 0x7F52u) + 1u));
            push_long(m, r, 0x00095Au);                  /* 0x000956 jsr $67e.w */
            Sub_067E(m, r);
        }
    }

    if (rd8(m, a5 - 0x7F33u) == 0u) {                    /* 0x00095A tst.b / bne.w $98e */
        r->a[0] = a5 - 0x7F6Au;                          /* 0x000962 lea -$7f6a(a5),a0 */
        if (rd8(m, r->a[0] + 1u) != 0u) {                /* 0x000966 tst.b $1(a0) / beq */
            r->a[4] = a5 - 0x7F38u;                      /* 0x00096C lea -$7f38(a5),a4 */
            r->d[1] = 2u;                                /* 0x000970 moveq #$2,d1 */
            push_long(m, r, 0x000976u);                  /* 0x000972 bsr.w $a0c */
            Sub_0A0C(m, r);
        }
        r->a[0] = a5 - 0x7F66u;                          /* 0x000976 lea -$7f66(a5),a0 */
        if (rd8(m, r->a[0] + 1u) != 0u) {                /* 0x00097A tst.b $1(a0) / beq */
            r->a[0] = a5 - 0x7F66u;                      /* 0x000980 lea -$7f66(a5),a0 */
            r->a[4] = a5 - 0x7F38u;                      /* 0x000984 lea -$7f38(a5),a4 */
            r->d[1] = 3u;                                /* 0x000988 moveq #$3,d1 */
            push_long(m, r, 0x00098Eu);                  /* 0x00098A bsr.w $a0c */
            Sub_0A0C(m, r);
        }
    }

    if (rd8(m, a5 - 0x7F33u) == 0u) {                    /* 0x00098E tst.b / bne.w $9b8 */
        if ((uint16_t)rd16(m, a5 - 0x7F70u) < 9u) {      /* 0x000996 cmpi.w #9 / bcs */
            wr8(m, a5 - 0x7F38u,                         /* 0x0009AC bset.b #0,-$7f38(a5) */
                (uint8_t)(rd8(m, a5 - 0x7F38u) | 0x01u));
            wr8(m, a5 - 0x7F38u,                         /* 0x0009B2 bset.b #1,-$7f38(a5) */
                (uint8_t)(rd8(m, a5 - 0x7F38u) | 0x02u));
        } else {
            wr8(m, a5 - 0x7F38u,                         /* 0x00099E bclr.b #0,-$7f38(a5) */
                (uint8_t)(rd8(m, a5 - 0x7F38u) & 0xFEu));
            wr8(m, a5 - 0x7F38u,                         /* 0x0009A4 bclr.b #1,-$7f38(a5) */
                (uint8_t)(rd8(m, a5 - 0x7F38u) & 0xFDu));
        }
    }
    r->a[7] += 4u;                                       /* 0x0009B8 rts */
    return 0;
}
