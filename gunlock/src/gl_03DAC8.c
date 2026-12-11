/* ROM 0x03DAC8: initialize and tick homing missile/pod enemy tracking player via 0x03A8EA */
#include "gl_auto.h"

/* ROM 0x009E4E: sine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009EF6) */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea.l $9ef6(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E52 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

/* ROM 0x009E5E: cosine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009F76) */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea.l $9f76(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E62 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

/* ROM 0x03A8EA: select nearest active player slot into A1 (D0-D1 = world X,Y) */
static void sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4b = rd8(m, a5 - 0x34EEu);                    /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {           /* 0x03A8F4 beq $3a92a ; 0x03A8F6 btst #1 ; beq */
        r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A lea.l -$34ec(a5),a1 */
        r->a[7] += 4u;                             /* 0x03A92E rts */
        return;
    }
    if ((d4b & 1u) == 0u) {                        /* 0x03A8FC btst #0,d4 ; beq $3a930 */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 lea.l -$33ec(a5),a1 */
        r->a[7] += 4u;                             /* 0x03A934 rts */
        return;
    }
    push_long(m, r, r->d[1]);                      /* 0x03A902 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);               /* 0x03A906 movem.l -$34e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                  /* 0x03A90C jsr $b7b6.l */
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]); /* 0x03A912 move.w d1,d4 */
    r->d[0] = rd32(m, r->a[7]);                    /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);               /* 0x03A918 movem.l -$33e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                  /* 0x03A91E jsr $b7b6.l */
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {  /* 0x03A924 cmp.w d4,d1 ; bls $3a930 */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 lea.l -$33ec(a5),a1 */
        r->a[7] += 4u;                             /* 0x03A934 rts */
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]); /* 0x03A928 move.w d4,d1 */
    r->a[1] = a5 - 0x34ECu;                        /* 0x03A92A lea.l -$34ec(a5),a1 */
    r->a[7] += 4u;                                 /* 0x03A92E rts */
}

static uint32_t divs_w_02BF90(uint32_t dividend, int16_t divisor)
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
    return (((uint32_t)(uint16_t)(int16_t)rem) << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02BF90: scan Z layers at A5+0x45CC, probe tilemap, queue 0x3247C entry */
static int sub_02BF90(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t ptr_off;
        uint32_t limit;
        uint32_t cnt_off;
        uint32_t tbl_off;
    } queues[4] = {
        { 0x138Eu, 0x00409894u, 0x1392u, 0x0002EE74u },
        { 0x1D9Au, 0x0040A2A0u, 0x1D9Eu, 0x0002EE74u },
        { 0x27A6u, 0x0040ACACu, 0x27AAu, 0x0002EE74u },
        { 0x31B2u, 0x0040B6B8u, 0x31B6u, 0x0002EE74u },
    };
    uint32_t a5 = r->a[5];
    uint16_t d3w = rd16(m, r->a[4] + 2u) & 1u;     /* 0x02BF90..0x02BF94 */
    uint16_t d6w;

    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, a5 - 0x7F62u)) {              /* 0x02BF98 cmp.w -$7f62(a5),d3 ; bne $2c0dc */
        r->a[7] += 4u;                             /* 0x02C0DC rts */
        return 0;
    }

    r->d[0] -= rd32(m, a5 - 0x2968u);              /* 0x02BFA0 sub.l -$2968(a5),d0 */
    r->d[3] = 0u;                                  /* 0x02BFA4 moveq #$0,d3 */
    d6w = rd16(m, a5 + 0x45CAu);                   /* 0x02BFA6 move.w $45ca(a5),d6 */
    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w < 0) {                        /* 0x02BFAA bmi $2c0dc */
        r->a[7] += 4u;
        return 0;
    }
    r->a[2] = a5 + 0x45CCu;                        /* 0x02BFAE lea.l $45cc(a5),a2 */

    for (;;) {
        r->d[7] = r->d[2] - rd32(m, r->a[2]) + 0x0000C000u; /* 0x02BFB2..0x02BFB6 */
        if (r->d[7] < 0x0000C000u) {               /* 0x02BFBC cmpi.l #$c000,d7 ; bcs $2bfd2 */
            uint16_t d7w, d2w;
            int nonzero;

            push_long(m, r, r->a[2]);              /* 0x02BFD2 movem.l d0-d2/a2,-(a7) */
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);

            d7w = rd16(m, r->a[2] + 6u);           /* 0x02BFD6 move.w $6(a2),d7 */
            r->d[7] = set_word(r->d[7], d7w);
            r->d[0] = divs_w_02BF90(r->d[0], (int16_t)d7w); /* 0x02BFDA divs.w d7,d0 */
            r->d[1] = divs_w_02BF90(r->d[1], (int16_t)d7w); /* 0x02BFDC divs.w d7,d1 */
            d2w = rd16(m, r->a[2] + 4u);           /* 0x02BFDE move.w $4(a2),d2 */
            r->d[2] = set_word(r->d[2], d2w);

            push_word(m, r, d2w);                  /* 0x02BFE2 movem.w d0-d2,-(a7) */
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);

            push_long(m, r, 0x0002BFECu);          /* 0x02BFE6 jsr ([$3bce4,pc,d2.w*4]) */
            switch ((int16_t)d2w) {
            case 0:
                if (Gl_025A0E(m, r) < 0) {
                    return -1;
                }
                break;
            case 1:
                if (Gl_025A82(m, r) < 0) {
                    return -1;
                }
                break;
            case 2:
                if (Gl_025AF6(m, r) < 0) {
                    return -1;
                }
                break;
            case 3:
                if (Gl_025B6A(m, r) < 0) {
                    return -1;
                }
                break;
            default:
                return -1;
            }
            nonzero = (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) != 0u &&
                       rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) != 0u);

            if (nonzero) {                         /* 0x02BFEC bne.b $2bff6 */
                uint32_t a1;
                uint8_t b;

                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]); /* 0x02BFF6 movem.w (a7)+,d0-d2 */
                r->a[7] += 2u;
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->a[7] += 2u;
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->a[7] += 2u;
                r->a[7] += 0x10u;                  /* 0x02BFFA lea.l $10(a7),a7 */

                d2w = (uint16_t)r->d[2];
                if (d2w > 3u) {
                    return -1;
                }
                a1 = rd32(m, a5 + queues[d2w].ptr_off); /* 0x02BFFE jmp ([$2c004,pc,d2.w*4]) */
                r->a[1] = a1;
                if (a1 >= queues[d2w].limit) {
                    r->a[7] += 4u;
                    return 0;
                }
                wr16(m, a5 + queues[d2w].cnt_off,
                     (uint16_t)(rd16(m, a5 + queues[d2w].cnt_off) + 1u));
                wr16(m, a1, 0u);
                a1 += 2u;
                b = rd8(m, queues[d2w].tbl_off + (int32_t)(int16_t)(uint16_t)r->d[7]);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
                wr16(m, a1, (uint16_t)r->d[4]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[3]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[0]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[1]);
                a1 += 2u;
                wr16(m, a1, (uint16_t)r->d[5]);
                a1 += 2u;
                wr32(m, a1, r->a[0]);
                a1 += 4u;
                wr32(m, a1, 0x0003247Cu);
                a1 += 4u;
                r->a[1] = a1;
                wr32(m, a5 + queues[d2w].ptr_off, a1);
                r->a[7] += 4u;
                return 0;
            }

            r->a[7] += 6u;                         /* 0x02BFEE addq.l #$6,a7 */
            r->d[0] = rd32(m, r->a[7]);            /* 0x02BFF0 movem.l (a7)+,d0-d2/a2 */
            r->a[7] += 4u;
            r->d[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }

        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x40u)); /* 0x02BFC4 */
        r->a[2] += 8u;                             /* 0x02BFC8 */
        d6w = (uint16_t)(d6w - 1u);                /* 0x02BFCA dbra d6,$2bfb2 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                 /* 0x02C0DC rts */
    return 0;
}

int Gl_03DAC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    int32_t d0s;
    uint8_t b;

    wr16(m, a4 + 0x46u, 0x001Cu);                  /* 0x03DAC8 move.w #$1c,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u) {                /* 0x03DACE tst.b $40(a4) ; beq $3dada */
        wr16(m, a4 + 0x46u, 0x0038u);              /* 0x03DAD4 move.w #$38,$46(a4) */
    }
    r->d[0] = 0x00001000u;                         /* 0x03DADA move.l #$1000,d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                  /* 0x03DAE0 */
    wr32(m, a4 + 0x2Cu, r->d[0]);                  /* 0x03DAE4 */
    wr16(m, a4 + 0x36u, 8u);                       /* 0x03DAE8 move.w #$8,$36(a4) */
    wr32(m, a4 + 0x18u, 0u);                       /* 0x03DAEE clr.l $18(a4) */
    wr32(m, a4 + 0x20u, 0u);                       /* 0x03DAF2 clr.l $20(a4) */

    d0s = (int32_t)(int16_t)rd16(m, a5 - 0x5CF0u); /* 0x03DAF6..0x03DAFA */
    d0s <<= 3;                                     /* 0x03DAFC asl.l #$3,d0 */
    r->d[1] = (uint32_t)d0s;                       /* 0x03DAFE move.l d0,d1 */
    d0s += d0s;                                    /* 0x03DB00 add.l d0,d0 */
    d0s += (int32_t)r->d[1];                       /* 0x03DB02 add.l d1,d0 */
    d0s += 0x440;                                  /* 0x03DB04 addi.l #$440,d0 */
    d0s = -d0s;                                    /* 0x03DB0A neg.l d0 */
    r->d[0] = (uint32_t)d0s;
    wr32(m, a4 + 0x1Cu, r->d[0]);                  /* 0x03DB0C move.l d0,$1c(a4) */

    push_long(m, r, 0x0003DB16u);                  /* 0x03DB10 jsr $3a8ea.l */
    sub_03A8EA(m, r);
    wr32(m, a4 + 0x64u, r->a[1]);                  /* 0x03DB16 move.l a1,$64(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                  /* 0x03DB1A move.w #$ffff,$3a(a4) */
    wr8(m, a4 + 0x69u, rd8(m, a4 + 0x03u));        /* 0x03DB20 move.b $3(a4),$69(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03DB26 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    {
        uint32_t tgt = rd32(m, a4 + 0x64u);        /* 0x03DB2C movem.l ([$64,a4],$8),d2-d3 */
        r->d[2] = rd32(m, tgt + 0x08u);
        r->d[3] = rd32(m, tgt + 0x0Cu);
    }
    push_long(m, r, 0x0003DB3Cu);                  /* 0x03DB36 jsr $afa4.l */
    Gl_00AFA4(m, r);
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);          /* 0x03DB3C move.b d0,$68(a4) */
    wr16(m, a4 + 0x6Au, 0x7FFFu);                  /* 0x03DB40 move.w #$7fff,$6a(a4) */
    wr16(m, a4 + 0x38u, 0xC000u);                  /* 0x03DB46 move.w #$c000,$38(a4) */
    wr8(m, a4 + 0x70u, 0u);                        /* 0x03DB4C sf.b $70(a4) */
    wr32(m, a4 + 0x04u, 0x0003DB58u);              /* 0x03DB50 move.l #$3db58,$4(a4) */

    /* 0x03DB58 */
    a3 = rd32(m, a4 + 0x64u);                      /* 0x03DB58 movea.l $64(a4),a3 */
    r->a[3] = a3;
    r->d[2] = rd32(m, a4 + 0x0Cu);                 /* 0x03DB5C move.l $c(a4),d2 */
    if ((int32_t)r->d[2] < 0x6000) {               /* 0x03DB60 cmpi.l #$6000,d2 ; bge $3db80 */
        r->d[2] -= 0x1000u;                        /* 0x03DB68 subi.l #$1000,d2 */
        if ((int32_t)rd32(m, a3 + 0x0Cu) >= (int32_t)r->d[2]) { /* 0x03DB6E cmp.l $c(a3),d2 ; ble $3dc14 */
            goto L_03DC14;
        }
        /* 0x03DB76 cmpi.w #$b0,$6a(a4) ; ble $3dc14 (never taken here since $6a(a4) == 0x7FFF) */
    }

    if ((int8_t)rd8(m, a4 + 0x70u) >= 0) {         /* 0x03DB80 tst.b $70(a4) ; bmi $3dbc6 */
        uint16_t d0w = (rd16(m, a4 + 0x02u) & 3u) + 0x94u; /* 0x03DB86..0x03DB8E */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= (int16_t)rd16(m, a4 + 0x0Du)) { /* 0x03DB92 cmp.w $d(a4),d0 ; blt $3dbc6 */
            uint16_t d1w;
            wr8(m, a4 + 0x70u, 0xFFu);             /* 0x03DB98 st.b $70(a4) */
            d0w = rd16(m, a4 + 0x02u) & 7u;        /* 0x03DB9C..0x03DBA0 */
            r->d[0] = set_word(r->d[0], d0w);
            d1w = rd16(m, a5 - 0x5CF0u) >> 1;      /* 0x03DBA4..0x03DBA8 */
            r->d[1] = set_word(r->d[1], d1w);
            if (d0w < d1w) {                       /* 0x03DBAA cmp.w d1,d0 ; bcc $3dbc6 */
                r->d[0] = rd32(m, a4 + 0x08u);     /* 0x03DBAE */
                r->d[1] = rd32(m, a4 + 0x0Cu);     /* 0x03DBB2 */
                r->d[4] = 0x00010000u;             /* 0x03DBB6 */
                r->a[0] = a4 + 0x08u;              /* 0x03DBBC */
                push_long(m, r, 0x0003DBC6u);      /* 0x03DBC0 jsr $3c6b8.l */
                Gl_03C6B8(m, r);
            }
        }
    }

    /* 0x03DBC6 */
    b = rd8(m, a4 + 0x68u);                        /* 0x03DBC6 move.b $68(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;         /* 0x03DBCA move.b d0,d4 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | b;         /* 0x03DBCC move.b d0,d2 */
    r->d[1] = set_word(r->d[1], 0x0480u);          /* 0x03DBCE move.w #$480,d1 */
    push_long(m, r, 0x0003DBD8u);                  /* 0x03DBD2 jsr $3a9ae.l */
    Gl_03A9AE(m, r);

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]); /* 0x03DBD8 move.w d4,d0 */
    push_long(m, r, 0x0003DBE0u);                  /* 0x03DBDA jsr $9e5e.l */
    sub_009E5E(m, r);
    {
        int32_t v = ((int32_t)r->d[0] >> 4) - (int32_t)rd32(m, a4 + 0x18u); /* 0x03DBE0..0x03DBE2 */
        r->d[0] = (uint32_t)(v >> 6);              /* 0x03DBE6 asr.l #$6,d0 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x03DBE8 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]); /* 0x03DBEC move.w d4,d0 */
    push_long(m, r, 0x0003DBF4u);                  /* 0x03DBEE jsr $9e4e.l */
    sub_009E4E(m, r);
    {
        int32_t v = ((int32_t)r->d[0] >> 4) - (int32_t)rd32(m, a4 + 0x1Cu); /* 0x03DBF4..0x03DBF6 */
        r->d[0] = (uint32_t)(v >> 6);              /* 0x03DBFA asr.l #$6,d0 */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x03DBFC */
    }
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x03DC00 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x03DC04 */
    r->d[0] = rd32(m, a4 + 0x1Cu);                 /* 0x03DC08 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x03DC0C */
    goto L_03DE60;

L_03DC14:
    /* 0x03DC14: $7a(a4) = 0x50 -> 0x03DC52 sets d7.w = 0x4F >= 0 */
    wr16(m, a4 + 0x7Au, 0x0050u);                  /* 0x03DC14 move.w #$50,$7a(a4) */
    wr16(m, a4 + 0x7Cu, 0u);                       /* 0x03DC1A clr.w $7c(a4) */
    wr32(m, a4 + 0x04u, 0x0003DC26u);              /* 0x03DC1E move.l #$3dc26,$4(a4) */
    /* 0x03DC26: $7a(a4) == 0x50 != 1, skip $3dc34..$3dc4e */
    {
        uint16_t d7w = 0x004Fu;                    /* 0x03DC52..0x03DC56 */
        uint8_t ang;
        r->d[7] = set_word(r->d[7], d7w);
        wr16(m, a4 + 0x7Au, d7w);                  /* 0x03DC58 move.w d7,$7a(a4) */
        ang = (uint8_t)(rd8(m, a4 + 0x68u) + 0x80u); /* 0x03DC60..0x03DC64 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
        wr8(m, a4 + 0x78u, ang);                   /* 0x03DC68 move.b d0,$78(a4) */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x03DC6C move.w d0,d1 */
        push_long(m, r, 0x0003DC74u);              /* 0x03DC6E jsr $9e5e.l */
        sub_009E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5); /* 0x03DC74 asr.l #$5,d0 */
        wr32(m, a4 + 0x70u, r->d[0]);              /* 0x03DC76 move.l d0,$70(a4) */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x03DC7A move.w d1,d0 */
        push_long(m, r, 0x0003DC82u);              /* 0x03DC7C jsr $9e4e.l */
        sub_009E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5); /* 0x03DC82 asr.l #$5,d0 */
        wr32(m, a4 + 0x74u, r->d[0]);              /* 0x03DC84 move.l d0,$74(a4) */

        /* 0x03DC9E: d7w == 0x4F > -4 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x03DCAC */
        r->d[1] = set_word(r->d[1], 0x0480u);      /* 0x03DCB0 move.w #$480,d1 */
        push_long(m, r, 0x0003DCBAu);              /* 0x03DCB4 jsr $3a9ae.l */
        Gl_03A9AE(m, r);

        r->d[2] = 5u;                              /* 0x03DCBA moveq #$5,d2 */
        r->d[1] = rd32(m, a4 + 0x18u);             /* 0x03DCBC */
        r->d[0] = rd32(m, a4 + 0x70u) - r->d[1];   /* 0x03DCC0..0x03DCC4 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5); /* 0x03DCC6 asr.l d2,d0 */
        r->d[1] += r->d[0];                        /* 0x03DCC8 add.l d0,d1 */
        wr32(m, a4 + 0x18u, r->d[1]);              /* 0x03DCCA */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[1]); /* 0x03DCCE */

        r->d[1] = rd32(m, a4 + 0x1Cu);             /* 0x03DCD2 */
        r->d[0] = rd32(m, a4 + 0x74u) - r->d[1];   /* 0x03DCD6..0x03DCDA */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5); /* 0x03DCDC asr.l d2,d0 */
        r->d[1] += r->d[0];                        /* 0x03DCDE add.l d0,d1 */
        wr32(m, a4 + 0x1Cu, r->d[1]);              /* 0x03DCE0 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x03DCE4 */
    }

L_03DE60:
    {
        uint8_t c = (uint8_t)((rd8(m, a4 + 0x69u) + 1u) & 7u); /* 0x03DE60..0x03DE64 */
        wr8(m, a4 + 0x69u, c);
        if (c == 0u) {                             /* 0x03DE6A bne $3de94 */
            uint32_t tgt;
            push_long(m, r, 0x0003DE72u);          /* 0x03DE6C jsr $3a8ea.l */
            sub_03A8EA(m, r);
            tgt = r->a[1];
            wr32(m, a4 + 0x64u, tgt);              /* 0x03DE72 move.l a1,$64(a4) */
            r->d[0] = rd32(m, a4 + 0x08u);         /* 0x03DE76 movem.l $8(a4),d0-d1 */
            r->d[1] = rd32(m, a4 + 0x0Cu);
            r->d[2] = rd32(m, tgt + 0x08u);        /* 0x03DE7C movem.l ([$64,a4],$8),d2-d3 */
            r->d[3] = rd32(m, tgt + 0x0Cu);
            push_long(m, r, 0x0003DE8Cu);          /* 0x03DE86 jsr $a6c2.l */
            Gl_00A6C2(m, r);
            wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);  /* 0x03DE8C move.b d0,$68(a4) */
            wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]); /* 0x03DE90 move.w d1,$6a(a4) */
        }
    }

    push_long(m, r, 0x0003DE9Au);                  /* 0x03DE94 jsr $25632.l */
    Gl_025632(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x03DE9A move.w d1,d0 */
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x03DE9C beq $3deb6 */
        uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu); /* 0x03DE9E andi.w #$3fff,d0 */
        int16_t hp;
        r->d[0] = set_word(r->d[0], dmg);
        hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg); /* 0x03DEA2 sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0) {                              /* 0x03DEA6 bmi $3df16 */
            return -1;                             /* 0x03DF16 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {    /* 0x03DEAA..0x03DEAE */
            wr16(m, a4 + 0x3Au, 1u);               /* 0x03DEB0 move.w #$1,$3a(a4) */
        }
    }

    /* 0x03DEB6 */
    r->d[5] = (uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u)) >> 4; /* 0x03DEB6..0x03DEBE */
    r->a[0] = 0x000C0E08u;                         /* 0x03DEC0 lea.l $c0e08.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03DEC6 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x0003DED2u);                  /* 0x03DECC jsr $2bf90.l */
    if (sub_02BF90(m, r) < 0) {
        return -1;
    }

    {
        uint16_t d3w = rd16(m, a4 + 0x46u);        /* 0x03DED2 move.w $46(a4),d3 */
        int16_t d0w = (int16_t)rd16(m, a4 + 0x3Au); /* 0x03DED6 move.w $3a(a4),d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0w);
        if (d0w >= 0) {                            /* 0x03DEDA bmi $3dee6 */
            d0w = (int16_t)(d0w - 1);              /* 0x03DEDC subq.w #$1,d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)d0w);
            wr16(m, a4 + 0x3Au, (uint16_t)d0w);    /* 0x03DEDE move.w d0,$3a(a4) */
            if (d0w >= 0) {                        /* 0x03DEE2 bmi $3dee6 */
                r->d[3] = 2u;                      /* 0x03DEE4 moveq #$2,d3 */
                d3w = 2u;
            }
        }
        if (d3w != 2u) {
            r->d[3] = set_word(r->d[3], d3w);
        }
    }

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03DEE6 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x03DEEA move.l $c(a4),d1 */
    push_long(m, r, 0x0003DEF4u);                  /* 0x03DEEE jsr $2da84.l */
    Gl_02DA84(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x03DEF4 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);        /* 0x03DEF8 move.w d1,$26(a4) */

    {
        uint16_t ux = (uint16_t)((uint16_t)r->d[0] + 0x00B8u); /* 0x03DEFC addi.w #$b8,d0 */
        uint16_t uy = (uint16_t)((uint16_t)r->d[1] + 0x0100u); /* 0x03DF08 addi.w #$100,d1 */
        r->d[0] = set_word(r->d[0], ux);
        if (ux > 0x0170u) {                        /* 0x03DF00 cmpi.w #$170,d0 ; bhi $3df34 */
            wr16(m, a4, 0u);                       /* 0x03DF34 clr.w (a4) */
            r->a[7] += 4u;                         /* 0x03DF36 rts */
            return 0;
        }
        r->d[1] = set_word(r->d[1], uy);
        if (uy > 0x0200u) {                        /* 0x03DF0C cmpi.w #$200,d1 ; bhi $3df34 */
            wr16(m, a4, 0u);                       /* 0x03DF34 clr.w (a4) */
            r->a[7] += 4u;                         /* 0x03DF36 rts */
            return 0;
        }
    }

    r->a[7] += 4u;                                 /* 0x03DF14 rts */
    return 0;
}
