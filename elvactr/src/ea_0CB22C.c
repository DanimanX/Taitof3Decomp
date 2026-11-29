/* ROM 0x0CB22C: the room's per-frame bonus/effect driver. It steps the
 * A5+0x1C4A frame counter, converts it through the word table at 0x1B54 into
 * the A5+0x1C5C rotation word, and then runs the whole chain of stage-3
 * handlers: the banner script (0xCB3DC), the rotation/spark emitters
 * (0xCB7BC, 0xCB7E2), the sound/voice triggers (0xCB354), the bonus panel
 * (0xCB52C), the two counters (0xCB6A4), the toast emitters (0xCB4C6) and the
 * two falling-object actors (0xCD188).
 *
 *   0CB22C  w(A5+0x1C4A) += 1 ; D0 = long(0x1B54 + sxt(w)*4) ;
 *           long(A5+0x1C5C) = ((D0 + 0x10000) >> 5) * 0x8F, high word
 *   0CB254  bsr 0xCB3DC, 0xCB7BC, 0xCB354, 0xCB52C, 0xCB6A4, 0xCB7E2,
 *           0xCB4C6, 0xCB27A, 0xCD188
 */
#include "ea_auto.h"

static void s_CB27A(const f3mem_t *m, f3regs_t *r);
static void s_CB354(const f3mem_t *m, f3regs_t *r);
static void s_CB3DC(const f3mem_t *m, f3regs_t *r);
static void s_CB4C6(const f3mem_t *m, f3regs_t *r);
static void s_CB6A4(const f3mem_t *m, f3regs_t *r);
static void s_CB7BC(const f3mem_t *m, f3regs_t *r);
static void s_CB7E2(const f3mem_t *m, f3regs_t *r);
static void s_CD188(const f3mem_t *m, f3regs_t *r);
static int s_2F3A(const f3mem_t *m, f3regs_t *r);
static void s_32CA(const f3mem_t *m, f3regs_t *r);
static void s_3136(const f3mem_t *m, f3regs_t *r);
static int s_C76EA(const f3mem_t *m, f3regs_t *r);

/* ---- sound helpers copied from the verified rom 0x0008EC translation ----- */

/* 0x003706: derive the "volume" byte A5-0x7E18 (0x4001E8) from the master
 * volume A5-0x7F2A and the ramp value A5-0x7E1A, ramping down while
 * A5-0x7E1C is non-zero and up otherwise. Saves D0. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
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
static int s_2F3A(const f3mem_t *m, f3regs_t *r)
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
                s_3706(m, r);                          /* 0x002FB8 bsr $3706 */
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
                s_3706(m, r);                          /* 0x002FFA */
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
            s_3706(m, r);                              /* 0x003050 */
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
            s_3706(m, r);                              /* 0x0030E2 */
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

/* ---- stage-3 helpers ----------------------------------------------------- */

/* ROM 0x00380C: the object record for the id pushed at 4(SP): entries of the
 * long table at 0x7BC0 below the count at 0x8334, +1 into the record; 0 when
 * the id is out of range. D0 is preserved. */
static void s_380C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a0, d0;

    /* 0x00380C move.l d0,-(a7) ; 0x00380E lea.l $7bc0.l,a0 ;
     * 0x003814 move.w $8(a7),d0 ; 0x003818 subq.w #$1,d0 ;
     * 0x00381A cmp.w $8334.l,d0 ; 0x003820 bcc.b $382a */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[0]);
    a0 = 0x00007BC0u;
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, sp + 0x04u) - 1u);
    if ((uint16_t)d0 < rd16(m, 0x00008334u)) {
        /* 0x003822 movea.l (a0,d0.w*4),a0 ; 0x003826 addq.w #$1,a0 */
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)) + 1u;
        r->a[0] = a0;
    } else {
        /* 0x00382A movea.l #$0,a0 */
        r->a[0] = 0u;
    }
    /* 0x003830 move.l (a7)+,d0 ; 0x003832 rts: D0 is the saved value, not the
     * index. */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
}

/* ROM 0x0032CA: queue a 0x789 voice command for the id pushed at 0x18(SP) with
 * the two byte arguments at 0x1D(SP)/0x1F(SP) replaced by the record's own
 * +1 byte, around the two 0x3706 pitch computations. */
static void s_32CA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, a0, a1, a2;
    uint16_t v;

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->a[0]);
    wr32(m, r->a[7] + 0x0Cu, r->a[1]);
    wr32(m, r->a[7] + 0x10u, r->a[2]);

    /* 0x0032CE move.w $18(a7),d0 ; 0x0032D2 movea.l -$7eb4(a5),a0 ;
     * 0x0032D6 movea.l (a0,d0.w*4),a0 ; 0x0032DA adda.w #$1,a0 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, sp + 0x04u);
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)) + 1u;
    r->a[0] = a0;

    /* 0x0032DE moveq #$0,d0 ; 0x0032E0 move.b (a0),d0 ;
     * 0x0032E2 andi.w #$7f,d0 ; 0x0032E6 lea.l -$7eac(a5),a1 ;
     * 0x0032EA tst.b (a1,d0.w) ; 0x0032EE beq.b $3368 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd8(m, a0) & 0x7Fu);
    r->d[0] = d0;
    a1 = a5 - 0x7EACu;
    if (rd8(m, a1 + (uint32_t)(int16_t)(uint16_t)d0) == 0u)
        goto restore;

    /* 0x0032F0 lea.l $c00000.l,a1 ; 0x0032F6 move.w $480(a1),d1 ;
     * 0x0032FA lsr.w #$1,d1 */
    a1 = 0x00C00000u;
    r->a[1] = a1;
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = d1;

    /* 0x0032FC tst.b $1d(a7) ; 0x003300 bpl.b $3308 ;
     * 0x003302 move.b $1(a0),$1d(a7) */
    if ((int8_t)rd8(m, sp + 0x09u) < 0)
        wr8(m, sp + 0x09u, rd8(m, a0 + 1u));
    /* 0x003308 tst.b $1f(a7) ; 0x00330C bpl.b $3314 ;
     * 0x00330E move.b $1(a0),$1f(a7) */
    if ((int8_t)rd8(m, sp + 0x0Bu) < 0)
        wr8(m, sp + 0x0Bu, rd8(m, a0 + 1u));

    /* 0x003314 clr.w -$7e1c(a5) ; 0x003318 clr.w -$7e1a(a5) ;
     * 0x00331C move.b $1d(a7),-$7e19(a5) ; 0x003322 bsr.w $3706 ;
     * 0x003326 move.b -$7e18(a5),$1d(a7) */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 0x09u));
    push_long(m, r, 0x0003326u);
    s_3706(m, r);
    wr8(m, sp + 0x09u, rd8(m, a5 - 0x7E18u));

    /* 0x00332C clr.w -$7e1c(a5) ; 0x003330 clr.w -$7e1a(a5) ;
     * 0x003334 move.b $1f(a7),-$7e19(a5) ; 0x00333A bsr.w $3706 ;
     * 0x00333E move.b -$7e18(a5),$1f(a7) */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 0x0Bu));
    push_long(m, r, 0x000333Eu);
    s_3706(m, r);
    wr8(m, sp + 0x0Bu, rd8(m, a5 - 0x7E18u));

    /* 0x003344 lea.l -$7e2c(a5),a2 ; 0x003348 move.w #$789,(a2)+ ;
     * 0x00334C move.b (a0),(a2)+ ; 0x00334E move.b $1d(a7),(a2)+ ;
     * 0x003352 move.b $1f(a7),(a2)+ ; 0x003356 move.b $1b(a7),(a2)+ ;
     * 0x00335A move.b #$0,(a2)+ ; 0x00335E bsr.w $2e8c */
    a2 = a5 - 0x7E2Cu;
    r->a[2] = a2;
    wr16(m, a2, 0x0789u);
    wr8(m, a2 + 2u, rd8(m, a0));
    wr8(m, a2 + 3u, rd8(m, sp + 0x09u));
    wr8(m, a2 + 4u, rd8(m, sp + 0x0Bu));
    wr8(m, a2 + 5u, rd8(m, sp + 0x07u));
    wr8(m, a2 + 6u, 0u);
    push_long(m, r, 0x0003362u);
    Ea_002E8C(m, r);

    /* 0x003362 add.w d1,d1 ; 0x003364 move.w d1,$480(a1) */
    v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | v;
    wr16(m, a1 + 0x480u, v);

restore:
    /* 0x003368 movem.l (a7)+,d0-d1/a0-a2 ; 0x00336C rts */
    r->d[0] = rd32(m, r->a[7] + 0x00u);
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->a[0] = rd32(m, r->a[7] + 0x08u);
    r->a[1] = rd32(m, r->a[7] + 0x0Cu);
    r->a[2] = rd32(m, r->a[7] + 0x10u);
    r->a[7] = sp + 4u;
}

/* 0x3178/0x31B0/0x31EC of the 0x3136 dispatch. */
static void s_3178(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = r->a[0];
    uint32_t d0, a2;
    uint8_t d2;

    /* 0x003178 moveq #$0,d0 ; 0x00317A move.b (a0),d0 ;
     * 0x00317C andi.b #$7f,d0 ; 0x003180 lea.l -$7eac(a5),a2 ;
     * 0x003184 move.b (a2,d0.w),d2 ; 0x003188 beq.b $31ae */
    d0 = rd8(m, a0) & 0x7Fu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a2 = a5 - 0x7EACu;
    r->a[2] = a2;
    d2 = rd8(m, a2 + d0);
    if (d2 == 0u)
        return;
    /* 0x00318A clr.b (a2,d0.w) ; 0x00318E lea.l -$7e2c(a5),a2 ;
     * 0x003192 move.w #$486,(a2)+ ; 0x003196 move.b d2,(a2)+ ;
     * 0x003198 move.b #$0,(a2)+ ; 0x00319C bsr.w $2e8c */
    wr8(m, a2 + d0, 0u);
    a2 = a5 - 0x7E2Cu;
    r->a[2] = a2;
    wr16(m, a2, 0x0486u);
    wr8(m, a2 + 2u, d2);
    wr8(m, a2 + 3u, 0u);
    push_long(m, r, 0x00031A0u);
    Ea_002E8C(m, r);
    /* 0x0031A0 lea.l -$7e2c(a5),a2 ; 0x0031A4 move.w #$382,(a2)+ ;
     * 0x0031A8 move.b d2,(a2)+ ; 0x0031AA bsr.w $2e8c */
    a2 = a5 - 0x7E2Cu;
    r->a[2] = a2;
    wr16(m, a2, 0x0382u);
    wr8(m, a2 + 2u, d2);
    push_long(m, r, 0x00031AEu);
    Ea_002E8C(m, r);
    /* 0x0031AE rts */
}

static void s_31B0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = r->a[0];
    uint32_t d0, a2, a3;
    uint8_t v;

    /* 0x0031B0 moveq #$0,d0 ; 0x0031B2 move.b (a0),d0 ;
     * 0x0031B4 subi.w #$1,d0 ; 0x0031B8 asl.w #$3,d0 ;
     * 0x0031BA add.b $2(a0),d0 ; 0x0031BE lea.l $9eae(a5,d0.w*2),a3 ;
     * 0x0031C4 tst.w (a3) ; 0x0031C6 beq.b $31ea */
    d0 = (uint16_t)(rd8(m, a0) - 1u);
    d0 = (uint16_t)(d0 << 3);
    d0 = (d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a3 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2);
    r->a[3] = a3;
    if (rd16(m, a3) == 0u)
        return;
    /* 0x0031C8 lea.l $9e8f(a5,d0.w),a2 ; 0x0031CE move.b (a2),d0 ;
     * 0x0031D0 beq.b $31ea */
    a2 = a5 - 0x6171u + (uint32_t)(int16_t)(uint16_t)d0;
    r->a[2] = a2;
    v = rd8(m, a2);
    d0 = (d0 & 0xFFFFFF00u) | v;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;
    if (v == 0u)
        return;
    /* 0x0031D2 clr.w (a3) ; 0x0031D4 clr.b (a2) ; 0x0031D6 lea.l -$7e2c(a5),a2 ;
     * 0x0031DA move.w #$58f,(a2)+ ; 0x0031DE move.b (a0),(a2)+ ;
     * 0x0031E0 move.b $2(a0),(a2)+ ; 0x0031E4 move.b d0,(a2)+ ;
     * 0x0031E6 bsr.w $2e8c */
    wr16(m, a3, 0u);
    wr8(m, a2, 0u);
    a2 = a5 - 0x7E2Cu;
    r->a[2] = a2;
    wr16(m, a2, 0x058Fu);
    wr8(m, a2 + 2u, rd8(m, a0));
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));
    wr8(m, a2 + 4u, v);
    push_long(m, r, 0x00031EAu);
    Ea_002E8C(m, r);
    /* 0x0031EA rts */
}

/* ROM 0x003136: run the handler selected by the record byte of the id pushed at
 * 4(SP) (word table at 0x316E: 0x3178 x2, 0x31B0, 0x31EC x2). */
static void s_3136(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, a0, a1;
    uint16_t off, v;

    /* 0x003136 movem.l d0-d2/a0-a3,-(a7) */
    r->a[7] = sp - 28u;
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->a[0]);
    wr32(m, r->a[7] + 0x10u, r->a[1]);
    wr32(m, r->a[7] + 0x14u, r->a[2]);
    wr32(m, r->a[7] + 0x18u, r->a[3]);

    /* 0x00313A move.w $20(a7),d0 ; 0x00313E lea.l $c00000.l,a1 ;
     * 0x003144 move.w $480(a1),d1 ; 0x003148 lsr.w #$1,d1 ;
     * 0x00314A movea.l -$7eb4(a5),a0 ; 0x00314E movea.l (a0,d0.w*4),a0 ;
     * 0x003152 moveq #$0,d0 ; 0x003154 move.b (a0)+,d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, sp + 0x04u);
    a1 = 0x00C00000u;
    r->a[1] = a1;
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = d1;
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    d0 = (d0 & 0xFFFF0000u) | rd8(m, a0);
    a0 += 1u;
    r->a[0] = a0;
    r->d[0] = d0;

    /* 0x003156 move.w $316e(pc,d0.w),d0 ; 0x00315E jsr $316e(pc,d0.w) */
    off = rd16(m, 0x0000316Eu + (uint32_t)(uint16_t)d0 * 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | off;
    r->a[0] = a0;
    r->d[1] = d1;
    switch (off) {
    case 0x000Au:                                    /* 0x003178 */
        s_3178(m, r);
        break;
    case 0x0042u:                                    /* 0x0031B0 */
        s_31B0(m, r);
        break;
    default:                                         /* 0x0031EC: bare rts */
        break;
    }

    /* 0x003162 add.w d1,d1 ; 0x003164 move.w d1,$480(a1) ;
     * 0x003168 movem.l (a7)+,d0-d2/a0-a3 ; 0x00316C rts */
    v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
    wr16(m, 0x00C00480u, v);
    r->d[0] = rd32(m, r->a[7] + 0x00u);
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->a[0] = rd32(m, r->a[7] + 0x0Cu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[2] = rd32(m, r->a[7] + 0x14u);
    r->a[3] = rd32(m, r->a[7] + 0x18u);
    r->a[7] = sp + 4u;
}

/* ROM 0x0C76EA: claim the next free word of the A5+0x1B1C ring (16 probes) and
 * link it at A5+0x1ADC + w(A5+0x1CAE)*4; D0 is the caller's, A0 the slot. */
static int s_C76EA(const f3mem_t *m, f3regs_t *r)
{
    /* Returns 1 when a slot was claimed: 0x0C7724's move.l leaves Z clear and
     * the caller's beq.b then falls through. The failure path's moveq #$0,d0
     * sets Z and jumps over the store. */
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, a0, a1;

    /* 0x0C76EA movem.l d0-d1/a1,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->a[1]);

    /* 0x0C76EE moveq #$f,d0 ; 0x0C76F0 lea.l $1b1c(a5),a0 ;
     * 0x0C76F4 move.w $1cac(a5),d1 */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x000Fu;
    a0 = a5 + 0x1B1Cu;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x1CACu);

    for (;;) {
        /* 0x0C76F8 addq.w #$4,d1 ; 0x0C76FA andi.w #$3c,d1 ;
         * 0x0C76FE tst.w (a0,d1.w) ; 0x0C7702 beq.b $c7710 ;
         * 0x0C7704 dbra d0,$c76f8 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 4u);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x003Cu);
        if (rd16(m, a0 + (uint32_t)(int16_t)(uint16_t)d1) == 0u)
            break;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
        if ((int16_t)(uint16_t)d0 < 0) {
            /* 0x0C7708 movem.l (a7)+,d0-d1/a1 ; 0x0C770C moveq #$0,d0 */
            r->d[0] = rd32(m, r->a[7] + 0x00u);
            r->d[1] = rd32(m, r->a[7] + 0x04u);
            r->a[1] = rd32(m, r->a[7] + 0x08u);
            r->a[7] += 12u;
            r->d[0] = 0u;
            r->a[7] = sp + 4u;
            return 0;                                /* moveq #$0: Z set */
        }
    }

    /* 0x0C7710 move.w d1,$1cac(a5) ; 0x0C7714 lea.l (a0,d1.w),a0 ;
     * 0x0C7718 addq.w #$1,$1cae(a5) ; 0x0C771C move.w $1cae(a5),d0 ;
     * 0x0C7720 lea.l $1adc(a5),a1 ; 0x0C7724 move.l a0,(a1,d0.w*4) */
    wr16(m, a5 + 0x1CACu, (uint16_t)d1);
    a0 += (uint32_t)(int16_t)(uint16_t)d1;
    r->a[0] = a0;
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u));
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1CAEu);
    a1 = a5 + 0x1ADCu;
    wr32(m, a1 + (uint32_t)(int16_t)(uint16_t)d0 * 4u, a0);

    /* 0x0C7728 movem.l (a7)+,d0-d1/a1 ; 0x0C772C rts */
    r->d[0] = rd32(m, r->a[7] + 0x00u);
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->a[1] = rd32(m, r->a[7] + 0x08u);
    r->a[7] = sp + 4u;
    return 1;                                        /* move.l a0: Z clear */
}

/* ROM 0x0CB27A: two "bonus" toast triggers. Past w(A5+0x1BAC) 0x798 (or 0xA40
 * once the A5+0x1C02 counter reaches 7) it latches an A5+0x1C65 bit, queues
 * the record's sound through 0x32CA (or the plain 0x342E/0x2F3A pair) and
 * writes the id/0xFF4C pair into a ring slot. */
static void s_CB27A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d7, a0;

    /* 0x0CB27A tst.b $1c65(a5) ; 0x0CB27E bmi.w $cb308 */
    if ((int8_t)rd8(m, a5 + 0x1C65u) < 0)
        goto second;
    /* 0x0CB282 cmpi.w #$798,$1bac(a5) ; 0x0CB288 blt.b $cb308 */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < (int16_t)0x0798)
        goto second;
    /* 0x0CB28A bset.b #$7,$1c65(a5) */
    wr8(m, a5 + 0x1C65u, (uint8_t)(rd8(m, a5 + 0x1C65u) | 0x80u));

    /* 0x0CB290 tst.w $1c38(a5) ; 0x0CB294 bne.b $cb2d0 */
    if (rd16(m, a5 + 0x1C38u) == 0u) {
        /* 0x0CB296 move.w #$1d4,-(a7) ; 0x0CB29A jsr $380c.l ;
         * 0x0CB2A0 addq.w #$2,a7 ; 0x0CB2A2 move.b $1(a0),d7 ;
         * 0x0CB2A6 ext.w d7 */
        push_word(m, r, 0x01D4u);
        push_long(m, r, 0x000CB2A0u);
        s_380C(m, r);
        a0 = r->a[0];
        d7 = (r->d[7] & 0xFFFF0000u) |
             (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u);
        r->d[7] = d7;
        /* 0x0CB2A8 move.w #$0,-(a7) ; 0x0CB2AC move.w d7,-(a7) ;
         * 0x0CB2AE move.w #$35,-(a7) ; 0x0CB2B2 move.w #$1d4,-(a7) ;
         * 0x0CB2B6 jsr $32ca.l ; 0x0CB2BC addq.l #$8,a7 */
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, 0x0035u);
        push_word(m, r, 0x01D4u);
        push_long(m, r, 0x000CB2BCu);
        s_32CA(m, r);
        /* 0x0CB2BE bsr.w $c76ea ; 0x0CB2C2 beq.b $cb2ce */
        push_long(m, r, 0x000CB2C2u);
        if (s_C76EA(m, r)) {
            /* 0x0CB2C4 move.w #$1d4,$2(a0) ; 0x0CB2CA move.w #$ff4c,(a0) */
            wr16(m, r->a[0] + 2u, 0x01D4u);
            wr16(m, r->a[0], 0xFF4Cu);
        }
        goto second;
    }

    /* 0x0CB2D0 move.w #$1c1,-(a7) ; 0x0CB2D4 jsr $380c.l ;
     * 0x0CB2DA addq.w #$2,a7 ; 0x0CB2DC move.b $1(a0),d7 ;
     * 0x0CB2E0 ext.w d7 */
    push_word(m, r, 0x01C1u);
    push_long(m, r, 0x000CB2DAu);
    s_380C(m, r);
    a0 = r->a[0];
    d7 = (r->d[7] & 0xFFFF0000u) |
         (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u);
    r->d[7] = d7;
    /* 0x0CB2E2 move.w #$0,-(a7) ; 0x0CB2E6 move.w d7,-(a7) ;
     * 0x0CB2E8 move.w #$35,-(a7) ; 0x0CB2EC move.w #$1c1,-(a7) ;
     * 0x0CB2F0 jsr $32ca.l ; 0x0CB2F6 addq.l #$8,a7 */
    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, 0x0035u);
    push_word(m, r, 0x01C1u);
    push_long(m, r, 0x000CB2F6u);
    s_32CA(m, r);
    /* 0x0CB2F8 bsr.w $c76ea ; 0x0CB2FC beq.b $cb308 */
    push_long(m, r, 0x000CB2FCu);
    if (s_C76EA(m, r)) {
        /* 0x0CB2FE move.w #$1c1,$2(a0) ; 0x0CB304 move.w #$ff4c,(a0) */
        wr16(m, r->a[0] + 2u, 0x01C1u);
        wr16(m, r->a[0], 0xFF4Cu);
    }

second:
    /* 0x0CB308 btst.b #$6,$1c65(a5) ; 0x0CB30E bne.b $cb352 */
    if ((rd8(m, a5 + 0x1C65u) & 0x40u) != 0u)
        goto done;
    /* 0x0CB310 cmpi.w #$a40,$1bac(a5) ; 0x0CB316 blt.b $cb352 ;
     * 0x0CB318 cmpi.w #$7,$1c02(a5) ; 0x0CB31E blt.b $cb352 */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < (int16_t)0x0A40)
        goto done;
    if ((int16_t)rd16(m, a5 + 0x1C02u) < (int16_t)7)
        goto done;
    /* 0x0CB320 bset.b #$6,$1c65(a5) ; 0x0CB326 move.w #$1d7,-(a7) ;
     * 0x0CB32A jsr $380c.l ; 0x0CB330 addq.w #$2,a7 ;
     * 0x0CB332 move.b $1(a0),d7 ; 0x0CB336 ext.w d7 */
    wr8(m, a5 + 0x1C65u, (uint8_t)(rd8(m, a5 + 0x1C65u) | 0x40u));
    push_word(m, r, 0x01D7u);
    push_long(m, r, 0x000CB330u);
    s_380C(m, r);
    a0 = r->a[0];
    d7 = (r->d[7] & 0xFFFF0000u) |
         (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u);
    r->d[7] = d7;
    /* 0x0CB338 move.w d7,-(a7) ; 0x0CB33A move.w #$1d7,-(a7) ;
     * 0x0CB33E jsr $342e.l ; 0x0CB344 addq.l #$4,a7 */
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, 0x01D7u);
    push_long(m, r, 0x000CB344u);
    Ea_00342E(m, r);
    /* 0x0CB346 move.w #$1d7,-(a7) ; 0x0CB34A jsr $2f3a.l ;
     * 0x0CB350 addq.l #$2,a7 */
    push_word(m, r, 0x01D7u);
    push_long(m, r, 0x000CB350u);
    s_2F3A(m, r);
    r->a[7] += 2u;

done:
    /* 0x0CB352 rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x0CB354: the wall-hit sound/dust triggers for the object at A5-0x842
 * (id 0x71): while the A5+0x1C2E counter is past 0x817 it re-queues 0x342E when
 * its value changes, and plays/stops sound 0x71 through 0x2F3A / 0x3136. */
static void s_CB354(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0, d2;

    /* 0x0CB354 btst.b #$6,$1c65(a5) ; 0x0CB35A bne.b $cb3b4 */
    if ((rd8(m, a5 + 0x1C65u) & 0x40u) == 0u) {
        /* 0x0CB35C cmpi.w #$817,$1c2e(a5) ; 0x0CB362 ble.b $cb386 */
        if ((int16_t)rd16(m, a5 + 0x1C2Eu) > (int16_t)0x0817) {
            /* 0x0CB364 move.w $1bc6(a5),d2 ; 0x0CB368 addi.w #$350,d2 ;
             * 0x0CB36C asr.w #$4,d2 ; 0x0CB36E cmp.w $1c66(a5),d2 ;
             * 0x0CB372 beq.b $cb386 */
            d2 = (r->d[2] & 0xFFFF0000u) |
                 (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0350u);
            d2 = (d2 & 0xFFFF0000u) |
                 (uint16_t)((int16_t)(uint16_t)d2 >> 4);
            r->d[2] = d2;
            if ((uint16_t)d2 != rd16(m, a5 + 0x1C66u)) {
                /* 0x0CB374 move.w d2,$1c66(a5) ; 0x0CB378 move.w d2,-(a7) ;
                 * 0x0CB37A move.w #$71,-(a7) ; 0x0CB37E jsr $342e.l ;
                 * 0x0CB384 addq.l #$4,a7 */
                wr16(m, a5 + 0x1C66u, (uint16_t)d2);
                push_word(m, r, (uint16_t)d2);
                push_word(m, r, 0x0071u);
                push_long(m, r, 0x000CB384u);
                Ea_00342E(m, r);
            }
        }
        /* 0x0CB386 move.w $1c2e(a5),d0 ; 0x0CB38A cmpi.w #$817,d0 ;
         * 0x0CB38E ble.b $cb3b4 */
        d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1C2Eu);
        r->d[0] = d0;
        if ((int16_t)(uint16_t)d0 > (int16_t)0x0817) {
            /* 0x0CB390 andi.w #$3ff,d0 ; 0x0CB394 beq.b $cb3a8 ;
             * 0x0CB396 subq.w #$1,d0 ; 0x0CB398 bne.b $cb3b4 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x03FFu);
            r->d[0] = d0;
            if ((uint16_t)d0 == 0u) {
                /* 0x0CB3A8 move.w #$71,-(a7) ; 0x0CB3AC jsr $3136.l ;
                 * 0x0CB3B2 addq.l #$2,a7 */
                push_word(m, r, 0x0071u);
                push_long(m, r, 0x000CB3B2u);
                s_3136(m, r);
                r->a[7] += 2u;
            } else {
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
                r->d[0] = d0;
                if ((uint16_t)d0 == 0u) {
                    /* 0x0CB39A move.w #$71,-(a7) ; 0x0CB39E jsr $2f3a.l ;
                     * 0x0CB3A4 addq.l #$2,a7 */
                    push_word(m, r, 0x0071u);
                    push_long(m, r, 0x000CB3A4u);
                    s_2F3A(m, r);
                    r->a[7] += 2u;
                }
            }
        }
    }

    /* 0x0CB3B4 btst.b #$6,$1c65(a5) ; 0x0CB3BA beq.b $cb3da */
    if ((rd8(m, a5 + 0x1C65u) & 0x40u) != 0u) {
        /* 0x0CB3BC btst.b #$5,$1c65(a5) ; 0x0CB3C2 bne.b $cb3da */
        if ((rd8(m, a5 + 0x1C65u) & 0x20u) == 0u) {
            /* 0x0CB3C4 bset.b #$5,$1c65(a5) ; 0x0CB3CA bsr.w $c76ea ;
             * 0x0CB3CE beq.b $cb3da */
            wr8(m, a5 + 0x1C65u, (uint8_t)(rd8(m, a5 + 0x1C65u) | 0x20u));
            push_long(m, r, 0x000CB3CEu);
            if (s_C76EA(m, r)) {
                /* 0x0CB3D0 move.w #$71,$2(a0) ; 0x0CB3D6 move.w #$ffff,(a0) */
                wr16(m, r->a[0] + 2u, 0x0071u);
                wr16(m, r->a[0], 0xFFFFu);
            }
        }
    }
    /* 0x0CB3DA rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x0CB3DC: four stage-three banner transitions, each latched in the
 * A5+0x1C64 bits and (except the last) loading a new 0x984..0x99E sprite set. */
static void s_CB3DC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* 0x0CB3DC tst.b $1c64(a5) ; 0x0CB3E0 bmi.b $cb3f6 ;
     * 0x0CB3E2 cmpi.w #$238,$1bac(a5) ; 0x0CB3E8 blt.b $cb3f6 */
    if ((int8_t)rd8(m, a5 + 0x1C64u) >= 0 &&
        (int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x0238) {
        /* 0x0CB3EA bset.b #$7,$1c64(a5) ; 0x0CB3F0 move.w #$1,$1bc2(a5) */
        wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x80u));
        wr16(m, a5 + 0x1BC2u, 1u);
    }

    /* 0x0CB3F6 btst.b #$6,$1c64(a5) ; 0x0CB3FC bne.b $cb452 ;
     * 0x0CB3FE cmpi.w #$580,$1bac(a5) ; 0x0CB404 blt.b $cb452 */
    if ((rd8(m, a5 + 0x1C64u) & 0x40u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x0580) {
        /* 0x0CB406 bset.b #$6,$1c64(a5) ; 0x0CB40C..0x0CB44A: the 0x11A244 set */
        wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x40u));
        wr16(m, a5 + 0x1BC2u, 1u);
        wr32(m, a5 + 0x0984u, 0x0011A244u);
        wr32(m, a5 + 0x0988u, 0x0011A4B2u);
        wr32(m, a5 + 0x098Cu, 0x0011A714u);
        wr32(m, a5 + 0x0990u, 0x0011AB56u);
        wr16(m, a5 + 0x0998u, 0xFD20u);
        wr16(m, a5 + 0x099Au, 0x00B0u);
        wr16(m, a5 + 0x099Cu, 0x00FEu);
        wr16(m, a5 + 0x099Eu, 0x01F0u);
        wr32(m, a5 + 0x0994u, 0x0011CBB6u);
    }

    /* 0x0CB452 btst.b #$5,$1c64(a5) ; 0x0CB458 bne.b $cb46e ;
     * 0x0CB45A cmpi.w #$878,$1bac(a5) ; 0x0CB460 blt.b $cb46e */
    if ((rd8(m, a5 + 0x1C64u) & 0x20u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x0878) {
        /* 0x0CB462 bset.b #$5,$1c64(a5) ; 0x0CB468 move.w #$1,$1bc2(a5) */
        wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x20u));
        wr16(m, a5 + 0x1BC2u, 1u);
    }

    /* 0x0CB46E btst.b #$4,$1c64(a5) ; 0x0CB474 bne.b $cb4c4 ;
     * 0x0CB476 cmpi.w #$7,$1c02(a5) ; 0x0CB47C blt.b $cb4c4 */
    if ((rd8(m, a5 + 0x1C64u) & 0x10u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1C02u) >= (int16_t)7) {
        /* 0x0CB47E bset.b #$4,$1c64(a5) ; 0x0CB484..0x0CB4BC: 0x11D502 set */
        wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x10u));
        wr32(m, a5 + 0x0984u, 0x0011D502u);
        wr32(m, a5 + 0x0988u, 0x0011D606u);
        wr32(m, a5 + 0x098Cu, 0x0011D72Au);
        wr32(m, a5 + 0x0990u, 0x0011DACAu);
        wr16(m, a5 + 0x0998u, 0xFE70u);
        wr16(m, a5 + 0x099Au, 0x00B0u);
        wr16(m, a5 + 0x099Cu, 0x0068u);
        wr16(m, a5 + 0x099Eu, 0x01A8u);
        wr32(m, a5 + 0x0994u, 0x0011EEB6u);
    }
    /* 0x0CB4C4 rts */
}

/* ROM 0x0CB4E6: the A0 sub-object's own "landed" trigger: with its A0+2 flag
 * set, its A0+0x9C timer running, its A0+0x66 word at 0x350 and the flag bit
 * 0x20000 set in the descriptor at A0+0xAE, it latches A5+0x1C62 and the
 * A5+0x1C00 delay. */
static void s_CB4E6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = r->a[0];
    uint32_t d0;

    /* 0x0CB4E6 tst.w $2(a0) ; 0x0CB4EA bpl.b $cb52a */
    if ((int16_t)rd16(m, a0 + 0x02u) < 0)
        return;
    /* 0x0CB4EC tst.l $9c(a0) ; 0x0CB4F0 ble.b $cb52a */
    if ((int32_t)rd32(m, a0 + 0x9Cu) <= 0)
        return;
    /* 0x0CB4F2 cmpi.w #$350,$66(a0) ; 0x0CB4F8 bne.w $cb52a */
    if (rd16(m, a0 + 0x66u) != 0x0350u)
        return;
    /* 0x0CB4FC tst.l $ae(a0) ; 0x0CB500 ble.b $cb52a */
    if ((int32_t)rd32(m, a0 + 0xAEu) <= 0)
        return;
    /* 0x0CB502 move.l ([$ae,a0],$c),d0: the +0xC word of the descriptor the
     * A0+0xAE pointer holds */
    d0 = rd32(m, rd32(m, a0 + 0xAEu) + 0x0Cu);
    r->d[0] = d0;
    /* 0x0CB50A andi.l #$20000,d0 ; 0x0CB510 beq.b $cb52a */
    if ((d0 & 0x00020000u) == 0u)
        return;
    /* 0x0CB512 st.b $84a(a0) ; 0x0CB516 st.b $34fa(a5) ; 0x0CB51A st.b $1c62(a5) ;
     * 0x0CB51E move.w #$1,$1bc2(a5) ; 0x0CB524 move.w #$d40,$1c00(a5) */
    wr8(m, a0 + 0x84Au, 0xFFu);
    wr8(m, a5 + 0x34FAu, 0xFFu);
    wr8(m, a5 + 0x1C62u, 0xFFu);
    wr16(m, a5 + 0x1BC2u, 1u);
    wr16(m, a5 + 0x1C00u, 0x0D40u);
}

/* ROM 0x0CB4C6: once the A5+0x1BAC budget has reached 0xC10 both actor
 * sub-objects (A5-0x842 and A5+0x9A) run 0x0CB4E6. */
static void s_CB4C6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    /* 0x0CB4C6 tst.w $1c62(a5) ; 0x0CB4CA bne.b $cb4e4 ;
     * 0x0CB4CC cmpi.w #$c10,$1bac(a5) ; 0x0CB4D2 blt.b $cb4e4 */
    if (rd16(m, a5 + 0x1C62u) != 0u)
        return;
    if ((int16_t)rd16(m, a5 + 0x1BACu) < (int16_t)0x0C10)
        return;
    /* 0x0CB4D4 lea.l -$842(a5),a0 ; 0x0CB4D8 bsr.w $cb4e6 ;
     * 0x0CB4DC lea.l $9a(a5),a0 ; 0x0CB4E0 bsr.w $cb4e6 */
    r->a[0] = a5 - 0x842u;
    push_long(m, r, 0x000CB4DCu);
    s_CB4E6(m, r);
    r->a[0] = a5 + 0x9Au;
    push_long(m, r, 0x000CB4E4u);
    s_CB4E6(m, r);
    /* 0x0CB4E4 rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x0CB6AE: 8-frame / 3-frame phase counters that derive the toast x from
 * the A5+0x1C5C rotation (0x420 - rotation - A5+0x1BCC) and, when that lands in
 * -15..231, queue a 0x0E record from the 0xCB79C table. */
static void s_CB6AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0, a1;
    int16_t lo, hi;

    /* 0x0CB6AE subq.w #$1,$1c60(a5) ; 0x0CB6B2 bpl.b $cb6c6 ;
     * 0x0CB6B4 move.w #$7,$1c60(a5) ;
     * 0x0CB6BA subq.w #$1,$1c5e(a5) ; 0x0CB6BE bpl.b $cb6c6 ;
     * 0x0CB6C0 move.w #$2,$1c5e(a5) */
    wr16(m, a5 + 0x1C60u, (uint16_t)(rd16(m, a5 + 0x1C60u) - 1u));
    if ((int16_t)rd16(m, a5 + 0x1C60u) < 0) {
        wr16(m, a5 + 0x1C60u, 7u);
        wr16(m, a5 + 0x1C5Eu, (uint16_t)(rd16(m, a5 + 0x1C5Eu) - 1u));
        if ((int16_t)rd16(m, a5 + 0x1C5Eu) < 0)
            wr16(m, a5 + 0x1C5Eu, 2u);
    }

    /* 0x0CB6C6 move.w #$420,d0 ; 0x0CB6CA sub.w $1c5c(a5),d0 ;
     * 0x0CB6CE move.w d0,$1c9e(a5) ; 0x0CB6D2 sub.w $1bcc(a5),d0 ;
     * 0x0CB6D6 cmp2.w (-15..231),d0 ; 0x0CB6DC bcs.b $cb710 */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x0420u;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1C5Cu));
    r->d[0] = d0;
    wr16(m, a5 + 0x1C9Eu, (uint16_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCCu));
    r->d[0] = d0;
    lo = (int16_t)0xFFF1;                            /* -15, bounds at 0xCB712 */
    hi = (int16_t)0x00E7;                            /* 231 */
    if ((int16_t)(uint16_t)d0 < lo || (int16_t)(uint16_t)d0 > hi)
        return;

    /* 0x0CB6DE lea.l $cb79c(pc),a1 ; 0x0CB6E2 move.w $1c5e(a5),d1 ;
     * 0x0CB6E6 movea.l (a1,d1.w*4),a1 ; 0x0CB6EA tst.w $1cf0(a5) ;
     * 0x0CB6EE beq.b $cb710 */
    a1 = 0x0000CB79Cu;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x1C5Eu);
    r->d[1] = d1;
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4));
    r->a[1] = a1;
    if (rd16(m, a5 + 0x1CF0u) == 0u)
        return;

    /* 0x0CB6F0 movea.l $1d00(a5),a0 ; 0x0CB6F4..0x0CB706 the record ;
     * 0x0CB708 subq.w #$1,$1cf0(a5) ; 0x0CB70C move.l a0,$1d00(a5) */
    a0 = rd32(m, a5 + 0x1D00u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0x000Eu);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d0);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 4u;
    wr32(m, a0, a1);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);
    r->a[0] = a0;
}

/* ROM 0x0CB71E: the second toast emitter, one of five 0xCB7A8 records per
 * rotation phase, spawned at six x slots around A5+0x1BC4. */
static void s_CB71E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d7, a0, a1, a2;
    int16_t lo, hi;

    /* 0x0CB71E move.w $1c4a(a5),d0 ; 0x0CB722 lsr.w #$3,d0 ;
     * 0x0CB724 andi.w #$1f,d0 ; 0x0CB728 subq.w #$4,d0 ;
     * 0x0CB72A cmpi.w #$4,d0 ; 0x0CB72E bhi.b $cb78e */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 + 0x1C4Au) >> 3);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x001Fu);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 4u);
    r->d[0] = d0;
    if ((uint16_t)d0 > 4u)
        return;

    /* 0x0CB730 lea.l $cb7a8(pc),a1 ; 0x0CB734 movea.l (a1,d0.w*4),a1 */
    a1 = 0x0000CB7A8u;
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    r->a[1] = a1;

    /* 0x0CB738 move.w #$400,d1 ; 0x0CB73C sub.w $1c5c(a5),d1 ;
     * 0x0CB740 sub.w $1bcc(a5),d1 ; 0x0CB744 cmp2.w (-47..231),d1 ;
     * 0x0CB74A bcs.b $cb78e */
    d1 = (r->d[1] & 0xFFFF0000u) | 0x0400u;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1C5Cu));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BCCu));
    r->d[1] = d1;
    lo = (int16_t)0xFFD1;                            /* -47, bounds at 0xCB71A */
    hi = (int16_t)0x00E7;                            /* 231 */
    if ((int16_t)(uint16_t)d1 < lo || (int16_t)(uint16_t)d1 > hi)
        return;

    /* 0x0CB74C lea.l $cb790(pc),a2 ; 0x0CB750 moveq #$0,d2 ;
     * 0x0CB752 moveq #$5,d7 */
    a2 = 0x0000CB790u;
    d2 = 0u;
    d7 = (r->d[7] & 0xFFFF0000u) | 5u;

    for (;;) {
        /* 0x0CB754 move.w (a2)+,d0 ; 0x0CB756 sub.w $1bc4(a5),d0 ;
         * 0x0CB75A cmp2.w (-47..319),d0 ; 0x0CB760 bcs.b $cb786 */
        d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a2);
        a2 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));
        r->d[0] = d0;
        lo = (int16_t)0xFFD1;                        /* -47, bounds at 0xCB716 */
        hi = (int16_t)0x013F;                        /* 319 */
        if (!((int16_t)(uint16_t)d0 < lo || (int16_t)(uint16_t)d0 > hi)) {
            /* 0x0CB762 tst.w $1cfc(a5) ; 0x0CB766 beq.b $cb786 */
            if (rd16(m, a5 + 0x1CFCu) != 0u) {
                /* 0x0CB768..0x0CB782: the record */
                a0 = rd32(m, a5 + 0x1D18u);
                a0 -= 2u;
                wr16(m, a0, 0u);
                a0 -= 2u;
                wr16(m, a0, (uint16_t)d2);
                a0 -= 2u;
                wr16(m, a0, 0x000Eu);
                a0 -= 2u;
                wr16(m, a0, (uint16_t)d1);
                a0 -= 2u;
                wr16(m, a0, (uint16_t)d0);
                a0 -= 2u;
                wr16(m, a0, 0u);
                a0 -= 2u;
                wr16(m, a0, 0u);
                a0 -= 4u;
                wr32(m, a0, a1);
                wr16(m, a5 + 0x1CFCu, (uint16_t)(rd16(m, a5 + 0x1CFCu) - 1u));
                wr32(m, a5 + 0x1D18u, a0);
                r->a[0] = a0;
            }
        }
        /* 0x0CB786 eori.w #$1,d2 ; 0x0CB78A dbra d7,$cb754 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 ^ 1u);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);
        if ((int16_t)(uint16_t)d7 < 0)
            break;
    }
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[2] = a2;
    /* 0x0CB78E rts */
}

/* ROM 0x0CB6A4: run the two toast emitters. */
static void s_CB6A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    /* 0x0CB6A4 bsr.w $cb6ae ; 0x0CB6A8 bsr.w $cb71e ; 0x0CB6AC rts */
    push_long(m, r, 0x000CB6A8u);
    s_CB6AE(m, r);
    push_long(m, r, 0x000CB6ACu);
    s_CB71E(m, r);
    r->a[7] = sp + 4u;
}

/* ROM 0x0CB7BC: the camera words A5-0x7F12/-0x7F0E (the latter is the
 * A5+0x1C9E-relative spawn depth). */
static void s_CB7BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    /* 0x0CB7BC move.w $1c4a(a5),d0 ; 0x0CB7C0 asr.w #$6,d0 ;
     * 0x0CB7C2 move.w $1bc8(a5),d1 ; 0x0CB7C6 asr.w #$1,d1 ;
     * 0x0CB7C8 add.w d0,d1 ; 0x0CB7CA move.w d1,-$7f12(a5) */
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((int16_t)rd16(m, a5 + 0x1C4Au) >> 6);
    d1 = (r->d[1] & 0xFFFF0000u) |
         (uint16_t)((int16_t)rd16(m, a5 + 0x1BC8u) >> 1);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)d0);
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a5 - 0x7F12u, (uint16_t)d1);

    /* 0x0CB7CE move.w #$fc60,d0 ; 0x0CB7D2 add.w $1bcc(a5),d0 ;
     * 0x0CB7D6 asr.w #$2,d0 ; 0x0CB7D8 subi.w #$80,d0 ;
     * 0x0CB7DC move.w d0,-$7f0e(a5) */
    d0 = (d0 & 0xFFFF0000u) | 0xFC60u;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1BCCu));
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d0 >> 2);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x0080u);
    r->d[0] = d0;
    wr16(m, a5 - 0x7F0Eu, (uint16_t)d0);
    /* 0x0CB7E0 rts */
}

/* ROM 0x0CB7E2: the falling "spark" spawner: while the A5+0x1BC6 depth is
 * below -0x2C it picks one of twelve 0xCB844 records by the A5+0x1C4A phase and
 * queues a 0xBC record at (0xFE50 - A5+0x1BC4, 0xFF48 - A5+0x1BC6). */
static void s_CB7E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, a1;

    /* 0x0CB7E2 cmpi.w #$ffd4,$1bc6(a5) ; 0x0CB7E8 bge.b $cb842 */
    if ((int16_t)rd16(m, a5 + 0x1BC6u) >= (int16_t)0xFFD4)
        return;

    /* 0x0CB7EA move.w $1c4a(a5),d0 ; 0x0CB7EE lsr.w #$2,d0 ;
     * 0x0CB7F0 addi.w #$9,d0 ; 0x0CB7F4 andi.w #$1f,d0 ;
     * 0x0CB7F8 cmpi.w #$b,d0 ; 0x0CB7FC bhi.b $cb842 ;
     * 0x0CB7FE btst.b #$0,$1c4b(a5) ; 0x0CB804 beq.b $cb842 */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 + 0x1C4Au) >> 2);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 9u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x001Fu);
    r->d[0] = d0;
    if ((uint16_t)d0 > 0x0Bu)
        return;
    if ((rd8(m, a5 + 0x1C4Bu) & 0x01u) == 0u)
        return;

    /* 0x0CB806 lea.l $cb844(pc),a1 ; 0x0CB80A movea.l (a1,d0.w*4),a1 */
    a1 = 0x0000CB844u;
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    r->a[1] = a1;

    /* 0x0CB80E move.w #$fe50,d0 ; 0x0CB812 move.w #$ff48,d1 ;
     * 0x0CB816 sub.w $1bc4(a5),d0 ; 0x0CB81A sub.w $1bc6(a5),d1 ;
     * 0x0CB81E tst.w $1cfe(a5) ; 0x0CB822 beq.b $cb842 */
    d0 = (d0 & 0xFFFF0000u) | 0xFE50u;
    d1 = (d1 & 0xFFFF0000u) | 0xFF48u;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u));
    r->d[0] = d0;
    r->d[1] = d1;
    if (rd16(m, a5 + 0x1CFEu) == 0u)
        return;

    /* 0x0CB824 movea.l $1d1c(a5),a0 ; 0x0CB828..0x0CB838 the 0xBC record ;
     * 0x0CB83A subq.w #$1,$1cfe(a5) ; 0x0CB83E move.l a0,$1d1c(a5) */
    a0 = rd32(m, a5 + 0x1D1Cu);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0x00BCu);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d1);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d0);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 4u;
    wr32(m, a0, a1);
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    wr32(m, a5 + 0x1D1Cu, a0);
    r->a[0] = a0;
    /* 0x0CB842 rts */
}

/* ---- the two falling-object actors of 0x0CD188 -------------------------- */

/* ROM 0x0CD1B0: reset the A4 actor: alive, step 0x0CD4CA, random phase word at
 * +8 and +0xA = 0x3A00. */
static void s_CD1B0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x0CD1B0 st.b (a4) ; 0x0CD1B2 move.l #$cd4ca,$4(a4) ;
     * 0x0CD1BA jsr $1338.l ; 0x0CD1C0 ror.w #$8,d0 ;
     * 0x0CD1C2 move.w d0,$8(a4) ; 0x0CD1C6 move.w #$3a00,$a(a4) */
    wr8(m, a4, 0xFFu);
    wr32(m, a4 + 0x04u, 0x000CD4CAu);
    push_long(m, r, 0x000CD1C0u);
    Ea_001338(m, r);
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(((uint16_t)r->d[0] << 8) | ((uint16_t)r->d[0] >> 8));
    r->d[0] = d0;
    wr16(m, a4 + 0x08u, (uint16_t)d0);
    wr16(m, a4 + 0x0Au, 0x3A00u);
    r->a[7] = sp + 4u;
}

static void s_CD206(const f3mem_t *m, f3regs_t *r);
static void s_CD2A0(const f3mem_t *m, f3regs_t *r);
static void s_CD2E8(const f3mem_t *m, f3regs_t *r);
static void s_CD396(const f3mem_t *m, f3regs_t *r);
static void s_CD404(const f3mem_t *m, f3regs_t *r);
static void s_CD42A(const f3mem_t *m, f3regs_t *r);
static int s_CD432(const f3mem_t *m, f3regs_t *r);
static void s_CD462(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0CD1CE: advance the A4 actor's phase word and run the step selected by
 * its A4+1 state byte (table 0xCD1F6: 0xCD206, 0xCD2A0, 0xCD2E8, 0xCD396). */
static void s_CD1CE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, a0;

    /* 0x0CD1CE st.b (a4) ; 0x0CD1D0 move.w $8(a4),d0 ;
     * 0x0CD1D4 addi.w #$2a00,d0 ; 0x0CD1D8 andi.w #$3fff,d0 ;
     * 0x0CD1DC subi.w #$2a00,d0 ; 0x0CD1E0 move.w d0,$8(a4) */
    wr8(m, a4, 0xFFu);
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a4 + 0x08u) + 0x2A00u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x3FFFu);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x2A00u);
    wr16(m, a4 + 0x08u, (uint16_t)d0);

    /* 0x0CD1E4 moveq #$0,d0 ; 0x0CD1E6 move.b $1(a4),d0 ;
     * 0x0CD1EA movea.l $cd1f6(pc,d0.w),a0 ; 0x0CD1F2 jsr (a0) */
    d0 = (d0 & 0xFFFF0000u) | rd8(m, a4 + 1u);
    r->d[0] = d0;
    a0 = rd32(m, 0x0000CD1F6u + (uint32_t)(int16_t)(uint16_t)d0 * 4);
    r->a[0] = a0;

    switch (a0) {
    case 0x0000CD206u:
        s_CD206(m, r);
        break;
    case 0x0000CD2A0u:
        s_CD2A0(m, r);
        break;
    case 0x0000CD2E8u:
        s_CD2E8(m, r);
        break;
    case 0x0000CD396u:
        s_CD396(m, r);
        break;
    default:
        break;
    }
    /* 0x0CD1F4 rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x0CD188: the two-falling-object driver for the actors at A5+0x1C68 and
 * A5+0x1C78. */
static void s_CD188(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    /* 0x0CD188 tst.w $1c68(a5) ; 0x0CD18C bne.b $cd19e */
    if (rd16(m, a5 + 0x1C68u) == 0u) {
        /* 0x0CD18E lea.l $1c68(a5),a4 ; 0x0CD192 bsr.w $cd1b0 ;
         * 0x0CD196 lea.l $1c78(a5),a4 ; 0x0CD19A bsr.w $cd1b0 */
        r->a[4] = a5 + 0x1C68u;
        push_long(m, r, 0x000CD196u);
        s_CD1B0(m, r);
        r->a[4] = a5 + 0x1C78u;
        push_long(m, r, 0x000CD19Eu);
        s_CD1B0(m, r);
    }
    /* 0x0CD19E lea.l $1c68(a5),a4 ; 0x0CD1A2 bsr.w $cd1ce ;
     * 0x0CD1A6 lea.l $1c78(a5),a4 ; 0x0CD1AA bsr.w $cd1ce ; 0x0CD1AE rts */
    r->a[4] = a5 + 0x1C68u;
    push_long(m, r, 0x000CD1A6u);
    s_CD1CE(m, r);
    r->a[4] = a5 + 0x1C78u;
    push_long(m, r, 0x000CD1AEu);
    s_CD1CE(m, r);
    r->a[7] = sp + 4u;
}

/* ROM 0x0CD404: random horizontal speed for the A4 actor, +-0x0C around 0. */
static void s_CD404(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x0CD404 jsr $1338.l ; 0x0CD40A ror.w #$8,d0 ; 0x0CD40C ext.l d0 ;
     * 0x0CD40E lsl.l #$4,d0 ; 0x0CD410 swap d0 ; 0x0CD412 tst.w d0 ;
     * 0x0CD414 bmi.b $cd420 */
    push_long(m, r, 0x000CD40Au);
    Ea_001338(m, r);
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(((uint16_t)r->d[0] << 8) | ((uint16_t)r->d[0] >> 8));
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d0 <<= 4;
    d0 = (d0 << 16) | (d0 >> 16);
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 < 0) {
        /* 0x0CD420 subi.w #$c,d0 ; 0x0CD424 move.w d0,$c(a4) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x000Cu);
    } else {
        /* 0x0CD416 addi.w #$c,d0 ; 0x0CD41A move.w d0,$c(a4) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x000Cu);
    }
    r->d[0] = d0;
    wr16(m, a4 + 0x0Cu, (uint16_t)d0);
    r->a[7] = sp + 4u;                               /* 0x0CD41E/0x0CD428 rts */
}

/* ROM 0x0CD42A: reset the A4 actor's vertical speed to -0x32. */
static void s_CD42A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x0Eu, 0xFFCEu);               /* 0x0CD42A */
    r->a[7] += 4u;                                   /* 0x0CD430 rts */
}

/* ROM 0x0CD432: count down the A4+2 frame timer and walk the +4 frame list; a
 * non-positive +6 length marks the actor dead ((A4) = 1). */
static int s_CD432(const f3mem_t *m, f3regs_t *r)
{
    /* Returns 1 when the A4+4 frame record advanced (its moveq #$ff leaves Z
     * clear); 0 keeps Z set, which the caller's beq at 0x0CD22E reads. */
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, a0, a1;

    /* 0x0CD432 subq.w #$1,$2(a4) ; 0x0CD436 bgt.b $cd45e */
    wr16(m, a4 + 0x02u, (uint16_t)(rd16(m, a4 + 0x02u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x02u) > 0) {
        /* 0x0CD45E moveq #$0,d0 */
        r->d[0] = 0u;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0CD438 movea.l $4(a4),a0 ; 0x0CD43C movea.l a0,a1 ;
     * 0x0CD43E adda.w $6(a1),a1 ; 0x0CD442 move.l a1,$4(a4) ;
     * 0x0CD446 move.b $4(a1),d0 ; 0x0CD44A ext.w d0 ;
     * 0x0CD44C move.w d0,$2(a4) */
    a0 = rd32(m, a4 + 0x04u);
    r->a[0] = a0;
    a1 = a0 + (uint32_t)(int16_t)rd16(m, a0 + 0x06u);
    r->a[1] = a1;
    wr32(m, a4 + 0x04u, a1);
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)rd8(m, a1 + 4u);
    r->d[0] = d0;
    wr16(m, a4 + 0x02u, (uint16_t)d0);

    /* 0x0CD450 tst.w $6(a0) ; 0x0CD454 bgt.b $cd45a ;
     * 0x0CD456 move.b #$1,(a4) */
    if ((int16_t)rd16(m, a0 + 0x06u) <= 0)
        wr8(m, a4, 1u);

    /* 0x0CD45A moveq #$ff,d0 ; 0x0CD45C rts: moveq sign-extends the byte, so
     * D0 becomes 0xFFFFFFFF and the caller's later long reads see FFFF. */
    r->d[0] = 0xFFFFFFFFu;
    r->a[7] = sp + 4u;
    return 1;
}

/* ROM 0x0CD462: queue the A4 actor's 0xFC render record when its (x,y) lies on
 * the screen (x in -16..319, y in -16..231) and the pool A5+0x1CFE has room. */
static void s_CD462(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, a0;

    /* 0x0CD462 tst.w $c(a4) ; 0x0CD466 smi.b d2 ; 0x0CD468 andi.w #$1,d2 */
    d2 = (r->d[2] & 0xFFFF0000u) |
         (uint16_t)(((int16_t)rd16(m, a4 + 0x0Cu) < 0) ? 1u : 0u);
    r->d[2] = d2;

    /* 0x0CD46C move.w $8(a4),d0 ; 0x0CD470 move.w $a(a4),d1 ;
     * 0x0CD474 asr.w #$4,d0 ; 0x0CD476 asr.w #$4,d1 ;
     * 0x0CD478 sub.w $1bc4(a5),d0 ; 0x0CD47C cmpi.w #$fff0,d0 ;
     * 0x0CD480 ble.b $cd4c0 ; 0x0CD482 cmpi.w #$140,d0 ;
     * 0x0CD486 bge.b $cd4c0 */
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((int16_t)rd16(m, a4 + 0x08u) >> 4);
    d1 = (r->d[1] & 0xFFFF0000u) |
         (uint16_t)((int16_t)rd16(m, a4 + 0x0Au) >> 4);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));
    r->d[0] = d0;
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d0 <= (int16_t)0xFFF0)
        return;
    if ((int16_t)(uint16_t)d0 >= (int16_t)0x0140)
        return;

    /* 0x0CD488 sub.w $1bc6(a5),d1 ; 0x0CD48C cmpi.w #$fff0,d1 ;
     * 0x0CD490 ble.b $cd4c0 ; 0x0CD492 cmpi.w #$e8,d1 ;
     * 0x0CD496 bge.b $cd4c0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u));
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d1 <= (int16_t)0xFFF0)
        return;
    if ((int16_t)(uint16_t)d1 >= (int16_t)0x00E8)
        return;

    /* 0x0CD498 tst.w $1cfe(a5) ; 0x0CD49C beq.b $cd4c0 */
    if (rd16(m, a5 + 0x1CFEu) == 0u)
        return;

    /* 0x0CD49E movea.l $1d1c(a5),a0 ; 0x0CD4A2..0x0CD4B2 the 0xFC record ;
     * 0x0CD4B8 subq.w #$1,$1cfe(a5) ; 0x0CD4BC move.l a0,$1d1c(a5) */
    a0 = rd32(m, a5 + 0x1D1Cu);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d2);
    a0 -= 2u;
    wr16(m, a0, 0x00FCu);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d1);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d0);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 4u;
    wr32(m, a0, rd32(m, rd32(m, a4 + 0x04u)));
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    wr32(m, a5 + 0x1D1Cu, a0);
    r->a[0] = a0;
    /* 0x0CD4C0 rts */
}

/* ROM 0x0CD206: state 0 - the wobbling fall. */
static void s_CD206(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, a0;
    int advanced;

    /* 0x0CD206 clr.b $1(a4) ; 0x0CD20A move.w $c(a4),d0 ;
     * 0x0CD20E add.w d0,$8(a4) ; 0x0CD212 move.w d0,d1 ;
     * 0x0CD214 bmi.b $cd21e */
    wr8(m, a4 + 1u, 0u);
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);
    r->d[0] = d0;
    wr16(m, a4 + 0x08u, (uint16_t)(rd16(m, a4 + 0x08u) + (uint16_t)d0));
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)d0;
    if ((int16_t)(uint16_t)d1 >= 0) {
        /* 0x0CD216 asr.w #$8,d1 ; 0x0CD218 sub.w d1,$c(a4) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d1 >> 8);
        r->d[1] = d1;
        wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) - (uint16_t)d1));
    } else {
        /* 0x0CD21E neg.w d1 ; 0x0CD220 asr.w #$8,d1 ; 0x0CD222 add.w d1,$c(a4) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d1 >> 8);
        r->d[1] = d1;
        wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) + (uint16_t)d1));
    }

    /* 0x0CD226 bsr.w $cd432: the beq at 0x0CD22E reads the Z flag the callee's
     * moveq left (movea.l does not touch the CCR), so the restart only happens
     * on the frame whose frame record just advanced. */
    push_long(m, r, 0x000CD22Au);
    advanced = s_CD432(m, r);
    d0 = r->d[0];                                    /* D0 is whatever the callee left */

    /* 0x0CD22A movea.l $4(a4),a0 ; 0x0CD22E beq.b $cd23c ;
     * 0x0CD230 tst.b $5(a0) ; 0x0CD234 beq.b $cd23c ;
     * 0x0CD236 move.w #$fff5,$e(a4) */
    a0 = rd32(m, a4 + 0x04u);
    r->a[0] = a0;
    if (advanced && rd8(m, a0 + 5u) != 0u)
        wr16(m, a4 + 0x0Eu, 0xFFF5u);

    /* 0x0CD23C cmpa.l #$cd542,a0 ; 0x0CD242 bge.b $cd25a */
    if ((int32_t)a0 < 0x000CD542) {
        /* 0x0CD244 move.w $e(a4),d0 ; 0x0CD248 add.w d0,$a(a4) ;
         * 0x0CD24C asr.w #$4,d0 ; 0x0CD24E sub.w d0,$e(a4) ;
         * 0x0CD252 asr.w #$2,d0 ; 0x0CD254 sub.w d0,$e(a4) */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu);
        r->d[0] = d0;
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + (uint16_t)d0));
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d0 >> 4);
        r->d[0] = d0;
        wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - (uint16_t)d0));
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d0 >> 2);
        r->d[0] = d0;
        wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - (uint16_t)d0));
    } else {
        /* 0x0CD25A addq.w #$1,$a(a4) */
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + 1u));
    }

    /* 0x0CD25E tst.b (a4) ; 0x0CD260 bmi.b $cd29a */
    if ((int8_t)rd8(m, a4) < 0)
        goto tail;
    /* 0x0CD262 cmpi.w #$3d00,$a(a4) ; 0x0CD268 bge.b $cd27e */
    if ((int16_t)rd16(m, a4 + 0x0Au) < (int16_t)0x3D00) {
        /* 0x0CD26A jsr $1338.l ; 0x0CD270 ror.w #$3,d0 ;
         * 0x0CD272 andi.w #$3,d0 ; 0x0CD276 beq.b $cd27e */
        push_long(m, r, 0x000CD270u);
        Ea_001338(m, r);
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 3 |
                                                   (uint16_t)((uint16_t)r->d[0] << 13));
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 3u);
        r->d[0] = d0;
        if ((uint16_t)d0 != 0u) {
            /* 0x0CD278 bsr.w $cd404 ; 0x0CD27C bra.b $cd29a */
            push_long(m, r, 0x000CD27Cu);
            s_CD404(m, r);
            goto tail;
        }
    }
    /* 0x0CD27E clr.w $e(a4) ; 0x0CD282 subi.w #$10,$a(a4) ;
     * 0x0CD288 move.b #$1,$1(a4) ; 0x0CD28E clr.w $2(a4) ;
     * 0x0CD292 move.l #$cd5a2,$4(a4) */
    wr16(m, a4 + 0x0Eu, 0u);
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) - 0x0010u));
    wr8(m, a4 + 1u, 1u);
    wr16(m, a4 + 0x02u, 0u);
    wr32(m, a4 + 0x04u, 0x000CD5A2u);

tail:
    /* 0x0CD29A bsr.w $cd462 ; 0x0CD29E rts */
    push_long(m, r, 0x000CD29Eu);
    s_CD462(m, r);
    r->a[7] = sp + 4u;
}

/* ROM 0x0CD2A0: state 1 - the bounce. */
static void s_CD2A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x0CD2A0 move.b #$1,$1(a4) ; 0x0CD2A6 move.w $e(a4),d0 ;
     * 0x0CD2AA add.w d0,$a(a4) ; 0x0CD2AE addq.w #$2,$e(a4) ;
     * 0x0CD2B2 tst.w $c(a4) ; 0x0CD2B6 smi.b d0 ; 0x0CD2B8 ext.w d0 ;
     * 0x0CD2BA add.w d0,d0 ; 0x0CD2BC addq.w #$1,d0 ;
     * 0x0CD2BE lsl.w #$3,d0 ; 0x0CD2C0 add.w d0,$8(a4) */
    wr8(m, a4 + 1u, 1u);
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu);
    r->d[0] = d0;
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + (uint16_t)d0));
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) + 2u));
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(((int16_t)rd16(m, a4 + 0x0Cu) < 0) ? 0xFFFFu : 0u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3);
    r->d[0] = d0;
    wr16(m, a4 + 0x08u, (uint16_t)(rd16(m, a4 + 0x08u) + (uint16_t)d0));

    /* 0x0CD2C4 move.w $a(a4),d0 ; 0x0CD2C8 asr.w #$4,d0 ;
     * 0x0CD2CA cmp.w $1c9e(a5),d0 ; 0x0CD2CE ble.b $cd2de */
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((int16_t)rd16(m, a4 + 0x0Au) >> 4);
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a5 + 0x1C9Eu)) {
        /* 0x0CD2D0 clr.w $2(a4) ; 0x0CD2D4 move.l #$cd5ea,$4(a4) ;
         * 0x0CD2DC bra.b $cd2e8 */
        wr16(m, a4 + 0x02u, 0u);
        wr32(m, a4 + 0x04u, 0x000CD5EAu);
        s_CD2E8(m, r);
        r->a[7] = sp + 4u;
        return;
    }
    /* 0x0CD2DE bsr.w $cd432 ; 0x0CD2E2 bsr.w $cd462 ; 0x0CD2E6 rts */
    push_long(m, r, 0x000CD2E2u);
    s_CD432(m, r);
    push_long(m, r, 0x000CD2E6u);
    s_CD462(m, r);
    r->a[7] = sp + 4u;
}

/* ROM 0x0CD2E8: state 2 - the bounce off the floor. */
static void s_CD2E8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, a0;

    /* 0x0CD2E8 move.b #$2,$1(a4) ; 0x0CD2EE bsr.w $cd432 ;
     * 0x0CD2F2 tst.b (a4) ; 0x0CD2F4 bmi.b $cd336 */
    wr8(m, a4 + 1u, 2u);
    push_long(m, r, 0x000CD2F2u);
    s_CD432(m, r);
    if ((int8_t)rd8(m, a4) < 0)
        goto impact;

    /* 0x0CD2F6 bsr.w $cd42a ; 0x0CD2FA jsr $1338.l ; 0x0CD300 ror.w #$8,d0 ;
     * 0x0CD302 ext.l d0 ; 0x0CD304 lsl.l #$7,d0 ; 0x0CD306 swap d0 ;
     * 0x0CD308 add.w d0,$8(a4) */
    push_long(m, r, 0x000CD2FAu);
    s_CD42A(m, r);
    push_long(m, r, 0x000CD300u);
    Ea_001338(m, r);
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(((uint16_t)r->d[0] << 8) | ((uint16_t)r->d[0] >> 8));
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d0 <<= 7;
    d0 = (d0 << 16) | (d0 >> 16);
    r->d[0] = d0;
    wr16(m, a4 + 0x08u, (uint16_t)(rd16(m, a4 + 0x08u) + (uint16_t)d0));

    /* 0x0CD30C jsr $1338.l ; 0x0CD312 ror.w #$8,d0 ;
     * 0x0CD314 move.w d0,$c(a4) */
    push_long(m, r, 0x000CD312u);
    Ea_001338(m, r);
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(((uint16_t)r->d[0] << 8) | ((uint16_t)r->d[0] >> 8));
    r->d[0] = d0;
    wr16(m, a4 + 0x0Cu, (uint16_t)d0);

    /* 0x0CD318 move.w $1c9e(a5),d0 ; 0x0CD31C lsl.w #$4,d0 ;
     * 0x0CD31E move.w d0,$a(a4) ; 0x0CD322 clr.w $2(a4) ;
     * 0x0CD326 move.l #$cd62a,$4(a4) ; 0x0CD32E move.b #$3,$1(a4) ;
     * 0x0CD334 rts */
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((uint16_t)rd16(m, a5 + 0x1C9Eu) << 4);
    r->d[0] = d0;
    wr16(m, a4 + 0x0Au, (uint16_t)d0);
    wr16(m, a4 + 0x02u, 0u);
    wr32(m, a4 + 0x04u, 0x000CD62Au);
    wr8(m, a4 + 1u, 3u);
    r->a[7] = sp + 4u;
    return;

impact:
    /* 0x0CD336 tst.l ([$4,a4]) ; 0x0CD33C ble.b $cd394 ;
     * 0x0CD33E move.w $8(a4),d0 ; 0x0CD342 asr.w #$4,d0 ;
     * 0x0CD344 sub.w $1bc4(a5),d0 ; 0x0CD348 cmpi.w #$fff0,d0 ;
     * 0x0CD34C ble.b $cd394 ; 0x0CD34E cmpi.w #$140,d0 ;
     * 0x0CD352 bge.b $cd394 */
    if ((int32_t)rd32(m, rd32(m, a4 + 0x04u)) <= 0)
        goto out;
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((int16_t)rd16(m, a4 + 0x08u) >> 4);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 <= (int16_t)0xFFF0)
        goto out;
    if ((int16_t)(uint16_t)d0 >= (int16_t)0x0140)
        goto out;

    /* 0x0CD354 move.w $1c9e(a5),d1 ; 0x0CD358 subi.w #$10,d1 ;
     * 0x0CD35C sub.w $1bc6(a5),d1 ; 0x0CD360 cmpi.w #$ffe0,d1 ;
     * 0x0CD364 ble.b $cd394 ; 0x0CD366 cmpi.w #$e8,d1 ;
     * 0x0CD36A bge.b $cd394 */
    d1 = (r->d[1] & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x0010u);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u));
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d1 <= (int16_t)0xFFE0)
        goto out;
    if ((int16_t)(uint16_t)d1 >= (int16_t)0x00E8)
        goto out;

    /* 0x0CD36C tst.w $1cfe(a5) ; 0x0CD370 beq.b $cd394 */
    if (rd16(m, a5 + 0x1CFEu) == 0u)
        goto out;

    /* 0x0CD372 movea.l $1d1c(a5),a0 ; 0x0CD376..0x0CD386 the 0xFC record ;
     * 0x0CD38C subq.w #$1,$1cfe(a5) ; 0x0CD390 move.l a0,$1d1c(a5) */
    a0 = rd32(m, a5 + 0x1D1Cu);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0x00FCu);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d1);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d0);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 4u;
    wr32(m, a0, rd32(m, rd32(m, a4 + 0x04u)));
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    wr32(m, a5 + 0x1D1Cu, a0);
    r->a[0] = a0;

out:
    /* 0x0CD394 rts */
    r->a[7] = sp + 4u;
}

/* ROM 0x0CD396: state 3 - the slide after the bounce. */
static void s_CD396(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1;

    /* 0x0CD396 move.b #$3,$1(a4) ; 0x0CD39C tst.w $c(a4) ; 0x0CD3A0 smi.b d0 ;
     * 0x0CD3A2 ext.w d0 ; 0x0CD3A4 add.w d0,d0 ; 0x0CD3A6 addq.w #$1,d0 ;
     * 0x0CD3A8 move.w d0,d1 ; 0x0CD3AA lsl.w #$4,d0 ; 0x0CD3AC add.w d1,d1 ;
     * 0x0CD3AE sub.w d1,d0 ; 0x0CD3B0 add.w d0,$8(a4) */
    wr8(m, a4 + 1u, 3u);
    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)(((int16_t)rd16(m, a4 + 0x0Cu) < 0) ? 0xFFFFu : 0u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)d0;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)d1);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - (uint16_t)d1);
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a4 + 0x08u, (uint16_t)(rd16(m, a4 + 0x08u) + (uint16_t)d0));

    /* 0x0CD3B4 move.w $e(a4),d0 ; 0x0CD3B8 add.w d0,$a(a4) ;
     * 0x0CD3BC asr.w #$4,d0 ; 0x0CD3BE sub.w d0,$e(a4) ;
     * 0x0CD3C2 asr.w #$1,d0 ; 0x0CD3C4 sub.w d0,$e(a4) */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu);
    r->d[0] = d0;
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + (uint16_t)d0));
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d0 >> 4);
    r->d[0] = d0;
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - (uint16_t)d0));
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d0 >> 1);
    r->d[0] = d0;
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - (uint16_t)d0));

    /* 0x0CD3C8 bsr.w $cd432 ; 0x0CD3CC tst.b (a4) ; 0x0CD3CE bmi.b $cd3fe */
    push_long(m, r, 0x000CD3CCu);
    s_CD432(m, r);
    if ((int8_t)rd8(m, a4) < 0)
        goto out;

    /* 0x0CD3D0 cmpi.w #$3b00,$a(a4) ; 0x0CD3D6 bge.b $cd3fa */
    if ((int16_t)rd16(m, a4 + 0x0Au) < (int16_t)0x3B00) {
        /* 0x0CD3D8 jsr $1338.l ; 0x0CD3DE andi.w #$3,d0 ; 0x0CD3E2 bne.b $cd3fa */
        push_long(m, r, 0x000CD3DEu);
        Ea_001338(m, r);
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 3u);
        r->d[0] = d0;
        if ((uint16_t)d0 == 0u) {
            /* 0x0CD3E4 clr.w $2(a4) ; 0x0CD3E8 move.l #$cd4c2,$4(a4) ;
             * 0x0CD3F0 bsr.w $cd404 ; 0x0CD3F4 sf.b $1(a4) ;
             * 0x0CD3F8 bra.b $cd3fe */
            wr16(m, a4 + 0x02u, 0u);
            wr32(m, a4 + 0x04u, 0x000CD4C2u);
            push_long(m, r, 0x000CD3F4u);
            s_CD404(m, r);
            wr8(m, a4 + 1u, 0u);
            goto tail;
        }
    }
    /* 0x0CD3FA bsr.w $cd42a */
    push_long(m, r, 0x000CD3FEu);
    s_CD42A(m, r);

tail:
    /* 0x0CD3FE bsr.w $cd462 ; 0x0CD402 rts */
    push_long(m, r, 0x000CD402u);
    s_CD462(m, r);
out:
    r->a[7] = sp + 4u;
}

int Ea_0CB22C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x0CB22C addq.w #$1,$1c4a(a5) ; 0x0CB230 move.w $1c4a(a5),d0 ;
     * 0x0CB234 ext.w d0 ; 0x0CB236 add.w d0,d0 ; 0x0CB238 add.w d0,d0 ;
     * 0x0CB23A lea.l $1b54.w,a0 ; 0x0CB23E move.l (a0,d0.w),d0 */
    wr16(m, a5 + 0x1C4Au, (uint16_t)(rd16(m, a5 + 0x1C4Au) + 1u));
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1C4Au);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(uint16_t)d0;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d0);
    r->d[0] = d0;
    r->a[0] = 0x00001B54u;
    d0 = rd32(m, 0x00001B54u + (uint32_t)(int16_t)(uint16_t)d0);

    /* 0x0CB242 addi.l #$10000,d0 ; 0x0CB248 asr.l #$5,d0 ;
     * 0x0CB24A mulu.w #$8f,d0 ; 0x0CB24E swap d0 ;
     * 0x0CB250 move.w d0,$1c5c(a5) */
    d0 += 0x00010000u;
    d0 = (uint32_t)((int32_t)d0 >> 5);
    d0 = (uint16_t)d0 * 0x008Fu;
    r->d[0] = d0;
    d0 = (d0 << 16) | (d0 >> 16);
    r->d[0] = d0;
    wr16(m, a5 + 0x1C5Cu, (uint16_t)d0);

    /* 0x0CB254 bsr.w $cb3dc ; 0x0CB258 bsr.w $cb7bc ; 0x0CB25C bsr.w $cb354 ;
     * 0x0CB260 bsr.w $cb52c ; 0x0CB264 bsr.w $cb6a4 ; 0x0CB268 bsr.w $cb7e2 ;
     * 0x0CB26C bsr.w $cb4c6 ; 0x0CB270 bsr.w $cb27a ; 0x0CB274 bsr.w $cd188 */
    push_long(m, r, 0x000CB258u);
    s_CB3DC(m, r);
    push_long(m, r, 0x000CB25Cu);
    s_CB7BC(m, r);
    push_long(m, r, 0x000CB260u);
    s_CB354(m, r);
    push_long(m, r, 0x000CB264u);
    Ea_0CB52C(m, r);
    push_long(m, r, 0x000CB268u);
    s_CB6A4(m, r);
    push_long(m, r, 0x000CB26Cu);
    s_CB7E2(m, r);
    push_long(m, r, 0x000CB270u);
    s_CB4C6(m, r);
    push_long(m, r, 0x000CB274u);
    s_CB27A(m, r);
    push_long(m, r, 0x000CB278u);
    s_CD188(m, r);

    /* 0x0CB278 rts */
    r->a[7] = sp + 4u;
    return 0;
}
