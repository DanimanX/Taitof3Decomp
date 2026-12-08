/* ROM 0x05AC92: tick the spinning "gear" object. With the depth above 0x100
 * it integrates its rotation ($7c), the camera-relative drift ($20) and the
 * vertical speed ($76) into the position, decelerates the spin $7c by 0x150,
 * emits its sprite through 0x5B1AA and then (0x5AF64) picks a zoom ($46, 0x34
 * or 0xB4), spends one collision-energy unit, queues two shadow records with
 * 0x2B310, projects with 0x29BD8, and either draws via 0x3058A or drops the
 * object with 0x30880 when 0x5B18A says it is out of the play area. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = sign-extended word 0x9EF6[D0.b], A0 = the table. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;                                   /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009EF6u
                + (uint32_t)((uint16_t)r->d[0] * 2u));     /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: D0 = sign-extended word 0x9F76[D0.b], A0 = the table. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                                   /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009F76u
                + (uint32_t)((uint16_t)r->d[0] * 2u));     /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E6C rts */
    return 0;
}

/* 32-bit D0 / 16-bit divisor -> quotient in D0.w, remainder in the high word;
 * D0 is left alone on overflow or a zero divisor (divs.w). */
static uint32_t divs_w(uint32_t dividend, uint16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t den = (int32_t)(int16_t)divisor;
    int32_t q;

    if (den == 0 || (num == (-0x7FFFFFFF - 1) && den == -1))
        return dividend;
    q = num / den;
    if (q < -32768 || q > 32767)
        return dividend;
    return ((uint32_t)(uint16_t)(int16_t)(num % den) << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x030880: release the object's collision layers and zero A4+0x3C. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t d1 = 0;

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)          /* 0x0308A6 ; 0x0308A8 beq */
            wr8(m, a1, 0xFFu);                             /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                                      /* 0x0308AC lea.l $1c0(a1),a1 */
        r->a[1] = a1;
        d1 = (uint8_t)(d1 + 1u);                           /* 0x0308B0 addq.w #$1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d1;
    } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu));  /* 0x0308B4 bcs.b $308a6 */
    r->a[7] += 4u;                                         /* 0x0308B6 rts */
}

static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                          /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                          /* 0x030884 moveq #$8,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);        /* 0x030886 move.b (a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                         /* 0x030888 beq.b $30892 */
        r->a[1] = 0x408000u + 0x464Au;                     /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                        /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u);   /* 0x030892 move.b $2(a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                         /* 0x030896 beq.b $308a0 */
        r->a[1] = 0x408000u + 0x544Au;                     /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                        /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                       /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                         /* 0x0308A2 rts */
    return 0;
}

/* ROM 0x05B18A: D0 = 1 when (|D0| > $60(a4) or |D1| > $64(a4)), else 0. */
static int sGl_05B18A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    if ((int32_t)d0 < 0) d0 = (uint32_t)(-(int32_t)d0);    /* 0x05B18A tst.l ; 0x05B18C bpl ; 0x05B18E neg.l */
    r->d[0] = d0;
    if ((int32_t)d0 > (int32_t)rd32(m, a4 + 0x60u)) {      /* 0x05B190 cmp.l $60(a4),d0 ; 0x05B194 bgt */
        r->d[0] = 1u;                                      /* 0x05B1A6 moveq #$1,d0 */
        r->a[7] += 4u;                                     /* 0x05B1A8 rts */
        return 1;
    }
    if ((int32_t)d1 < 0) d1 = (uint32_t)(-(int32_t)d1);    /* 0x05B196 ; 0x05B198 bpl ; 0x05B19A neg.l */
    r->d[1] = d1;
    if ((int32_t)d1 > (int32_t)rd32(m, a4 + 0x64u)) {      /* 0x05B19C cmp.l $64(a4),d1 ; 0x05B1A0 bgt */
        r->d[0] = 1u;
        r->a[7] += 4u;
        return 1;
    }
    r->d[0] = 0u;                                          /* 0x05B1A2 moveq #$0,d0 */
    r->a[7] += 4u;                                         /* 0x05B1A4 rts */
    return 0;
}

/* ROM 0x025B6A: is the tile cell at (D0,D1) of the 0x616000 map empty?
 * Returns non-zero (Z clear) when the last probed word is non-zero. */
static int sGl_025B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t d2;
    uint32_t a2;

    d2 = rd8(m, 0x408000u - 0x7F2Eu);                      /* 0x025B6A move.b -$7f2e(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint32_t)d2;
    if (d2 != 0u) {                                        /* 0x025B6E beq.b $25b82 */
        uint16_t n2 = (uint16_t)(0u - (uint16_t)(d2 & 0xFFu)); /* 0x025B70 andi.w ; 0x025B74 neg.w */
        n2 = (uint16_t)(n2 + 0x0100u);                     /* 0x025B76 addi.w #$100 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | n2;
        d0 = (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * (int32_t)(int16_t)n2); /* 0x025B7A muls.w */
        d0 = (uint32_t)((int32_t)d0 >> 8);                 /* 0x025B7C asr.l #$8 */
        d1 = (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * (int32_t)(int16_t)n2); /* 0x025B7E muls.w */
        d1 = (uint32_t)((int32_t)d1 >> 8);                 /* 0x025B80 asr.l #$8 */
        r->d[0] = d0;
        r->d[1] = d1;
    }
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + 0x0068u); /* 0x025B82 addi.w */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + 0x0098u); /* 0x025B86 addi.w */
    r->d[0] = d0;
    r->d[1] = d1;
    d0 = (d0 & 0xFFFF0000u)                                  /* 0x025B8A add.w -$40f2(a5),d0 */
       | (uint32_t)(uint16_t)((uint16_t)d0 + rd16(m, 0x408000u - 0x40F2u));
    r->d[0] = d0;
    d0 = (d0 & 0xFFFF0000u)                                 /* 0x025B8E asl.w #$4,d0 */
       | (uint32_t)(uint16_t)((uint16_t)d0 << 4);
    d0 = (d0 & 0xFFFF0000u)                                 /* 0x025B90 andi.w #$1f00,d0 */
       | (uint32_t)((uint16_t)d0 & 0x1F00u);
    r->d[0] = d0;
    d1 = (d1 & 0xFFFF0000u)                                 /* 0x025B94 add.w -$40f0(a5),d1 */
       | (uint32_t)(uint16_t)((uint16_t)d1 + rd16(m, 0x408000u - 0x40F0u));
    d1 = (d1 & 0xFFFF0000u)                                 /* 0x025B98 asr.w #$2,d1 */
       | (uint32_t)(uint16_t)((int16_t)(uint16_t)d1 >> 2);
    d1 = (d1 & 0xFFFF0000u)                                 /* 0x025B9A andi.w #$fc,d1 */
       | (uint32_t)((uint16_t)d1 & 0x00FCu);
    r->d[1] = d1;
    a2 = 0x00616000u;                                      /* 0x025B9E lea.l $616000.l,a2 */
    r->a[2] = a2;
    d2 = (uint16_t)((uint16_t)d0 + (uint16_t)d1);          /* 0x025BA4 move.w d0,d2 ; 0x025BA6 add.w d1,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (rd16(m, a2 + 2u + (uint32_t)d2) == 0u) goto L_25BDC; /* 0x025BA8 tst.w $2(a2,d2.w) ; 0x025BAC beq */
    d1 = (uint16_t)((uint16_t)d1 + 4u);                    /* 0x025BAE addq.w #$4,d1 */
    d1 = (uint16_t)(d1 & 0x00FCu);                         /* 0x025BB0 andi.w #$fc,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = (uint16_t)((uint16_t)d0 + d1);                    /* 0x025BB4 ; 0x025BB6 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (rd16(m, a2 + 2u + (uint32_t)d2) == 0u) goto L_25BDC; /* 0x025BB8 ; 0x025BBC beq */
    d0 = (uint16_t)((uint16_t)d0 + 0x0100u);               /* 0x025BBE addi.w #$100,d0 */
    d0 = (uint16_t)(d0 & 0x1F00u);                         /* 0x025BC2 andi.w #$1f00,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d2 = (uint16_t)((uint16_t)d0 + d1);                    /* 0x025BC6 ; 0x025BC8 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (rd16(m, a2 + 2u + (uint32_t)d2) == 0u) goto L_25BDC; /* 0x025BCA ; 0x025BCE beq */
    d1 = (uint16_t)(d1 - 4u);                              /* 0x025BD0 subq.w #$4,d1 */
    d1 = (uint16_t)(d1 & 0x00FCu);                         /* 0x025BD2 andi.w #$fc,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d0 = (uint16_t)((uint16_t)d0 + d1);                    /* 0x025BD6 add.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd16(m, a2 + 2u + (uint32_t)d0) != 0u) {           /* 0x025BD8 tst.w $2(a2,d0.w) */
        r->a[7] += 4u;                                     /* 0x025BDC rts */
        return 1;
    }
  L_25BDC:
    r->a[7] += 4u;                                         /* 0x025BDC rts */
    return 0;
}

/* ROM 0x02B310: queue a shadow record for the object at the 0x40B1B2 write
 * pointer when its collision bit matches the frame parity and its depth is
 * below 0xC000. */
static void sGl_02B310(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d3 = r->d[3];
    uint32_t a1;
    uint16_t d2w;

    d3 = (d3 << 16) | (d3 >> 16);                          /* 0x02B310 swap d3 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, r->a[4] + 2u);       /* 0x02B312 move.w $2(a4),d3 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 & 0xFFFFu) & 1u);       /* 0x02B316 andi.w #$1,d3 */
    r->d[3] = d3;
    if ((uint16_t)d3 != rd16(m, 0x408000u - 0x7F62u)) {    /* 0x02B31A cmp.w ; 0x02B31E bne */
        r->a[7] += 4u;                                     /* 0x02B332 rts */
        return;
    }
    r->d[2] = r->d[2] - rd32(m, 0x408000u - 0x4114u);      /* 0x02B320 sub.l -$4114(a5),d2 */
    r->d[2] = r->d[2] + 0x0000C000u;                       /* 0x02B324 addi.l #$c000,d2 */
    if ((uint32_t)r->d[2] >= 0x0000C000u) {                /* 0x02B32A cmpi.l ; 0x02B330 bcs */
        r->a[7] += 4u;                                     /* 0x02B332 rts */
        return;
    }
    d3 = (d3 << 16) | (d3 >> 16);                          /* 0x02B334 swap d3 */
    r->d[3] = d3;
    if (rd8(m, 0x408000u - 0x40F4u) == 0u) {               /* 0x02B336 tst.b ; 0x02B33A beq */
        r->a[7] += 4u;                                     /* 0x02B38C rts */
        return;
    }
    a1 = rd32(m, 0x408000u + 0x31B2u);                     /* 0x02B33C movea.l $31b2(a5),a1 */
    r->a[1] = a1;
    if (a1 >= 0x0040B6B8u) {                               /* 0x02B340 cmpa.l #$40b6b8,a1 ; 0x02B346 bcc */
        r->a[7] += 4u;                                     /* 0x02B38C rts */
        return;
    }
    d2w = rd16(m, 0x408000u - 0x40FCu);                    /* 0x02B348 move.w -$40fc(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] = r->d[0] - rd32(m, 0x408000u - 0x2968u);      /* 0x02B34C sub.l -$2968(a5),d0 */
    r->d[0] = divs_w(r->d[0], d2w);                        /* 0x02B350 divs.w d2,d0 */
    r->d[1] = divs_w(r->d[1], d2w);                        /* 0x02B352 divs.w d2,d1 */

    r->a[7] -= 6u;                                         /* 0x02B354 movem.w d0-d2,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

    push_long(m, r, 0x02B35Eu);                            /* 0x02B358 jsr $25b6a.l */
    {
        int nz = sGl_025B6A(m, r);

        if (!nz) {                                         /* 0x02B35E beq.b $2b38e */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02B38E movem.w (a7)+,d0-d2 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
            r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
            r->a[7] += 6u;
            r->a[7] += 4u;                                 /* 0x02B392 rts */
            return;
        }
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x02B360 movem.w (a7)+,d0-d2 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 6u;
    a1 = r->a[1];

    wr16(m, 0x408000u + 0x31B6u,                           /* 0x02B364 addq.w #$1,$31b6(a5) */
         (uint16_t)(rd16(m, 0x408000u + 0x31B6u) + 1u));
    wr16(m, a1, 0u);                                       /* 0x02B368 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u)                      /* 0x02B36A move.b $2ee74(pc,d2.w),d4 */
            | (uint32_t)rd8(m, 0x02EE74u
                + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2]);
    wr16(m, a1, (uint16_t)r->d[4]);                        /* 0x02B370 move.w d4,(a1)+ */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u)                      /* 0x02B372 andi.w #$c0,d3 */
            | (uint32_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                        /* 0x02B376 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                        /* 0x02B378 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                        /* 0x02B37A move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                        /* 0x02B37C move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                  /* 0x02B37E move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                              /* 0x02B380 move.l #$3257e,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, 0x408000u + 0x31B2u, a1);                      /* 0x02B386 move.l a1,$31b2(a5) */
    r->a[7] += 4u;                                         /* 0x02B38A rts */
}

/* ROM 0x05B1AA: emit the object's sprite through the 0x47E0A/0x47E10
 * attribute path (A3 = A4+0x170) and tail-jump to 0x29BD8. */
static int sGl_05B1AA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a3;
    uint16_t w, d6w;
    uint8_t b;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);   /* 0x05B1AA move.b $7e(a4),d0 */
    r->d[1] = 0u;                                             /* 0x05B1AE moveq #$0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);   /* 0x05B1B0 move.b $7c(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[1] & 0xFFu) + 8u); /* 0x05B1B4 addq.b #$8,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[1] >> 4);             /* 0x05B1B6 lsr.w #$4,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, 0x05B1EAu /* 0x05B1B8 move.w $5b1ea(pc,d1.w*2) */
            + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] * 2));
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);   /* 0x05B1BE move.b $7e(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05B1C2 addq.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[5] & 0x00F0u);        /* 0x05B1C4 andi.w #$f0,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(((uint16_t)r->d[5] & 0xFFu) << 8); /* 0x05B1C8 lsl.w #$8,d5 */
    r->d[6] = 0u;                                             /* 0x05B1CA moveq #$0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);   /* 0x05B1CC move.b $7c(a4),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[6] & 0xFFu) + 8u); /* 0x05B1D0 addq.b #$8,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[6] >> 4);             /* 0x05B1D2 lsr.w #$4,d6 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[6] & 0xFFu);    /* 0x05B1D4 move.b d6,d7 */
    b = (uint8_t)((uint8_t)r->d[6] + (uint8_t)r->d[6]);       /* 0x05B1D6 add.b d6,d6 */
    b = (uint8_t)(b + (uint8_t)r->d[7]);                      /* 0x05B1D8 add.b d7,d6 */
    b = (uint8_t)((int8_t)b >> 2);                            /* 0x05B1DA asr.b #$2,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)b;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)b;          /* 0x05B1DC move.b d6,d5 */

    a3 = a4 + 0x170u;                                         /* 0x05B1DE lea.l $170(a4),a3 */
    r->a[3] = a3;
    push_long(m, r, 0x05B1E8u);                               /* 0x05B1E2 jsr $47e0a */
    push_long(m, r, 0x047E10u);                               /* 0x047E0A jsr $4b65c */
    if (Gl_04B65C(m, r) < 0) return -1;

    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);                  /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);                  /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                            /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);  /* 0x047E1C move.w $46(a4),d3 */
    r->d[2] = r->d[2] + 0x0100u;                              /* 0x047E32 addi.l #$100,d2 */
    r->a[0] = rd32(m, a3 + 4u);                               /* 0x047E38 movea.l $4(a3),a0 */
    w = (uint16_t)(rd16(m, a3) + 1u);                         /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3, w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;                    /* 0x047E3E move.w (a3),d6 */
    d6w = rd16(m, r->a[0] + (uint32_t)(w * 2u));              /* 0x047E40 move.w (a0,d6.w*2),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    if ((d6w & 0x8000u) != 0u) {                              /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                         /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                                      /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);              /* 0x047E4A swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a3 + 2u);     /* 0x047E4C move.w $2(a3),d3 */

    switch ((uint16_t)r->d[3]) {                              /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    case 0:                                                   /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] << 5);
        w = (uint16_t)((uint16_t)r->d[5] + 4u);               /* 0x047E6C */
        w = (uint16_t)(w & 0xFFu);                            /* 0x047E6E */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047E72 */
        break;
    case 1:                                                   /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] << 4);
        w = (uint16_t)((uint16_t)r->d[5] + 8u);               /* 0x047E78 */
        w = (uint16_t)(w & 0xFFu);                            /* 0x047E7A */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 4); /* 0x047E7E */
        break;
    case 2:                                                   /* 0x047E82 */
        d6w = (uint16_t)r->d[6];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)d6w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - d6w);
        break;
    case 3:                                                   /* 0x047E8A */
        d6w = (uint16_t)r->d[6];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)d6w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - d6w);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x047E90 */
        w = (uint16_t)((uint16_t)r->d[3] >> 8);               /* 0x047E92 */
        w = (uint16_t)(w & 0x00F0u);                          /* 0x047E94 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x000Fu); /* 0x047E98 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);          /* 0x047E9C */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)w;      /* 0x047E9E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047EA0 */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[3]); /* 0x047EA2 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5]); /* 0x047EA4 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);          /* 0x047EA6 */
        break;
    case 4:                                                   /* 0x047EAA */
        w = (uint16_t)r->d[5];
        r->d[5] = r->d[6];
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[6]);
        break;
    default:
        return -1;                                            /* no capture reaches it yet, not counted */
    }

    d6w = (uint16_t)r->d[6];                                  /* 0x047EAE move.w d6,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)d6w;
    w = (uint16_t)((uint16_t)r->d[6] << 2);                   /* 0x047EB0 lsl.w #$2,d6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(d6w + d6w);                /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(w + (uint16_t)r->d[3]);    /* 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);              /* 0x047EB6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[3] & 0x00C0u);        /* 0x047EB8 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[3] + 0x12u); /* 0x047EBC */
    r->a[0] = rd32(m, a3 + 8u);                               /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6]; /* 0x047EC4 adda.w */
    a3 = rd32(m, a3 + 0x0Cu);                                 /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = a3;
    if (a3 != 0x00029BD8u)                                    /* 0x047ECA jmp (a3) */
        return -1;                                            /* no capture reaches it yet, not counted */
    if (Gl_029BD8(m, r) < 0) return -1;
    r->a[7] += 4u;                                            /* 0x05B1E8 rts */
    return 0;
}

int Gl_05AC92(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d4;
    uint16_t w;

    r->a[4] = a4;
    wr16(m, a4 + 0x38u, rd16(m, a4 + 0x7Eu));             /* 0x05AC92 move.w $7e(a4),$38(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) <= 0x00000100) goto L_5AD3A; /* 0x05AC98 ; 0x05ACA0 ble.w */

    /* 0x05ACA4..0x05AD36 */
    d4 = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);     /* 0x05ACA4 move.b $7c(a4),d4 */
    r->d[4] = d4;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d4 & 0xFFu);      /* 0x05ACA8 move.b d4,d0 */
    push_long(m, r, 0x05ACB0u);                            /* 0x05ACAA jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);           /* 0x05ACB0 asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3); /* 0x05ACB2 muls.w #$3,d0 */
    r->d[0] = r->d[0] - rd32(m, a4 + 0x74u);               /* 0x05ACB6 sub.l $74(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);           /* 0x05ACBA asr.l #$2,d0 */
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + r->d[0]);    /* 0x05ACBC add.l d0,$74(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d4 & 0xFFu);      /* 0x05ACC0 move.b d4,d0 */
    push_long(m, r, 0x05ACC8u);                            /* 0x05ACC2 jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);               /* 0x05ACC8 neg.l d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);           /* 0x05ACCA asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 1); /* 0x05ACCC muls.w #$1,d0 */
    r->d[0] = r->d[0] - rd32(m, a4 + 0x20u);               /* 0x05ACD0 sub.l $20(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);           /* 0x05ACD4 asr.l #$3,d0 */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]);    /* 0x05ACD6 add.l d0,$20(a4) */

    d4 = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);     /* 0x05ACDA move.b $7e(a4),d4 */
    r->d[4] = d4;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d4 & 0xFFu);      /* 0x05ACDE move.b d4,d0 */
    push_long(m, r, 0x05ACE6u);                            /* 0x05ACE0 jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);           /* 0x05ACE6 asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u)); /* 0x05ACE8 muls.w $76(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);           /* 0x05ACEC asr.l #$8,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                          /* 0x05ACEE move.l d0,$18(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d4 & 0xFFu);      /* 0x05ACF2 move.b d4,d0 */
    push_long(m, r, 0x05ACFAu);                            /* 0x05ACF4 jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);           /* 0x05ACFA asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u)); /* 0x05ACFC */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);           /* 0x05AD00 asr.l #$8,d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                          /* 0x05AD02 move.l d0,$1c(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                         /* 0x05AD06 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);    /* 0x05AD0A add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                         /* 0x05AD0E move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);    /* 0x05AD12 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x20u);                         /* 0x05AD16 move.l $20(a4),d0 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);    /* 0x05AD1A add.l d0,$10(a4) */
    if (rd8(m, a4 + 0x7Cu) != 0u) {                        /* 0x05AD1E tst.b $7c(a4) ; 0x05AD22 beq */
        w = (uint16_t)(rd16(m, a4 + 0x7Cu) - 0x0150u);     /* 0x05AD24 subi.w #$150,$7c(a4) */
        wr16(m, a4 + 0x7Cu, w);
        if ((w & 0x8000u) != 0u)                           /* 0x05AD2A bpl.b $5ad32 */
            wr16(m, a4 + 0x7Cu, 0u);                       /* 0x05AD2C move.w #$0,$7c(a4) */
    }
    push_long(m, r, 0x05AD36u);                            /* 0x05AD32 jsr $5b1aa(pc) */
    if (sGl_05B1AA(m, r) < 0) return -1;
    /* 0x05AD36 bra.w $5af64 */

    /* 0x05AF64 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0034u;          /* 0x05AF64 move.w #$34,d0 */
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000)         /* 0x05AF68 ; 0x05AF70 ble */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[0] + 0x0080u); /* 0x05AF72 addi.w #$80 */
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);                /* 0x05AF76 move.w d0,$46(a4) */
    push_long(m, r, 0x05AF80u);                            /* 0x05AF7A jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                         /* 0x05AF80 tst.w d1 ; 0x05AF82 beq */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x05AF84 move.w d1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)                  /* 0x05AF86 andi.w #$3fff,d0 */
                | (uint32_t)((uint16_t)r->d[0] & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x05AF8A sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) return -1;                /* 0x05AF8E bmi.w $5b06a (death: no capture reaches it yet) */
        if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) {       /* 0x05AF92 ; 0x05AF96 bpl */
            /* 0x05AF96 taken */
        } else {
            wr16(m, a4 + 0x3Au, 1u);                       /* 0x05AF98 move.w #$1,$3a(a4) */
        }
    }

    /* 0x05AF9E */
    r->a[0] = 0x000C24F2u;                                 /* 0x05AF9E lea.l $c24f2.l,a0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05AFA4 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05AFA8 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu); /* 0x05AFAE moveq #0,d4 ; 0x05AFB0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[4] & 0xFFu) + 8u); /* 0x05AFB4 addq.b #$8,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[4] & 0x00F0u);     /* 0x05AFB6 andi.w #$f0,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu); /* 0x05AFBA moveq #0,d5 ; 0x05AFBC */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05AFC0 addq.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[5] >> 4);          /* 0x05AFC2 lsr.w #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[4]); /* 0x05AFC4 add.w d4,d5 */
    push_long(m, r, 0x05AFCCu);                            /* 0x05AFC6 jsr $2b310.l */
    sGl_02B310(m, r);

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05AFCC move.w $46(a4),d3 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) {           /* 0x05AFD0 tst.w $3a(a4) ; 0x05AFD4 bmi */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);          /* 0x05AFD6 subq.w #$1,$3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u)                           /* 0x05AFDA bmi */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;        /* 0x05AFDC moveq #$2,d3 */
    }

    /* 0x05AFDE */
    r->a[0] = 0x000C24F2u;                                 /* 0x05AFDE lea.l $c24f2.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05AFE4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu); /* 0x05AFEA moveq #0,d4 ; 0x05AFEC */
    r->d[4] = (r->d[4] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[4] & 0xFFu) + 8u); /* 0x05AFF0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[4] & 0x00F0u);     /* 0x05AFF2 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu); /* 0x05AFF6 moveq #0,d5 ; 0x05AFF8 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05AFFC */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[5] >> 4);          /* 0x05AFFE lsr.w #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[4]); /* 0x05B000 */
    push_long(m, r, 0x05B008u);                            /* 0x05B002 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x05B008 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                /* 0x05B00C move.w d1,$26(a4) */
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);                /* 0x05B010 move.w d4,$44(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05B014 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                         /* 0x05B018 move.l $c(a4),d1 */
    push_long(m, r, 0x05B020u);                            /* 0x05B01C jsr $5b18a(pc) */
    sGl_05B18A(m, r);
    if ((uint32_t)r->d[0] != 0u) {                         /* 0x05B020 bne.w $5b082 */
        push_long(m, r, 0x05B088u);                        /* 0x05B082 jsr $30880.l */
        if (sGl_030880(m, r) < 0) return -1;
        wr16(m, a4, 0u);                                   /* 0x05B088 clr.w (a4) */
        r->a[7] += 4u;                                     /* 0x05B08A rts */
        return 0;
    }
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000) {       /* 0x05B024 ; 0x05B02C ble */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05B02E move.w $24(a4),d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u); /* 0x05B032 */
        push_long(m, r, 0x05B03Cu);                        /* 0x05B036 jsr $25b6a.l */
        if (sGl_025B6A(m, r)) {                            /* 0x05B03C bne.b $5b068 */
            r->a[7] += 4u;                                 /* 0x05B068 rts */
            return 0;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05B03E move.w $24(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u); /* 0x05B042 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;                /* 0x05B046 move.w #$4,d2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u); /* 0x05B04A move.w $44(a4),d4 */
    push_long(m, r, 0x05B054u);                            /* 0x05B04E jsr $3058a.l */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                         /* 0x05B054 move.l $3c(a4),d0 */
    r->d[0] = r->d[0] & 0xFF00FF00u;                       /* 0x05B058 andi.l #$ff00ff00,d0 */
    if (r->d[0] != 0u)                                     /* 0x05B05E tst.l d0 ; 0x05B060 beq */
        wr16(m, a4 + 0x78u, 1u);                           /* 0x05B062 move.w #$1,$78(a4) */
    r->a[7] += 4u;                                         /* 0x05B068 rts */
    return 0;

  L_5AD3A:
    /* 0x05AD3A..0x05AD36: the "landing" branch (depth <= 0x100). Not reached by
     * any capture of this routine yet, not counted. */
    return -1;
}
