/* ROM 0x04DCAA: reset stage object (A2) script cursor to entry offset at A6+0x0C and dispatch handler ([A4]). */
#include "kk_auto.h"

/* ROM 0x04DC16: compute camera-relative screen (D2, D3) from object (A6+0, A6+2) with parallax or scroll layer. */
static int helper_04DC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d1w, d2w, d3w;
    uint8_t idx;
    int32_t prod;

    r->d[1] &= 0xFFFF0000u;                                        /* 0x04DC16 clr.w d1 */
    idx = rd8(m, a6 + 5u);                                         /* 0x04DC18 move.b $5(a6),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | idx;

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a6));           /* add.w (a6),d2 */
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a6 + 2u));      /* add.w $2(a6),d3 */

    if ((idx & 0x80u) != 0u) {                                     /* 0x04DC1C bpl.b $4dc58 */
        uint8_t layer = rd8(m, a6 + 4u);                           /* 0x04DC1E move.b $4(a6),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | layer;
        switch (layer) {                                           /* 0x04DC22 jmp ([$5dc06,pc,d1.w*4]) */
        case 0u:
        case 2u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));         /* 0x04DC2E sub.w -$7ec4(a5),d2 */
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));         /* 0x04DC32 sub.w -$7ecc(a5),d3 */
            break;
        case 1u:
            /* 0x04DC3E */
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7ED4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EDCu));
            break;
        case 3u:
            /* 0x04DC4E (not run in this copy, not counted here: validated in another file) */
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EB4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EBCu));
            break;
        default:
            return -1;
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;                                             /* rts */
        return 0;
    }

    d2w = (uint16_t)(d2w - 0x00A0u);                               /* 0x04DC5E subi.w #$a0,d2 */
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));                 /* 0x04DC62 sub.w -$7ec4(a5),d2 */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04DC66 muls.w */
    prod <<= 4;                                                    /* 0x04DC6C asl.l #$4,d2 */
    r->d[2] = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);     /* 0x04DC6E swap d2 */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);               /* 0x04DC70 addi.w #$a0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04DC74 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x04DC78 rts */
    return 0;
}

/* ROM 0x04DBA4: transform stage object coords, check horizontal visibility, and draw frame via Kk_003E3C. */
static int helper_04DBA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint16_t d0w, d1w, d2w, d5w;
    uint32_t a0;
    int8_t w8;
    int rc;

    push_long(m, r, 0x0004DBA8u);                                  /* 0x04DBA4 jsr $4dc16(pc) */
    rc = helper_04DC16(m, r);
    if (rc < 0) {
        return rc;
    }

    d1w = rd16(m, a2 + 4u);                                        /* 0x04DBA8 move.w $4(a2),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)rd8(m, a6 + (int32_t)(int16_t)d1w);            /* 0x04DBAC..0x04DBAE moveq #0,d0 ; move.b (a6,d1.w),d0 */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 6u));                      /* 0x04DBB2 add.w $6(a6),d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, d0w);                                          /* 0x04DBB6 move.w d0,-(a7) */

    a0 = 0x000A3FC4u;                                              /* 0x04DBB8 lea.l $a3fc4.l,a0 */
    r->a[0] = a0;
    d1w = rd16(m, a0 + (int32_t)(int16_t)d0w * 8 + 4u);            /* 0x04DBBE move.w $4(a0,d0.w*8),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    w8 = (int8_t)rd8(m, rd32(m, a0 + (int32_t)(int16_t)d0w * 8));  /* 0x04DBC2 move.b ([a0,d0.w*8]),d0 */
    d0w = (uint16_t)((int16_t)w8 + 1);                             /* 0x04DBC6..0x04DBC8 ext.w d0 ; addq.w #1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d5w = (uint16_t)(r->d[5] & 0xFFFFu);
    if ((d5w & 0x0100u) != 0u) {                                   /* 0x04DBCC..0x04DBD0 btst.b #8,d5 ; beq */
        d0w = (uint16_t)((d0w << 4) + d1w);                        /* 0x04DBD2..0x04DBD4 lsl.w #4,d0 ; add.w d1,d0 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04DBD6 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d2w <= (int16_t)d0w) {                        /* 0x04DBD8..0x04DBDA cmp.w d0,d2 ; ble */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        d1w = (uint16_t)(-(int16_t)d1w + 0x0140);                  /* 0x04DBDC..0x04DBDE neg.w d1 ; addi.w #$140,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d2w >= (int16_t)d1w) {                        /* 0x04DBE2..0x04DBE4 cmp.w d1,d2 ; bge */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));             /* 0x04DBE6 move.w (a7)+,d0 */
        r->a[7] += 2u;
        return Kk_003E3C(m, r);                                    /* 0x04DBE8 jmp $3e3c.w */
    }

    /* 0x04DBEC */
    if ((int16_t)d2w <= (int16_t)d1w) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d2w >= (int16_t)d0w) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    return Kk_003E3C(m, r);
}

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static int helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

/* ROM 0x04DAB2: initialize static script cursor in A2+4 from A0 and A6. */
static int helper_04DAB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAB2 lea.l $4(a2),a1 */
    uint32_t d0 = r->a[0] - r->a[6];                               /* 0x04DAB6..0x04DAB8 move.l a0,d0 ; sub.l a6,d0 */

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DABA move.w d0,(a1) */
    r->a[0] += 2u;                                                 /* 0x04DABC addq.l #2,a0 */
    d0 = set_word(d0, (uint16_t)(d0 + 2u));                        /* 0x04DABE addq.w #2,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAC0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAC4 rts */
    return 0;
}

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2),a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0,d0 ; sub.l a6,d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0,(a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0),$4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0,d0 ; sub.l a6,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
    return 0;
}

/* ROM 0x04DB6C: randomize delay word (A1+2) and loop count byte (A1+5) from descriptor A4 via 0x001FFA. */
static int helper_04DB6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t prod;
    uint16_t d0w, d1w;

    push_long(m, r, r->d[1]);                                      /* 0x04DB6C movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);

    push_long(m, r, 0x0004DB74u);                                  /* 0x04DB70 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d1w = rd16(m, a4 + 4u);                                        /* 0x04DB74 move.w $4(a4),d1 */
    prod = (uint32_t)d0w * (uint32_t)d1w;                         /* 0x04DB78 mulu.w d1,d0 */
    prod = (prod >> 16) | (prod << 16);                            /* 0x04DB7A swap d0 */
    d1w = rd16(m, a4 + 6u);                                        /* 0x04DB7C move.w $6(a4),d1 */
    d0w = (uint16_t)((prod & 0xFFFFu) + d1w);                      /* 0x04DB80 add.w d1,d0 */
    r->d[0] = set_word(prod, d0w);
    wr16(m, a1 + 2u, d0w);                                         /* 0x04DB82 move.w d0,$2(a1) */

    push_long(m, r, 0x0004DB8Au);                                  /* 0x04DB86 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d1w = (uint16_t)rd8(m, a4 + 8u);                               /* 0x04DB8A..0x04DB8C moveq #0,d1 ; move.b $8(a4),d1 */
    prod = (uint32_t)d0w * (uint32_t)d1w;                         /* 0x04DB90 mulu.w d1,d0 */
    prod = (prod >> 16) | (prod << 16);                            /* 0x04DB92 swap d0 */
    d1w = (uint16_t)rd8(m, a4 + 9u);                               /* 0x04DB94 move.b $9(a4),d1 */
    d0w = (uint16_t)((prod & 0xFFFFu) + d1w);                      /* 0x04DB98 add.w d1,d0 */
    wr8(m, a1 + 5u, (uint8_t)d0w);                                 /* 0x04DB9A move.b d0,$5(a1) */

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x04DB9E movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x04DBA2 rts */
    return 0;
}

/* ROM 0x04DAF6: step animation frame timer at A2+4 (and advance/loop cursor). */
static int helper_04DAF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DAF6 lea.l $4(a2),a1 */
    uint32_t a6 = r->a[6];
    uint16_t w, d0w, d1w;
    uint8_t b;

    r->a[1] = a1;
    w = rd16(m, a1 + 2u);                                          /* 0x04DAFA tst.w $2(a1) */
    if (w != 0u) {                                                 /* 0x04DAFE bne.b $4db24 */
        /* 0x04DB24 (not run in this copy, not counted here: validated in another file) */
        wr16(m, a1 + 2u, (uint16_t)(w - 1u));
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    b = (uint8_t)(rd8(m, a1 + 4u) - 1u);                           /* 0x04DB00 subq.b #$1,$4(a1) */
    wr8(m, a1 + 4u, b);
    if (b != 0u) {                                                 /* 0x04DB04 bne.b $4db22 */
        r->a[7] += 4u;                                             /* 0x04DB22 rts */
        return 0;
    }
    /* 0x04DB06 (not run in this copy, not counted here: validated in another file) */
    d0w = rd16(m, a1);
    d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
    if ((d1w & 0x8000u) != 0u) {
        d1w = (uint16_t)(d1w + d1w);
        d0w = (uint16_t)(d0w + d1w);
        d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
    }
    d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a1 + 4u, (uint8_t)(d1w & 0xFFu));
    d0w = (uint16_t)(d0w + 2u);
    wr16(m, a1, d0w);
    r->d[0] = 0u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04DB2C: step randomized animation frame timer at A2+4 (and advance/loop cursor). */
static int helper_04DB2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DB2C lea.l $4(a2),a1 */
    uint32_t a6 = r->a[6];
    uint16_t w, d0w, d1w;
    uint8_t b;

    r->a[1] = a1;
    w = rd16(m, a1 + 2u);                                          /* 0x04DB30 tst.w $2(a1) */
    if (w != 0u) {                                                 /* 0x04DB34 bne.b $4db64 */
        wr16(m, a1 + 2u, (uint16_t)(w - 1u));                      /* 0x04DB64 subq.w #$1,$2(a1) */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x04DB68 moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x04DB6A rts */
        return 0;
    }
    /* 0x04DB36 (not run in this copy, not counted here: validated in another file) */
    b = (uint8_t)(rd8(m, a1 + 4u) - 1u);
    wr8(m, a1 + 4u, b);
    if (b != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    d0w = rd16(m, a1);
    d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
    if ((d1w & 0x8000u) != 0u) {
        d1w = (uint16_t)(d1w + d1w);
        d0w = (uint16_t)(d0w + d1w);
        d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
        b = (uint8_t)(rd8(m, a1 + 5u) - 1u);
        wr8(m, a1 + 5u, b);
        if ((int8_t)b < 0) {
            r->d[0] = set_word(r->d[0], d0w);                      /* 0x04DB46 add.w d1, d0: 0x04DB6C saves D0-D1 */
            r->d[1] = set_word(r->d[1], d1w);                      /* 0x04DB48 move.w $2(a6, d0.w), d1 */
            push_long(m, r, 0x0004DB56u);
            helper_04DB6C(m, r);
        }
    }
    d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a1 + 4u, (uint8_t)(d1w & 0xFFu));
    d0w = (uint16_t)(d0w + 2u);
    wr16(m, a1, d0w);
    r->d[0] = 0u;
    r->a[7] += 4u;
    return 0;
}

/* jmp (a1): the next step of the script. Kk_04DCAA contains the starts 0x04DD50, 0x04DEAC, 0x04DECA and 0x04DF2C only behind its own
 * jump, so a step without an entry of its own leaves with r->pc = its address */
static int script_step(const f3mem_t *m, f3regs_t *r, uint32_t a1)
{
    const uint32_t sp = r->a[7];
    int rc;

    r->pc = a1;
    switch (a1) {
    case 0x04DCD8u: rc = Kk_04DCD8(m, r); break;
    case 0x04DCF0u: rc = Kk_04DCF0(m, r); break;
    case 0x04DD08u: rc = Kk_04DD08(m, r); break;
    case 0x04DD2Cu: rc = Kk_04DD2C(m, r); break;
    case 0x04DD7Cu: rc = Kk_04DD7C(m, r); break;
    case 0x04DDB0u: rc = Kk_04DDB0(m, r); break;
    case 0x04DDD2u: rc = Kk_04DDD2(m, r); break;
    case 0x04DE6Au: rc = Kk_04DE6A(m, r); break;
    case 0x04DE88u: rc = Kk_04DE88(m, r); break;
    case 0x04DEACu: rc = Kk_04DEAC(m, r); break;
    case 0x04DF04u: rc = Kk_04DF04(m, r); break;
    case 0x04DF2Cu: rc = Kk_04DF2C(m, r); break;
    default: return 0;
    }
    if (rc == 0 && r->pc == a1 && r->a[7] == sp + 4u) r->pc = rd32(m, sp); /* that step ended with an rts */
    return rc;
}

int Kk_04DCAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DCAA movea.l -$8(a2),a6 */
    uint32_t a4, a1, d0;
    int rc;

    const uint32_t ret = r->pc == 0x0004DBA4u || r->pc == 0x0004DECAu ? rd32(m, r->a[7]) : 0u; /* started inside: its rts sets the pc */

    if (r->pc == 0x0004DBA4u) { rc = helper_04DBA4(m, r); if (rc >= 0) r->pc = ret; return rc; } /* bra.w from 0x04E0D8, 0x04E298, 0x04E29C */
    if (r->pc == 0x0004DECAu) { a6 = r->a[6]; a1 = 0x0004DECAu; goto step; } /* jmp ([a4]) of the other handlers */
    r->a[6] = a6;
    wr16(m, a2 - 4u, 0x000Au);                                     /* 0x04DCAE move.w #$a,-$4(a2) */
    a4 = a6 + 0x0Cu;                                               /* 0x04DCB4 lea.l $c(a6),a4 */
    a4 = (uint32_t)((int32_t)a4 + (int32_t)(int16_t)rd16(m, a4));  /* 0x04DCB8 adda.w (a4),a4 */
    r->a[4] = a4;
    r->a[0] = a4 + 4u;                                             /* 0x04DCBA lea.l $4(a4),a0 */
    d0 = a4 - a6;                                                  /* 0x04DCBE..0x04DCC0 move.l a4,d0 ; sub.l a6,d0 */
    wr16(m, a2, (uint16_t)d0);                                     /* 0x04DCC2 move.w d0,(a2) */
    d0 = set_word(d0, (uint16_t)(d0 + 4u));                        /* 0x04DCC4 addq.w #$4,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DCC6 move.w d0,$2(a2) */
    a1 = rd32(m, a4);                                              /* 0x04DCCA jmp ([a4]) */

step:
    switch (a1) {
    case 0x0004DD50u:                                              /* 0x04DD50 */
        wr32(m, a2 - 0x0Cu, 0x0004DD5Eu);                          /* 0x04DD50 move.l #$4dd5e,-$c(a2) */
        push_long(m, r, 0x0004DD5Cu);                              /* 0x04DD58 jsr $4dab2(pc) */
        rc = helper_04DAB2(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[2] = 0u;                                              /* 0x04DD6A moveq #0,d2 */
        r->d[3] = 0u;                                              /* 0x04DD6C moveq #0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DD6E..0x04DD70 */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DD74 move.w $a(a6),d5 */
        return helper_04DBA4(m, r);                                /* 0x04DD78 bra.w $4dba4 */

    case 0x0004DEACu:                                              /* 0x04DEAC */
        return Kk_04DEAC(m, r);

    case 0x0004DECAu:                                              /* 0x04DECA */
        wr32(m, a2 - 0x0Cu, 0x0004DED8u);                          /* 0x04DECA move.l #$4ded8,-$c(a2) */
        push_long(m, r, 0x0004DED6u);                              /* 0x04DED2 jsr $4dad0(pc) */
        rc = helper_04DAD0(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[2] = 0u;                                              /* 0x04DEE4 moveq #0,d2 */
        r->d[3] = 0u;                                              /* 0x04DEE6 moveq #0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DEE8..0x04DEEA */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DEEE move.w $a(a6),d5 */
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                   /* 0x04DEF2..0x04DEF8 btst.b #0,$13a9(a5) ; bne */
            push_long(m, r, 0x0004DF00u);                          /* 0x04DEFC jsr $4daf6(pc) */
            rc = helper_04DAF6(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        rc = helper_04DBA4(m, r);
        if (ret != 0u && rc >= 0) r->pc = ret;
        return rc;                                /* 0x04DF00 bra.w $4dba4 */

    case 0x0004DF2Cu:                                              /* 0x04DF2C */
        wr32(m, a2 - 0x0Cu, 0x0004DF3Eu);                          /* 0x04DF2C move.l #$4df3e,-$c(a2) */
        r->a[0] += 6u;                                             /* 0x04DF34 lea.l $6(a0),a0 */
        push_long(m, r, 0x0004DF3Cu);                              /* 0x04DF38 jsr $4dac6(pc) */
        push_long(m, r, 0x0004DACAu);                              /* 0x04DAC6 jsr $4dad0(pc) */
        helper_04DAD0(m, r);
        push_long(m, r, 0x0004DACEu);                              /* 0x04DACA jsr $4db6c(pc) */
        helper_04DB6C(m, r);
        r->a[7] += 4u;                                             /* 0x04DACE rts */
        r->d[2] = 0u;                                              /* 0x04DF4A moveq #0,d2 */
        r->d[3] = 0u;                                              /* 0x04DF4C moveq #0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DF4E..0x04DF50 */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DF54 move.w $a(a6),d5 */
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                   /* 0x04DF58..0x04DF5E btst.b #0,$13a9(a5) ; bne */
            push_long(m, r, 0x0004DF66u);                          /* 0x04DF62 jsr $4db2c(pc) */
            rc = helper_04DB2C(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        return helper_04DBA4(m, r);                                /* 0x04DF66 bra.w $4dba4 */

    default:
        return script_step(m, r, a1);
    }
}
