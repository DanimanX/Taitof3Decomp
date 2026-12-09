/* ROM 0x07A378: advance the object at A4 along its own path field
 * (A4+0x64 += A4+0x68, wrapped into 0..0x60000), project the two longs at
 * A4+0x08 with 0x29B76, then depth-sort the result with 0x2BF90, and return
 * only if both projected coordinates stay inside +-0x100. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x025A0E / 0x025A82 / 0x025AF6 / 0x025B6A: is the projected point
 * (D0,D1) already covered by all four cells of the sprite grid at BASE?  The
 * 16-bit yaw byte at A5-scale_off scales D0/D1, the scroll words at
 * A5-scroll_off / A5-(scroll_off-2) bias the cell, and the last tst.w leaves
 * Z=0 ("occupied") in NZ.  D0/D1/D2 are left in the state the ROM returns. */
static int sGl_025A0E(const f3mem_t *m, f3regs_t *r, uint32_t base,
                      uint32_t scale_off, uint32_t scroll_off)
{
    uint8_t scale_b = rd8(m, r->a[5] - scale_off);       /* 0x025A0E move.b -$7f34(a5),d2 */
    uint16_t d0w, d1w, d2w;
    int nz = 1;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;         /* 0x025A12 beq */
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b); /* 0x025A18 neg.w ; 0x025A1A addi.w #$100 */
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8); /* 0x025A1E muls.w ; 0x025A20 asr.l #$8 */
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8); /* 0x025A22 ; 0x025A24 */
    }

    d0w = (uint16_t)((uint16_t)r->d[0] + 0x0068u);       /* 0x025A26 addi.w #$68,d0 */
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0098u);       /* 0x025A2A addi.w #$98,d1 */
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - scroll_off)) << 4) & 0x1F00u); /* 0x025A2E..0x025A34 */
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - (scroll_off - 2u)))) >> 2)
                     & 0x00FCu);                          /* 0x025A38..0x025A3E */

    r->a[2] = base;                                      /* 0x025A42 lea.l $610000.l,a2 */

    d2w = (uint16_t)(d0w + d1w);                         /* 0x025A44..0x025A4A */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) { /* 0x025A4C tst.w ; 0x025A50 beq */
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);              /* 0x025A52 / 0x025A54 */
    d2w = (uint16_t)(d0w + d1w);                         /* 0x025A58 / 0x025A5A */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) { /* 0x025A5C / 0x025A60 */
        nz = 0;
        goto done;
    }
    d0w = (uint16_t)((d0w + 0x0100u) & 0x1F00u);         /* 0x025A62 / 0x025A66 */
    d2w = (uint16_t)(d0w + d1w);                         /* 0x025A6A / 0x025A6C */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) { /* 0x025A6E / 0x025A72 */
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);              /* 0x025A74 / 0x025A76 */
    d0w = (uint16_t)(d0w + d1w);                         /* 0x025A7A */
    nz = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u; /* 0x025A7C tst.w */

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                       /* 0x025A80 / 0x025AF4 / ... rts */
    return nz;
}

/* ROM 0x02C014 / 0x02C046 / 0x02C078 / 0x02C0AA: queue the 20-byte 0x3247C
 * sprite entry {0, pattern byte from the 0x2EE74 table at D7, D3, D0, D1, D5,
 * A0} on the list at A5+queue_off, unless the write pointer already reached
 * LIMIT.  The counters at A5+counter_off are bumped. */
static void sGl_02C014(const f3mem_t *m, f3regs_t *r, uint32_t queue_off,
                       uint32_t counter_off, uint32_t limit)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + queue_off);               /* 0x02C014 movea.l $138e(a5),a1 */
    uint8_t d4b;

    r->a[1] = a1;
    if (a1 >= limit) {                                   /* 0x02C018 cmpa.l #$409894,a1 ; 0x02C01E bcc */
        r->a[7] += 4u;                                   /* 0x02C0DC rts */
        return;
    }
    wr16(m, a5 + counter_off,
         (uint16_t)(rd16(m, a5 + counter_off) + 1u));    /* 0x02C022 addq.w #$1,$1392(a5) */
    wr16(m, a1, 0u);                                     /* 0x02C026 clr.w (a1)+ */
    a1 += 2u;
    d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[7]); /* 0x02C028 move.b */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    wr16(m, a1, (uint16_t)r->d[4]);                      /* 0x02C02E move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                      /* 0x02C030 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                      /* 0x02C032 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                      /* 0x02C034 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                      /* 0x02C036 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                /* 0x02C038 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                            /* 0x02C03A move.l #$3247c,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + queue_off, a1);                         /* 0x02C040 move.l a1,$138e(a5) */
    r->a[7] += 4u;                                       /* 0x02C044 rts */
}

/* ROM 0x02BF90: depth-sort the projected point (D0,D1,D2) of the object at A4
 * against the 8-byte layer list at A5+0x45CC (A5+0x45CA = entry count, -1
 * ends it).  Each entry is {long depth, word sprite-bank index, word divisor};
 * the first entry with |D2-depth| < 0xC000 selects the bank (D3 += 0x40 per
 * skipped entry), divides by its divisor, probes the bank's sprite grid
 * (0x25A0E/25A82/25AF6/25B6A) and, when the grid is full, queues the entry
 * with the matching writer (0x2C014/2C046/2C078/2C0AA). */
static int sGl_02BF90(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t kScale[4]  = { 0x7F34u, 0x7F32u, 0x7F30u, 0x7F2Eu };
    static const uint32_t kScroll[4] = { 0x46F2u, 0x44F2u, 0x42F2u, 0x40F2u };
    static const uint32_t kSpr[4]    = { 0x610000u, 0x612000u, 0x614000u, 0x616000u };
    static const uint32_t kQueue[4]  = { 0x138Eu, 0x1D9Au, 0x27A6u, 0x31B2u };
    static const uint32_t kCount[4]  = { 0x1392u, 0x1D9Eu, 0x27AAu, 0x31B6u };
    static const uint32_t kLimit[4]  = { 0x409894u, 0x40A2A0u, 0x40ACACu, 0x40B6B8u };
    uint32_t a5 = r->a[5];
    uint32_t a2;
    uint32_t sp2;
    uint16_t d3w = (uint16_t)(rd16(m, r->a[4] + 2u) & 0x0001u); /* 0x02BF90 move.w $2(a4),d3 */
    uint16_t d6w, d2w;
    int nz;

    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;             /* 0x02BF94 andi.w #1,d3 */
    if ((uint16_t)r->d[3] != rd16(m, a5 - 0x7F62u)) {     /* 0x02BF98 cmp.w -$7f62(a5),d3 */
        r->a[7] += 4u;                                   /* 0x02BF9C bne.w $2c0dc / rts */
        return 0;
    }

    r->d[0] -= rd32(m, a5 - 0x2968u);                    /* 0x02BFA0 sub.l -$2968(a5),d0 */
    r->d[3] = 0u;                                        /* 0x02BFA4 moveq #$0,d3 */
    d6w = rd16(m, a5 + 0x45CAu);                         /* 0x02BFA6 move.w $45ca(a5),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    if ((int16_t)d6w < 0) {                              /* 0x02BFAA bmi.w $2c0dc */
        r->a[7] += 4u;                                   /* 0x02C0DC rts */
        return 0;
    }

    a2 = a5 + 0x45CCu;                                   /* 0x02BFAE lea.l $45cc(a5),a2 */
    for (;;) {
        r->d[7] = r->d[2] - rd32(m, a2);                 /* 0x02BFB2 move.l d2,d7 ; 0x02BFB4 sub.l (a2),d7 */
        r->d[7] += 0x0000C000u;                          /* 0x02BFB6 addi.l #$c000,d7 */
        if (r->d[7] < 0x0000C000u) {                     /* 0x02BFBC cmpi.l #$c000 ; 0x02BFC2 bcs */
            /* 0x02BFD2 movem.l d0-d2/a2,-(a7) */
            sp2 = r->a[7] - 16u;
            r->a[7] = sp2;
            wr32(m, sp2, r->d[0]);
            wr32(m, sp2 + 4u, r->d[1]);
            wr32(m, sp2 + 8u, r->d[2]);
            wr32(m, sp2 + 12u, a2);

            r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, a2 + 0x06u); /* 0x02BFD6 move.w $6(a2),d7 */
            r->d[0] = divs_w(r->d[0], (int16_t)(uint16_t)r->d[7]);    /* 0x02BFDA divs.w d7,d0 */
            r->d[1] = divs_w(r->d[1], (int16_t)(uint16_t)r->d[7]);    /* 0x02BFDC divs.w d7,d1 */
            d2w = rd16(m, a2 + 0x04u);                   /* 0x02BFDE move.w $4(a2),d2 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;

            /* 0x02BFE2 movem.w d0-d2,-(a7) */
            r->a[7] = sp2 - 6u;
            wr16(m, sp2 - 6u, (uint16_t)r->d[0]);
            wr16(m, sp2 - 4u, (uint16_t)r->d[1]);
            wr16(m, sp2 - 2u, (uint16_t)r->d[2]);

            push_long(m, r, 0x0002BFECu);                /* 0x02BFE6 jsr ([$3bce4,pc,d2.w*4]) */
            nz = sGl_025A0E(m, r, kSpr[(uint16_t)r->d[2] & 3u],
                            kScale[(uint16_t)r->d[2] & 3u],
                            kScroll[(uint16_t)r->d[2] & 3u]);
            if (nz != 0) {                               /* 0x02BFEC bne.b $2bff6 */
                /* 0x02BFF6 movem.w (a7)+,d0-d2 ; 0x02BFFA lea $10(a7),a7 ;
                 * 0x02BFFE jmp ([$2c004,pc,d2.w*4]) */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, sp2 - 6u);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, sp2 - 4u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, sp2 - 2u);
                r->a[7] = sp2 + 16u;
                sGl_02C014(m, r, kQueue[(uint16_t)r->d[2] & 3u],
                           kCount[(uint16_t)r->d[2] & 3u],
                           kLimit[(uint16_t)r->d[2] & 3u]);
                return 0;
            }
            /* 0x02BFEE addq.l #$6,a7 ; 0x02BFF0 movem.l (a7)+,d0-d2/a2 */
            r->d[0] = rd32(m, sp2);
            r->d[1] = rd32(m, sp2 + 4u);
            r->d[2] = rd32(m, sp2 + 8u);
            a2 = rd32(m, sp2 + 12u);
            r->a[2] = a2;
            r->a[7] = sp2 + 16u;
            /* 0x02BFF4 bra.b $2bfc4 */
        }
        /* 0x02BFC4 next layer entry */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 0x0040u);
        a2 += 8u;                                        /* 0x02BFC8 addq.l #$8,a2 */
        r->a[2] = a2;
        d6w = (uint16_t)((uint16_t)r->d[6] - 1u);        /* 0x02BFCA dbra d6,$2bfb2 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
        if (d6w == 0xFFFFu) {
            r->a[7] += 4u;                               /* 0x02BFCE bra.w $2c0dc / rts */
            return 0;
        }
    }
}

int Gl_07A378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint16_t w;

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x07A378 addq.w #$1,$60(a4) */

    d0 = rd32(m, a4 + 0x64u) + rd32(m, a4 + 0x68u);      /* 0x07A37C / 0x07A380 */
    if ((int32_t)d0 < 0) {                               /* 0x07A384 bmi.b $7a396 */
        d0 += 0x00060000u;                               /* 0x07A396 addi.l #$60000,d0 */
    } else if (d0 >= 0x00060000u) {                      /* 0x07A386 cmpi.l #$60000 ; 0x07A38C bcs */
        d0 -= 0x00060000u;                               /* 0x07A38E subi.l #$60000,d0 */
    }
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, d0);                             /* 0x07A39C move.l d0,$64(a4) */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07A3A0 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A3A4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->a[0] = 0x000C2768u;                               /* 0x07A3AA lea $c2768.l,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(d0 >> 16); /* 0x07A3B0 move.w $64(a4),d5 (high word of the long) */

    push_long(m, r, 0x0007A3BAu);                        /* 0x07A3B4 jsr $29b76.l */
    if (Gl_029B76(m, r) < 0)
        return -1;

    w = (uint16_t)r->d[0];                               /* 0x07A3BA movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x24u, w);
    w = (uint16_t)r->d[1];
    wr16(m, a4 + 0x26u, w);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);              /* 0x07A3C0 move.w d4,$44(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A3C4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);

    push_long(m, r, 0x0007A3D0u);                        /* 0x07A3CA jsr $2bf90.l */
    if (sGl_02BF90(m, r) < 0)
        return -1;

    w = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0100u);       /* 0x07A3D0 / 0x07A3D4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0200u) {                                   /* 0x07A3D8 cmpi.w #$200 ; 0x07A3DC bhi.w */
        /* 0x07A3DC bhi.w $7a4f6 (no capture reaches it yet, not counted) */
        return -1;
    }

    w = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0100u);       /* 0x07A3E0 / 0x07A3E4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0200u) {                                   /* 0x07A3E8 cmpi.w #$200 ; 0x07A3EC bhi.w */
        /* 0x07A3EC bhi.w $7a4f6 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] = sp + 4u;                                   /* 0x07A3F0 rts */
    return 0;
}
