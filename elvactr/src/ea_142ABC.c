/* ROM 0x142ABC: integrate an effect object's velocity pair (+0x16/+0x1A) into
 * its position pair (+0xE/+0x12), clamp the second accumulator at 0x4A0000,
 * then reload the state timer (+0xC) and frame (+0xA) from the per-state tables
 * at 0x142B24 / 0x142B2A / 0x142B5C indexed by the state word at A0+0x4E.
 *
 *   142ABC  D0 = +0x16(A1), D1 = +0x1A(A1)
 *   142AC4  +0xE(A1) += D0, +0x12(A1) += D1, +0x1A(A1) += 0x2000
 *   142AD4  if +0x12 >= 0x4A0000: state = 3, +0x12 = 0x4A0000, +0xA = table1,
 *           queue sound record D1 = table2 with jsr 0x2F3A
 *   142B12  else: count down +0xC and only step the frame when it runs out
 *   142B1E  reload +0xC = frame_table[+0xA] (helper 0x142B44)
 */
#include "ea_auto.h"

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. The word at A5-0x7E1C selects the sign of the correction.
 * (Same helper as the accepted 0x002F8E draft.) */
static void s_3706(const f3mem_t *m, f3regs_t *r)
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

/* ROM 0x003024: sound handler for a command byte < 0x80 without the echo
 * record: voice byte 0x381, pitch 0x486, then 0x488 with the byte at (A0)+2. */
static void s_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint8_t b = rd8(m, a0);

    r->d[0] = 0u;                                      /* 0x003024 moveq #$0,d0 */
    r->d[0] = set_word(r->d[0], b);                    /* 0x003026 move.b (a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x7Fu)); /* 0x003028 */
    wr8(m, a5 - 0x7EACu + (uint16_t)r->d[0], b);       /* 0x003030 move.b (a0),(a2,d0.w) */

    wr16(m, a5 - 0x7E2Cu, 0x0381u);                    /* 0x003038 move.w #$381,(a2)+ */
    wr8(m, a5 - 0x7E2Au, b);                           /* 0x00303C move.b (a0),(a2)+ */
    push_long(m, r, 0x003042u);                        /* 0x00303E bsr.w $2e8c */
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                         /* 0x003042 clr.w */
    wr16(m, a5 - 0x7E1Au, 0u);                         /* 0x003046 clr.w */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));             /* 0x00304A move.b $1(a0),-$7e19(a5) */

    push_long(m, r, 0x003054u);                        /* 0x003050 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);                    /* 0x003054 move.w #$486,(a2)+ */
    wr8(m, a5 - 0x7E2Au, b);                           /* 0x00305C move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));        /* 0x00305E move.b -$7e18(a5),(a2)+ */
    push_long(m, r, 0x003066u);                        /* 0x003062 bsr.w $2e8c */
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);                    /* 0x003066 move.w #$488,(a2)+ */
    wr8(m, a5 - 0x7E2Au, b);                           /* 0x00306E move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));             /* 0x003070 move.b $2(a0),(a2)+ */
    push_long(m, r, 0x003078u);                        /* 0x003074 bsr.w $2e8c */
    Ea_002E8C(m, r);

    r->a[7] += 4u;                                     /* 0x003078 rts */
}

/* ROM 0x00307A: sound handler for a 2-record sequence (0x58F from the
 * A5+0x9E8F/A5+0x9EAE voice tables when both hold a nonzero entry, then 0x68D
 * and 0x68E) plus the duration written back through the two pushed voice
 * addresses: 0x3C for a zero byte, 0x3C*n for a positive one, as-is when
 * negative. */
static void s_307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t pa, pb;
    uint16_t idx;
    uint8_t v;
    int8_t sb;

    r->d[0] = 0u;                                      /* 0x00307A moveq #$0,d0 */
    r->d[0] = set_word(r->d[0], rd8(m, a0));           /* 0x00307C move.b (a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x00307E subi.w #1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3)); /* 0x003082 asl.w #3 */
    /* 0x003084 add.b $2(a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(uint8_t)((uint8_t)r->d[0] + rd8(m, a0 + 2u)));
    idx = (uint16_t)r->d[0];

    /* 0x003088/0x00308E pea.l <word table>+idx*2 ; pea.l <byte table>+idx */
    pa = 0x411EAEu + (uint32_t)(int16_t)idx * 2u;      /* a5+0x9EAE */
    pb = 0x411E8Fu + (uint32_t)(int16_t)idx;           /* a5+0x9E8F */
    push_long(m, r, pa);
    push_long(m, r, pb);

    if (rd16(m, pa) != 0u) {                           /* 0x003094 tst.w ; beq 0x30B8 */
        v = rd8(m, pb);                                /* 0x00309C move.b (a2,d0.w),d0 */
        r->d[0] = set_word(r->d[0], v);
        if (v != 0u) {                                 /* 0x0030A2 beq 0x30B8 */
            wr16(m, a5 - 0x7E2Cu, 0x058Fu);            /* 0x0030A8 move.w #$58F,(a2)+ */
            wr8(m, a5 - 0x7E2Au, rd8(m, a0));          /* 0x0030AC */
            wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));     /* 0x0030AE */
            wr8(m, a5 - 0x7E28u, v);                   /* 0x0030B2 move.b d0,(a2)+ */
            push_long(m, r, 0x0030B8u);                /* 0x0030B4 bsr.w $2e8c */
            Ea_002E8C(m, r);
        }
    }

    wr16(m, a5 - 0x7E2Cu, 0x068Du);                    /* 0x0030BC move.w #$68D,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x0030C0 */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));             /* 0x0030C2 */
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));             /* 0x0030C6 */
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));             /* 0x0030CA */
    push_long(m, r, 0x0030D2u);                        /* 0x0030CE bsr.w $2e8c */
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                    /* 0x0030D2 move.w #$ffff,-$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                         /* 0x0030D8 clr.w */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));             /* 0x0030DC */
    push_long(m, r, 0x0030E6u);                        /* 0x0030E2 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);                    /* 0x0030EA move.w #$68E,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                  /* 0x0030EE */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));             /* 0x0030F0 */
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));             /* 0x0030F4 */
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));        /* 0x0030F8 */
    push_long(m, r, 0x003100u);                        /* 0x0030FC bsr.w $2e8c */
    Ea_002E8C(m, r);

    r->a[2] = rd32(m, r->a[7]);                        /* 0x003100 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));                  /* 0x003102 move.b $5(a0),(a2) */
    r->a[2] = rd32(m, r->a[7]);                        /* 0x003106 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    r->d[0] = 0u;                                      /* 0x003108 moveq #$0,d0 */
    sb = (int8_t)rd8(m, a0 + 6u);                      /* 0x00310A/0x00310E ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)sb);
    if (sb > 0) {                                      /* 0x003112 bne -> 0x3116 */
        r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)sb * 0x3C)); /* 0x003116 muls.w */
    } else if (sb == 0) {                              /* 0x003114 moveq #1,d0 */
        r->d[0] = set_word(r->d[0], 1u);
        r->d[0] = set_word(r->d[0], 0x003Cu);          /* 0x003116 muls.w #$3c */
    }
    wr16(m, r->a[2], (uint16_t)r->d[0]);               /* 0x00311A move.w d0,(a2) */
    r->a[7] += 4u;                                     /* 0x00311C rts */
}

/* ROM 0x002F3A: queue sound command <arg> into the DPRAM stream. Arg is the
 * word at 4(A7) (the caller's stack argument); the routine leaves everything
 * alone when A5-0x7EB0 is set or the index is negative / above ROM word
 * 0x8334. A5-0x7EB4 points at the long offset table, and the first byte of the
 * selected record indexes the handler table at 0x2F84 (offsets from there). */
static void s_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t arg, off;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);
    wr32(m, r->a[7] + 20u, a2);

    if (rd8(m, a5 - 0x7EB0u) == 0u) {                  /* 0x002F3E tst.b ; bne */
        arg = rd16(m, r->a[7] + 0x1Cu);                /* 0x002F44 move.w $1c(a7),d0 */
        if ((int16_t)arg >= 0                          /* 0x002F48 bmi */
            && (int16_t)arg <= (int16_t)rd16(m, 0x8334u)) { /* 0x002F4A..0x002F52 */
            a1 = 0xC00000u;                            /* 0x002F54 lea.l $c00000.l,a1 */
            d1 = set_word(d1, rd16(m, a1 + 0x480u));   /* 0x002F5A move.w $480(a1),d1 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 1)); /* 0x002F5E lsr.w #1 */
            a0 = rd32(m, a5 - 0x7EB4u);                /* 0x002F60 movea.l -$7eb4(a5),a0 */
            /* 0x002F64 movea.l (a0,d0.w*4),a0 */
            a0 = rd32(m, a0 + (uint32_t)(int16_t)arg * 4u);
            d0 = 0u;                                   /* 0x002F68 moveq #$0,d0 */
            d0 = set_word(d0, rd8(m, a0));             /* 0x002F6A move.b (a0)+,d0 */
            a0 += 1u;
            /* 0x002F6C move.w $2f84(pc,d0.w),d0 ; 0x002F74 jsr $2f84(pc,d0.w) */
            off = rd16(m, 0x2F84u + (uint16_t)(uint16_t)d0 * 2u);
            /* The table's five entries are the only reachable handlers; a
             * corrupt command stream (byte >= 5) would jump into code. */
            switch ((int16_t)off) {
            case 0x000A: push_long(m, r, 0x002F78u); Ea_002F8E(m, r); break;
            case 0x00A0: push_long(m, r, 0x003024u); s_3024(m, r); break;
            case 0x00F6: push_long(m, r, 0x00307Au); s_307A(m, r); break;
            case 0x019A: push_long(m, r, 0x00311Eu); Ea_00311E(m, r); break;
            case 0x01B0: break;                        /* 0x003134: bare rts */
            default: break;
            }
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x002F78 */
            wr16(m, a1 + 0x480u, (uint16_t)d1);        /* 0x002F7A move.w d1,$480(a1) */
        }
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                 /* 0x002F82 rts */
}

/* ROM 0x142B44: +0xC(A1) = word table[state][+0xA(A1)], where the state word
 * at A0+0x4E indexes the long pointer table at 0x142B5C. */
static void s_142B44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint32_t a2;

    d0 = set_word(d0, rd16(m, a0 + 0x4Eu));            /* 0x142B44 move.w $4e(a0),d0 */
    a2 = rd32(m, 0x142B5Cu + (uint32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x142B48 */
    d0 = set_word(d0, rd16(m, a1 + 0x0Au));            /* 0x142B50 move.w $a(a1),d0 */
    /* 0x142B54 move.w (a2,d0.w*2),$c(a1) */
    wr16(m, a1 + 0x0Cu,
         rd16(m, a2 + (uint32_t)(int16_t)(uint16_t)d0 * 2u));

    r->d[0] = d0;
    r->a[2] = a2;
    r->a[7] += 4u;                                     /* 0x142B5A rts */
}

int Ea_142ABC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t idx;

    d0 = rd32(m, a1 + 0x16u);                          /* 0x142ABC move.l $16(a1),d0 */
    d1 = rd32(m, a1 + 0x1Au);                          /* 0x142AC0 move.l $1a(a1),d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a1 + 0x0Eu, rd32(m, a1 + 0x0Eu) + d0);     /* 0x142AC4 add.l d0,$e(a1) */
    wr32(m, a1 + 0x12u, rd32(m, a1 + 0x12u) + d1);     /* 0x142AC8 add.l d1,$12(a1) */
    wr32(m, a1 + 0x1Au, rd32(m, a1 + 0x1Au) + 0x2000u); /* 0x142ACC addi.l #$2000 */

    if ((int32_t)rd32(m, a1 + 0x12u) >= 0x4A0000) {    /* 0x142AD4/0x142ADC blt */
        wr16(m, a1 + 0x08u, 3u);                       /* 0x142AE0 move.w #$3,$8(a1) */
        wr32(m, a1 + 0x12u, 0x4A0000u);                /* 0x142AE6 move.l #$4a0000 */
        d0 = set_word(d0, rd16(m, a0 + 0x4Eu));        /* 0x142AEE move.w $4e(a0),d0 */
        idx = (uint16_t)d0;
        /* 0x142AF2 move.w $142b24(pc,d0.w),$a(a1) */
        wr16(m, a1 + 0x0Au,
             rd16(m, 0x142B24u + (uint32_t)(int16_t)idx * 2u));
        /* 0x142AFC move.w $142b2a(pc,d0.w),d1 */
        d1 = set_word(d1, rd16(m, 0x142B2Au + (uint32_t)(int16_t)idx * 2u));
        r->d[0] = d0;
        r->d[1] = d1;

        push_word(m, r, (uint16_t)d1);                 /* 0x142B04 move.w d1,-(a7) */
        push_long(m, r, 0x142B0Cu);                    /* 0x142B06 jsr $2f3a.l */
        s_2F3A(m, r);
        r->a[7] += 2u;                                 /* 0x142B0C addq.l #$2,a7 */
    } else {
        wr16(m, a1 + 0x0Cu,                            /* 0x142B12 subq.w #$1,$c(a1) */
             (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u));
        if ((int16_t)rd16(m, a1 + 0x0Cu) > 0)           /* 0x142B16 bgt.w $142b22 */
            goto done;
        wr16(m, a1 + 0x0Au,                            /* 0x142B1A addq.w #$1,$a(a1) */
             (uint16_t)(rd16(m, a1 + 0x0Au) + 1u));
    }

    /* 0x142B1E bsr.w $142b44 */
    push_long(m, r, 0x142B22u);
    s_142B44(m, r);

done:
    r->a[7] = r->a[7] + 4u;                            /* 0x142B22 rts */
    return 0;
}
