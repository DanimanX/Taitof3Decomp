/* ROM 0x017876: (re)initialise the player object passed as the stack
 * argument (A6 = 4(SP)): sets the record up (+0 colour/state bytes, +6/+A the
 * spawn position out of 0x17860/0x17862 indexed by +0x7A, copies it to the
 * previous x/y at +0x1A/+0x1E, clears the respawn flags A5+0x26E+idx,
 * A5+0x272+idx and A5-0x3294+idx, picks +0x12 = 0x191F, the tilt +0x6C out of
 * 0x1779C (0xFFFF while A5+0x203), the colour +0xE out of 0x179C4 and the
 * anim/sprite pointers +0x22/+0x32 out of 0x1773C/0x17740, then runs
 * 0x01BE54, 0x01B34E, 0x019714, the palette DMA 0x019852, 0x017868,
 * 0x0C97C8 and 0x017A26. d0-d3/a4/a6 are saved and restored. */
/* Stack fix: write movem saves in 017876/019852/0EA2BC/0C97C8, fix Line-A frame vector 0x0028, and keep r-> regs synced. */
#include "bb_auto.h"

/* 0x0AA0FC (no capture reaches it yet, not counted): sprite tile of the
 * active player A5+0xF6: D3 = stack word, tables 0x0AA14E and 0x0AA17E
 * (4-byte entries), then 0x0AFC24(D0 word, D1 word, D2 word). */
static void h_0AA0FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = 0x408000u;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d3 = r->d[3], sv_a1 = r->a[1];
    uint32_t d0, d1, d2, d3, a1;

    r->a[7] = sp - 0x14u;                      /* movem.l d0-d3/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_d3);
    wr32(m, r->a[7] + 16u, sv_a1);
    d3 = rd16(m, sp + 4u);                     /* 0x0AA100 move.w $18(a7),d3 */
    d1 = rd16(m, a5 + 0xF6u);                  /* 0x0AA104 */
    d1 = (d1 - 1u) & 0xFFFFu;                  /* 0x0AA108 subq.w #$1,d1 */
    d0 = rd16(m, 0xAA14Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d1) << 16; /* 0x0AA10A */
    d0 >>= 16;
    if (d1 == 0xFu && rd8(m, a5 + 0x6CF2u) != 0u) /* 0x0AA110-0x0AA11A */
        d0 = 0xF6u;
    a1 = 0xAA17Eu;                             /* 0x0AA120 lea.l $aa17e(pc),a1 */
    d1 = rd16(m, a5 + 0xF6u);                  /* 0x0AA124-0x0AA126 */
    d1 = ((d1 - 1u) & 0xFFFFu) << 3;           /* 0x0AA12A subq.w ; 0x0AA12C lsl.l #$3 */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0AA12E adda.w d1,a1 */
    d1 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 4u);      /* 0x0AA130 */
    d2 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 4u + 2u); /* 0x0AA134 */
    push_word(m, r, (uint16_t)d0);             /* 0x0AA138 */
    push_word(m, r, (uint16_t)d1);             /* 0x0AA13A */
    push_word(m, r, (uint16_t)d2);             /* 0x0AA13C */
    push_long(m, r, 0x0AA144u);                /* 0x0AA13E jsr $afc24.l */
    Bb_0AFC24(m, r);
    r->a[7] += 6u;                             /* 0x0AA144 lea.l $6(a7),a7 */
    r->d[0] = sv_d0;                           /* 0x0AA148 movem.l (a7)+,... */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                         /* rts */
}

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C). */
static void h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8);
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7);
    uint32_t frame_a6;

    wr32(m, sp - 8u, sv_d0);                   /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, sv_d1);
    r->d[0] = set_word(sv_d0, w0);
    r->d[1] = set_word(sv_d1, w1);

    r->a[7] = sp - 36u;
    frame_a6 = r->a[7];
    wr32(m, frame_a6 + 0x18u, 0x0001988Cu + (uint32_t)(int32_t)(int16_t)w1);
    wr32(m, frame_a6 + 0x14u, 0x00445000u + (uint32_t)(int32_t)(int16_t)w0);
    wr16(m, frame_a6 + 0x12u, 0x0020u);
    wr16(m, frame_a6 + 0x10u, 0x0004u);
    wr16(m, frame_a6 + 0x0Eu, 0x0004u);
    wr16(m, frame_a6 + 0x0Cu, 0x0004u);
    wr16(m, frame_a6 + 0x0Au, 0x0028u);        /* Line-A format 0 + vector 0x28 */
    wr32(m, frame_a6 + 0x06u, 0x00019882u);
    wr16(m, frame_a6 + 0x04u, (uint16_t)(r->sr & 0xFF00u));
    wr32(m, frame_a6 + 0x00u, sv_a6);          /* 0x0EA2BC link.w a6,#0 */
    r->a[6] = frame_a6;
    push_long(m, r, sv_a0);                    /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);
    r->a[0] = 0x00019882u;                     /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = set_word(r->d[0], 0x1Fu);        /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 */
    Bb_0ED85C(m, r);
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;
}

/* ROM 0x017868: latch the spawn x/y A5+0x1BA/0x1BE into A5+0x1B8/0x1BC. */
static void h_017868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = 0x408000u;
    wr16(m, a5 + 0x1B8u, rd16(m, a5 + 0x1BAu));   /* 0x017868 */
    wr16(m, a5 + 0x1BCu, rd16(m, a5 + 0x1BEu));   /* 0x01786E */
    r->a[7] += 4u;                                /* 0x017874 rts */
}

/* ROM 0x0C97C8: release the 4 effect records at A5-0x43B8 (0x40 apart). */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = r->a[5] - 0x43B8u;
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t d0 = 3u;

    r->a[7] = sp - 8u;                         /* 0x0C97C8 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7], sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    for (;;) {
        if (rd8(m, a0) & 0x80u) {                  /* 0x0C97D4 btst.b #7,(a0) */
            wr8(m, a0 + 0x36u, 0u);                /* 0x0C97DA clr.b $36(a0) */
            wr8(m, a0 + 0x31u, 1u);                /* 0x0C97DE move.b #$1,$31(a0) */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C97E4 */
        }
        a0 += 0x40u;                               /* 0x0C97EA */
        d0 = (d0 - 1u) & 0xFFFFu;                  /* 0x0C97EE dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = sv_d0;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                             /* 0x0C97F6 rts */
}

int Bb_017876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = 0x408000u, a6, a4;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d3 = r->d[3], sv_a4 = r->a[4], sv_a6 = r->a[6];
    uint32_t d0w, d2w;

    r->a[7] = sp - 0x18u;                       /* 0x017876 movem.l d0-d3/a4/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, sv_d0);
    wr32(m, r->a[7] + 0x04u, sv_d1);
    wr32(m, r->a[7] + 0x08u, sv_d2);
    wr32(m, r->a[7] + 0x0Cu, sv_d3);
    wr32(m, r->a[7] + 0x10u, sv_a4);
    wr32(m, r->a[7] + 0x14u, sv_a6);
    a6 = rd32(m, sp + 4u);                      /* 0x01787A movea.l $1c(a7),a6 */
    r->a[6] = a6;
    /* 0x01787E move.b #$84,(a6) */
    wr8(m, a6, 0x84u);
    /* 0x017882 bfextu $7a(a6){15:1},d2 : bit 0 of the word at +0x7A */
    d2 = rd16(m, a6 + 0x7Au) & 1u;
    /* 0x017888 bfins d2,(a6){6:1} : bit 1 of +0 */
    wr8(m, a6, (uint8_t)((rd8(m, a6) & ~0x02u) | ((d2 & 1u) << 1)));
    /* 0x01788C bfins d2,$3(a6){7:1} : bit 0 of +3 */
    wr8(m, a6 + 3u, (uint8_t)((rd8(m, a6 + 3u) & ~0x01u) | (d2 & 1u)));
    /* 0x017892 bset.b #$7,$1(a6) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));
    /* 0x017898 bclr.b #$6,$2(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u));
    /* 0x01789E st.b $50(a6) */
    wr8(m, a6 + 0x50u, 0xFFu);
    /* 0x0178A2 move.w $1b6(a5),$1b4(a5) */
    wr16(m, a5 + 0x1B4u, rd16(m, a5 + 0x1B6u));
    /* 0x0178A8 move.w $7a(a6),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a6 + 0x7Au);
    d0w = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x0178AC move.w $17860(pc,d0.w*4),$6(a6) */
    wr16(m, a6 + 0x06u, rd16(m, 0x17860u + d0w * 4u));
    /* 0x0178B2 move.w $17862(pc,d0.w*4),$a(a6) */
    wr16(m, a6 + 0x0Au, rd16(m, 0x17862u + d0w * 4u));
    /* 0x0178B8 move.l $6(a6),$1a(a6) ; 0x0178BE move.l $a(a6),$1e(a6) */
    wr32(m, a6 + 0x1Au, rd32(m, a6 + 0x06u));
    wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x0Au));
    /* 0x0178C4 move.b #$78,$26e(a5,d0.w) */
    wr8(m, a5 + 0x26Eu + d0, 0x78u);
    /* 0x0178CC bfextu $4001b4.l{12:2},d1 : bits 19-18 of the long at 0x4001B4 */
    d1 = (rd32(m, 0x4001B4u) >> 18) & 3u;
    /* 0x0178D4 addq.l #$1,d1 */
    d1 += 1u;
    /* 0x0178D6 move.b d1,$408272(d0.w) */
    wr8(m, 0x408272u + d0, (uint8_t)d1);
    /* 0x0178DE move.w $f8(a5),d1 ; 0x0178E2 cmp.w $1e2(a5),d1 ; 0x0178E6 bne.b */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 + 0xF8u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    if ((int16_t)(uint16_t)d1 == (int16_t)rd16(m, a5 + 0x1E2u)) {
        /* 0x0178E8 move.w $7a(a6),-(a7) ; 0x0178EC jsr $aa0fc */
        push_word(m, r, (uint16_t)rd16(m, a6 + 0x7Au));
        push_long(m, r, 0x0178F2u);
        h_0AA0FC(m, r);
        r->a[7] += 2u;                          /* 0x0178F2 adda.w #$2,a7 */
    }
    /* 0x0178F6 move.w $7a(a6),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a6 + 0x7Au);
    d0w = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x0178FA clr.b -$3294(a5,d0.w) */
    wr8(m, a5 - 0x3294u + d0, 0u);
    /* 0x017900 move.l $179bc(pc,d0.w*4),$7c(a6) */
    wr32(m, a6 + 0x7Cu, rd32(m, 0x179BCu + d0w * 4u));
    /* 0x017908 move.w #$191f,$18(a6) */
    wr16(m, a6 + 0x18u, 0x191Fu);
    /* 0x01790E move.w $6e(a6),d2 ; 0x017912 add.w $66(a6),d2 */
    d2 = (uint16_t)(rd16(m, a6 + 0x6Eu) + rd16(m, a6 + 0x66u));
    d2w = (uint32_t)(int32_t)(int16_t)(uint16_t)d2;
    /* 0x017916 tst.b $203(a5) ; 0x01791A beq.b 0x17924 */
    if (rd8(m, a5 + 0x203u) != 0u) {
        /* 0x01791C move.w #$ffff,$6c(a6) */
        wr16(m, a6 + 0x6Cu, 0xFFFFu);
    } else {
        /* 0x017924 move.w $1779c(pc,d2.w*2),$6c(a6) */
        wr16(m, a6 + 0x6Cu, rd16(m, 0x1779Cu + d2w * 2u));
    }
    /* 0x01792E move.w $7a(a6),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a6 + 0x7Au);
    d0w = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x017932 move.b $179c4(pc,d0.w),$e(a6) */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x179C4u + d0w));
    /* 0x01793A movea.l $1773c(pc,d2.w*8),a4 */
    a4 = rd32(m, 0x1773Cu + d2w * 8u);
    /* 0x017940 move.l $17740(pc,d2.w*8),$22(a6) */
    wr32(m, a6 + 0x22u, rd32(m, 0x17740u + d2w * 8u));
    /* 0x017948 adda.w #$4,a4 ; 0x01794C move.l a4,$32(a6) */
    a4 += 4u;
    wr32(m, a6 + 0x32u, a4);
    r->d[0] = d0;
    r->d[2] = d2;
    r->a[4] = a4;
    /* 0x017950 pea.l (a6) ; 0x017952 move.w #$1,-(a7) ; 0x017956 jsr $1be54 */
    push_long(m, r, a6);
    push_word(m, r, 1u);
    push_long(m, r, 0x01795Cu);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x01795C adda.w #$6,a7 */
    /* 0x017960 pea.l (a6) ; 0x017962 jsr $1b34e */
    push_long(m, r, a6);
    push_long(m, r, 0x017968u);
    if (Bb_01B34E(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x017968 adda.w #$4,a7 */
    /* 0x01796C bsr.w $19714 */
    push_long(m, r, 0x017970u);
    if (Bb_019714(m, r) < 0)
        return -1;
    /* 0x017970-0x017990: clear the per-player fields A5+0x24A/0x252/0x25A/
     * 0x262/0x276 */
    wr8(m, a5 + 0x24Au + d0, 0u);
    wr8(m, a5 + 0x252u + d0, 0u);
    wr8(m, a5 + 0x25Au + d0, 0u);
    wr8(m, a5 + 0x262u + d0, 0u);
    wr8(m, a5 + 0x276u + d0, 0u);
    /* 0x017998 bclr.b d0,$6a62(a5) */
    wr8(m, a5 + 0x6A62u,
        (uint8_t)(rd8(m, a5 + 0x6A62u) & ~(1u << (d0 & 7u))));
    /* 0x01799C move.w d0,-(a7) ; 0x01799E move.w d2,-(a7) ; 0x0179A0 bsr.w $19852 */
    push_word(m, r, (uint16_t)d0);
    push_word(m, r, (uint16_t)d2);
    push_long(m, r, 0x0179A4u);
    h_019852(m, r);
    r->a[7] += 4u;                              /* 0x0179A4 adda.w #$4,a7 */
    /* 0x0179A8 bsr.w $17868 */
    push_long(m, r, 0x0179ACu);
    h_017868(m, r);
    /* 0x0179AC jsr $c97c8 */
    push_long(m, r, 0x0179B2u);
    h_0C97C8(m, r);
    /* 0x0179B2 bsr.w $17a26 */
    push_long(m, r, 0x0179B6u);
    if (Bb_017A26(m, r) < 0)
        return -1;
    /* 0x0179B6 movem.l (a7)+,d0-d3/a4/a6 */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[4] = sv_a4;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                          /* 0x0179BA rts */
    return 0;
}
