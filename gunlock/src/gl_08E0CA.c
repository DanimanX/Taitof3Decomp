/* ROM 0x08E0CA: spawns the four pieces of A4's hit/damage burst: up to three
 * 0x03A606 slots (type 0x4E, offsets +0, +0x500, -0x140 in x; the first one
 * also plays effect 0x32 through 0x0B562A) and one type 0x4C slot straight
 * below (y - 0x6400); then seeds A4+0x120 through 0x030884 and sets
 * A4+0x22E = 2. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy one length-prefixed packet from the A5+0x7122 FIFO into
 * the (A1,D1)&0x3FF sound DPRAM ring. Called with the return address pushed. */
static void sub_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t d0, d1;

    d0 = rd8(m, a2);                                   /* 0x0B55EA lea.l $7122(a5),a2 ; 0x0B55EE moveq #0,d0 ; 0x0B55F0 move.b (a2)+,d0 */
    a2 += 1u;
    d1 = r->d[1];
    wr8(m, r->a[1] + (uint32_t)(int16_t)(d1 & 0xFFFFu), (uint8_t)d0); /* 0x0B55F2 move.b d0,(a1,d1.w) */
    d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu);   /* 0x0B55F6 subq.w #$1,d0 ; 0x0B55F8 bra.b $b55fe */
    for (;;) {
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu); /* 0x0B55FE addq.w #$1,d1 */
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x03FFu);      /* 0x0B5600 andi.w #$3ff,d1 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu); /* 0x0B5604 dbra d0,$b55fa */
        if ((d0 & 0xFFFFu) == 0xFFFFu)
            break;
        wr8(m, r->a[1] + (uint32_t)(int16_t)(d1 & 0xFFFFu), rd8(m, a2)); /* 0x0B55FA move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;                                     /* 0x0B5608 rts */
}

/* ROM 0x0B574E: sound command handler, script type 2 (the one the captured
 * scene plays): queues a 0x058F packet (only if the byte at A5+0x7075+index is
 * set), 0x068D and 0x068E, then rewrites that byte from script[6]. */
static void sub_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2, idx;
    uint32_t d0;
    uint16_t d0w;
    uint8_t b;

    d0 = rd8(m, a0);                                   /* 0x0B574E moveq #0,d0 ; 0x0B5750 move.b (a0),d0 */
    d0w = (uint16_t)((d0 & 0xFFu) - 1u);               /* 0x0B5752 subi.w #$1,d0 */
    d0w = (uint16_t)(d0w << 3);                        /* 0x0B5756 asl.w #$3,d0 */
    d0w = (uint16_t)(((d0w & 0xFF00u)) | (((d0w & 0xFFu) + rd8(m, a0 + 2u)) & 0xFFu)); /* 0x0B5758 add.b $2(a0),d0 */
    idx = (uint32_t)(int32_t)(int16_t)d0w;
    push_long(m, r, r->a[5] + 0x7075u + idx);          /* 0x0B575C pea.l $7075(a5,d0.w) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x7075u + idx); /* 0x0B5762 move.b $7075(a5,d0.w),d0 */
    if ((uint8_t)r->d[0] != 0u) {                      /* 0x0B5768 beq.b $b577e */
        a2 = r->a[5] + 0x7122u;                        /* 0x0B576A lea.l $7122(a5),a2 */
        wr16(m, a2, 0x058Fu);                          /* 0x0B576E move.w #$58f,(a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                   /* 0x0B5772 move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));              /* 0x0B5774 move.b $2(a0),(a2)+ */
        wr8(m, a2 + 4u, (uint8_t)r->d[0]);             /* 0x0B5778 move.b d0,(a2)+ */
        push_long(m, r, 0x0B577Eu);                    /* 0x0B577A bsr.w $b55ea */
        sub_0B55EA(m, r);
    }
    a2 = r->a[5] + 0x7122u;                            /* 0x0B577E lea.l $7122(a5),a2 */
    wr16(m, a2, 0x068Du);                              /* 0x0B5782 move.w #$68d,(a2)+ */
    b = rd8(m, a0);                                    /* 0x0B5786 move.b (a0),(a2)+ */
    wr8(m, a2 + 2u, b);
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));                  /* 0x0B5788 move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, rd8(m, a0 + 3u));                  /* 0x0B578C move.b $3(a0),(a2)+ */
    wr8(m, a2 + 5u, rd8(m, a0 + 4u));                  /* 0x0B5790 move.b $4(a0),(a2)+ */
    push_long(m, r, 0x0B5798u);                        /* 0x0B5794 bsr.w $b55ea */
    sub_0B55EA(m, r);

    a2 = r->a[5] + 0x7122u;                            /* 0x0B5798 lea.l $7122(a5),a2 */
    wr16(m, a2, 0x068Eu);                              /* 0x0B579C move.w #$68e,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                       /* 0x0B57A0 move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));                  /* 0x0B57A2 move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, rd8(m, a0 + 5u));                  /* 0x0B57A6 move.b $5(a0),(a2)+ */
    wr8(m, a2 + 5u, rd8(m, a0 + 1u));                  /* 0x0B57AA move.b $1(a0),(a2)+ */
    push_long(m, r, 0x0B57B2u);                        /* 0x0B57AE bsr.w $b55ea */
    sub_0B55EA(m, r);

    r->a[2] = rd32(m, r->a[7]);                        /* 0x0B57B2 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));                  /* 0x0B57B4 move.b $5(a0),(a2) */
    r->a[7] += 4u;                                     /* 0x0B57B8 rts (pops the caller's jsr) */
}

/* ROM 0x0B57BA: sound command handler 3: copy script[1] bytes straight into
 * the (A1,D1)&0x3FF DPRAM ring (no length byte). */
static void sub_0B57BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w;

    d0w = rd8(m, a0);                                  /* 0x0B57BA moveq #$0,d0 ; 0x0B57BC move.b (a0)+,d0 */
    a0 += 1u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    d1w = (uint16_t)r->d[1];
    for (;;) {
        d0w = (uint16_t)(d0w - 1u);                    /* 0x0B57BE bra.b $b57ca ; 0x0B57CA dbra d0,$b57c0 */
        if (d0w == 0xFFFFu)
            break;
        wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, rd8(m, a0)); /* 0x0B57C0 move.b (a0)+,(a1,d1.w) */
        a0 += 1u;
        d1w = (uint16_t)(d1w + 1u);                    /* 0x0B57C4 addq.w #$1,d1 */
        d1w = (uint16_t)(d1w & 0x03FFu);               /* 0x0B57C6 andi.w #$3ff,d1 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0B57CE rts (pops the caller's jsr) */
}

/* ROM 0x0B5644: sound driver command dispatch. D0.w is the script slot; the
 * pointer table at (A5+0x709C) leads to the script, whose first byte picks a
 * handler through the word table at 0x0B568E. Only handler 2 (0x0B574E) is
 * reached by the captures; the others (0x0B5698/0x0B570A/0x0B57BA/0x0B57D0)
 * are not. */
static int sub_0B5644(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d2;
    uint16_t arg, lnk;
    int16_t lim;

    r->a[7] = sp - 24u;                                /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    arg = rd16(m, sp + 4u);                            /* 0x0B564E move.w $1c(a7),d0 (frame is 24 bytes + the return address) */
    if ((int8_t)rd8(m, a5 + 0x70A0u) != 0)             /* 0x0B5648 tst.b $70a0(a5) ; 0x0B564C bne.b $b5688 */
        goto restore;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | arg;
    if ((int16_t)arg < 0)                              /* 0x0B5652 bmi.b $b5688 */
        goto restore;
    d2 = 0u;
    d2 = (d2 & 0xFFFF0000u) | rd16(m, 0x00B5EB4u);     /* 0x0B5654 move.w $b5eb4.l,d2 */
    lim = (int16_t)(uint16_t)d2;
    if ((int16_t)arg > lim)                            /* 0x0B565A cmp.w d2,d0 ; 0x0B565C bgt.b $b5688 */
        goto restore;

    r->a[1] = 0x00C00000u;                             /* 0x0B565E lea.l $c00000.l,a1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[1] + 0x480u) >> 1); /* 0x0B5664 move.w $480(a1),d1 ; 0x0B5668 lsr.w #$1,d1 */
    r->a[0] = rd32(m, a5 + 0x709Cu);                   /* 0x0B566A movea.l $709c(a5),a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)arg * 4u); /* 0x0B566E movea.l (a0,d0.w*4),a0 */
    r->d[0] = 0u;                                      /* 0x0B5672 moveq #$0,d0 */
    d0 = rd8(m, r->a[0]);                              /* 0x0B5674 move.b (a0)+,d0 */
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    lnk = rd16(m, 0x000B568Eu + (uint32_t)(uint16_t)d0 * 2u); /* 0x0B5676 move.w $b568e(pc,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | lnk;
    push_long(m, r, 0x0B5682u);                        /* 0x0B567E jsr pushes the return address */
    if (lnk == 0x00C0u) {                              /* 0x0B567E jsr $b568e(pc,d0.w) -> 0x0B574E */
        sub_0B574E(m, r);
    } else if (lnk == 0x012Cu) {                       /* 0x0B567E jsr $b568e(pc,d0.w) -> 0x0B57BA */
        sub_0B57BA(m, r);
    } else {
        return -1;                                     /* other handlers (no capture reaches them yet, not counted) */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(((uint16_t)r->d[1] + (uint16_t)r->d[1]) & 0xFFFFu); /* 0x0B5682 add.w d1,d1 */
    wr16(m, r->a[1] + 0x480u, (uint16_t)r->d[1]);      /* 0x0B5684 move.w d1,$480(a1) */

restore:
    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                 /* 0x0B568C rts */
    return 0;
}

/* ROM 0x0B562A: sound/flow gate; the deep path falls through into 0x0B5644. */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0)              /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
        goto deep;
    if ((int8_t)rd8(m, a5 - 0x5D50u) == 0) {           /* 0x0B5630 tst.b -$5d50(a5) ; beq.b $b563c */
        r->a[7] += 4u;                                 /* 0x0B563C rts */
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x5CF7u) != 0)             /* 0x0B5636 tst.b -$5cf7(a5) ; bne.b $b563e */
        goto deep;
    r->a[7] += 4u;                                     /* 0x0B563C rts */
    return 0;
deep:
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {            /* 0x0B563E tst.b -$7f5c(a5) ; bmi.b $b563c */
        r->a[7] += 4u;                                 /* 0x0B563C rts */
        return 0;
    }
    return sub_0B5644(m, r);                           /* 0x0B5644 fall-through */
}

/* ROM 0x03A606: allocate one 0x80-byte object slot (48 of them, forward from
 * 0x41C608 or backward from 0x41DE08 depending on the byte at A5+0x620D) and
 * seed it with D3 (type), the ROM table 0x394B4[type], D0-D2, D4 and zeros.
 * A1 = slot or 0. Called with the return address already pushed. */
static void alloc_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    int found = 0;

    push_long(m, r, r->d[7]);                          /* 0x03A606 move.l d7,-(a7) */
    wr8(m, a5 + 0x620Du, (uint8_t)~rd8(m, a5 + 0x620Du)); /* 0x03A608 not.b $620d(a5) */

    if ((int8_t)rd8(m, a5 + 0x620Du) < 0) {            /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                              /* 0x03A62C lea.l $41de08.l,a1 */
        d7 = 0x002Fu;                                  /* 0x03A632 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x80u;                               /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) {                   /* 0x03A63A tst.w (a1) ; beq.b $3a64a */
                found = 1;
                break;
            }
            d7 = (uint16_t)(d7 - 1u);                  /* 0x03A63E dbra d7,$3a636 */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x0041C608u;                              /* 0x03A60E lea.l $41c608.l,a1 */
        d7 = 0x002Fu;                                  /* 0x03A614 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) {                   /* 0x03A618 tst.w (a1) ; beq.b $3a64a */
                found = 1;
                break;
            }
            a1 += 0x80u;                               /* 0x03A61C lea.l $80(a1),a1 */
            d7 = (uint16_t)(d7 - 1u);                  /* 0x03A620 dbra d7,$3a618 */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);                    /* 0x03A624/0x03A642 move.l (a7)+,d7 */
        r->a[7] += 4u;
        r->a[1] = 0u;                                  /* 0x03A626/0x03A644 suba.l a1,a1 */
        r->a[7] += 4u;                                 /* 0x03A628/0x03A648 rts */
        return;
    }
    wr16(m, a1 + 0x00u, (uint16_t)r->d[3]);            /* 0x03A64A move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x394B4u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A64C move.l $ee66(a16,d3.w*4),$4(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);                      /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                      /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                           /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                           /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                           /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                      /* 0x03A66A move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                      /* 0x03A670 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                        /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                      /* 0x03A678 tst.l a1 */
    r->a[7] += 4u;                                     /* 0x03A67A rts */
}

int Gl_08E0CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x08E0CA movem.l $8(a4),d0-d2 ; 0x08E0D0..0x08E0E0 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x01EEu); /* 0x08E0D0 move.w $1ee(a4),d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3];    /* 0x08E0D4 ext.l d3 */
    r->d[3] = r->d[3] << 8;                                    /* 0x08E0D6 lsl.l #$8,d3 */
    r->d[3] = r->d[3] - 0x6400u;                               /* 0x08E0D8 subi.l #$6400,d3 */
    r->d[1] = r->d[1] + r->d[3];                               /* 0x08E0DE add.l d3,d1 */
    r->d[2] = r->d[2] - 0x200u;                                /* 0x08E0E0 subi.l #$200,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x004Eu;               /* 0x08E0E6 move.w #$4e,d3 */
    r->d[4] = (r->d[2] >> 8) & 0xFFFFu;                        /* 0x08E0EA move.l d2,d4 ; asr.l #8 ; andi.l #$ffff */
    push_long(m, r, 0x08E0FAu);                                /* 0x08E0F4 jsr $3a606.l */
    alloc_03A606(m, r);
    if (r->a[1] != 0u) {                                       /* 0x08E0FA beq.b $8e114 */
        wr32(m, r->a[1] + 0x18u, 0u);                          /* 0x08E0FC clr.l $18(a1) */
        wr32(m, r->a[1] + 0x1Cu, 0u);                          /* 0x08E100 clr.l $1c(a1) */
        wr32(m, r->a[1] + 0x20u, 0u);                          /* 0x08E104 clr.l $20(a1) */
        push_word(m, r, 0x0032u);                              /* 0x08E108 move.w #$32,-(a7) */
        push_long(m, r, 0x08E112u);                            /* 0x08E10C jsr $b562a.l */
        if (sub_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                         /* 0x08E112 addq.l #$2,a7 */
    }

    /* 0x08E114 movem.l $8(a4),d0-d2 ; 0x08E11A..0x08E130 */
    r->d[0] = rd32(m, a4 + 0x08u) + 0x00000500u;               /* 0x08E11A addi.l #$500,d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x01EEu); /* 0x08E120 move.w $1ee(a4),d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3];    /* 0x08E124 ext.l d3 */
    r->d[3] = r->d[3] << 7;                                    /* 0x08E126 lsl.l #$7,d3 */
    r->d[3] = r->d[3] - 0x6400u;                               /* 0x08E128 subi.l #$6400,d3 */
    r->d[1] = r->d[1] + r->d[3];                               /* 0x08E12E add.l d3,d1 */
    r->d[2] = r->d[2] - 0x300u;                                /* 0x08E130 subi.l #$300,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x004Eu;               /* 0x08E136 move.w #$4e,d3 */
    r->d[4] = (r->d[2] >> 8) & 0xFFFFu;                        /* 0x08E13A..0x08E13E */
    push_long(m, r, 0x08E14Au);                                /* 0x08E144 jsr $3a606.l */
    alloc_03A606(m, r);
    if (r->a[1] != 0u) {                                       /* 0x08E14A beq.b $8e158 */
        wr32(m, r->a[1] + 0x18u, 0u);                          /* 0x08E14C clr.l $18(a1) */
        wr32(m, r->a[1] + 0x1Cu, 0u);                          /* 0x08E150 clr.l $1c(a1) */
        wr32(m, r->a[1] + 0x20u, 0u);                          /* 0x08E154 clr.l $20(a1) */
    }

    /* 0x08E158 movem.l $8(a4),d0-d2 ; 0x08E15E..0x08E174 */
    r->d[0] = rd32(m, a4 + 0x08u) - 0x00000140u;               /* 0x08E15E subi.l #$140,d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x01EEu); /* 0x08E164 move.w $1ee(a4),d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3];    /* 0x08E168 ext.l d3 */
    r->d[3] = r->d[3] << 7;                                    /* 0x08E16A lsl.l #$7,d3 */
    r->d[3] = r->d[3] - 0x6400u;                               /* 0x08E16C subi.l #$6400,d3 */
    r->d[1] = r->d[1] + r->d[3];                               /* 0x08E172 add.l d3,d1 */
    r->d[2] = r->d[2] - 0x300u;                                /* 0x08E174 subi.l #$300,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x004Eu;               /* 0x08E17A move.w #$4e,d3 */
    r->d[4] = (r->d[2] >> 8) & 0xFFFFu;                        /* 0x08E17E..0x08E182 */
    push_long(m, r, 0x08E18Eu);                                /* 0x08E188 jsr $3a606.l */
    alloc_03A606(m, r);
    if (r->a[1] != 0u) {                                       /* 0x08E18E beq.b $8e19c */
        wr32(m, r->a[1] + 0x18u, 0u);                          /* 0x08E190 clr.l $18(a1) */
        wr32(m, r->a[1] + 0x1Cu, 0u);                          /* 0x08E194 clr.l $1c(a1) */
        wr32(m, r->a[1] + 0x20u, 0u);                          /* 0x08E198 clr.l $20(a1) */
    }

    /* 0x08E19C movem.l $8(a4),d0-d2 ; 0x08E1A2..0x08E1AE */
    r->d[0] = rd32(m, a4 + 0x08u);                             /* 0x08E1A2 subi.l #$0,d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x6400u;                   /* 0x08E1A8 subi.l #$6400,d1 */
    r->d[2] = rd32(m, a4 + 0x10u) - 0x200u;                    /* 0x08E1AE subi.l #$200,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x004Cu;               /* 0x08E1B4 move.w #$4c,d3 */
    r->d[4] = (rd32(m, a4 + 0x10u) >> 8) & 0xFFFFu;            /* 0x08E1B8 move.l $10(a4),d4 ; asr.l #8 ; andi.l #$ffff */
    push_long(m, r, 0x08E1CAu);                                /* 0x08E1C4 jsr $3a606.l */
    alloc_03A606(m, r);
    if (r->a[1] != 0u) {                                       /* 0x08E1CA beq.b $8e1d8 */
        wr32(m, r->a[1] + 0x18u, 0u);                          /* 0x08E1CC clr.l $18(a1) */
        wr32(m, r->a[1] + 0x1Cu, 0u);                          /* 0x08E1D0 clr.l $1c(a1) */
        wr32(m, r->a[1] + 0x20u, 0u);                          /* 0x08E1D4 clr.l $20(a1) */
    }

    r->a[0] = a4 + 0x0120u;                                    /* 0x08E1D8 lea.l $120(a4),a0 */
    push_long(m, r, 0x08E1E2u);                                /* 0x08E1DC jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x022Eu, 2u);                                 /* 0x08E1E2 move.w #$2,$22e(a4) */
    r->a[7] += 4u;                                             /* 0x08E1E8 rts */
    return 0;
}
