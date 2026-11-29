/* ROM 0x0BE906: per-frame input latch for the object at A4. 0x0C2872 builds
 * the raw port word (with the low byte inverted) into D7, D6 counts the two
 * "shift" bits (0x400/0x800) and each sets D6 = 1 and queues sound command
 * 0xB2 through 0x002F3A; D6 then steps the A4+0x4E selector, which is clamped
 * to {-1,0} (the 0xBF336 pair, -1 wrapping to 2) and stepped within the
 * A3+0x4E/A3 window using the 0xBF33A limit of 2. A timeout at A4+0x4C turns
 * the object off unless bit 12 asks for the exit (A5+0x1BEE / stage 5). */
#include "ea_auto.h"

/* 0x0C2872: D0.w = port byte << 8 | port byte, low byte inverted; the byte
 * pair comes from A5-0x7F47/-0x7F48 (A4+0x04 == 0) or -0x7F43/-0x7F44. */
static void h_C2872(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 4u) == 0u) {                   /* 0x0C2872 tst.w/bne */
        uint32_t d0 = (uint32_t)rd8(m, a5 - 0x7F47u);   /* 0x0C2878 */
        d0 = (d0 << 8) & 0xFFFFu;                       /* 0x0C287C lsl.w #$8 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[0] = set_word(r->d[0], rd8(m, a5 - 0x7F48u));  /* 0x0C287E */
    } else {
        uint32_t d0 = (uint32_t)rd8(m, a5 - 0x7F43u);   /* 0x0C2884 */
        d0 = (d0 << 8) & 0xFFFFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[0] = set_word(r->d[0], rd8(m, a5 - 0x7F44u));  /* 0x0C288A */
    }
    /* 0x0C288E not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~r->d[0];
}

/* 0x003706: refresh the A5-0x7E18 ramp byte from the A5-0x7F2A rate and the
 * A5-0x7E1A counter (signed interpolation, rounded by ASR #8). */
static void h_3706(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    int16_t d0 = (int16_t)rd16(m, a5 - 0x7F2Au);    /* 0x00370C */
    int16_t rate = (int16_t)rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {              /* 0x003710 beq */
        d0 = (int16_t)(d0 - 0x20);
        if (d0 >= 0)                                 /* 0x00371A bge */
            goto L_DONE;
        d0 = (int16_t)((int32_t)d0 * rate);          /* 0x00371C muls.w */
        d0 = (int16_t)(d0 >> 8);                     /* 0x003720 asr.w #$8 */
        d0 = (int16_t)(d0 + rate);                   /* 0x003722 */
    } else {
        d0 = (int16_t)(d0 - 0x20);
        if (d0 <= 0)                                 /* 0x00372C ble */
            goto L_DONE;
        d0 = (int16_t)((int32_t)d0 * rate);          /* 0x00372E */
        d0 = (int16_t)(d0 >> 8);                     /* 0x003732 */
        d0 = (int16_t)(0u - (uint16_t)d0);           /* 0x003734 neg.w */
        d0 = (int16_t)(d0 + rate);                   /* 0x003736 */
    }
L_DONE:
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x7Fu));    /* 0x003740 andi.b/0x003744 */
}

/* 0x002E8C is already translated: queue the A5-0x7E2C block to A1+D1. */
static void h_q2E8C(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    (void)Ea_002E8C(m, r);
}

/* Append "<id> <byte>" (the 0x381 queue header) at A5-0x7E2C. */
static uint32_t h_hdr(const f3mem_t *m, uint32_t a5, uint16_t hdr, uint8_t b0)
{
    uint32_t a2 = a5 - 0x7E2Cu;

    wr16(m, a2, hdr);
    a2 += 2u;
    wr8(m, a2, b0);
    return a2 + 1u;
}

/* 0x002F8E: "play note" command. */
static void h_2F8E(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    const uint8_t cmd = rd8(m, a0);
    uint32_t d0 = cmd;

    if (d0 & 0x80u) {                               /* 0x002F92 bmi */
        uint8_t d2;
        d0 &= 0x7Fu;                                /* 0x002FD0 andi.b #$7f */
        wr8(m, a5 - 0x7EACu + d0, cmd);             /* 0x002FD8 */
        d2 = (uint8_t)d0;                           /* 0x002FDC move.b d0,d2 */
        (void)h_hdr(m, a5, 0x0381u, cmd);           /* 0x002FE2 */
        h_q2E8C(m, r, 0x002FECu);                   /* 0x002FE8 bsr $2e8c */
        wr16(m, a5 - 0x7E1Cu, 0u);                  /* 0x002FEC */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x002FF0 */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));      /* 0x002FF4 */
        h_3706(m, r);                               /* 0x002FFA bsr $3706 */
        (void)h_hdr(m, a5, 0x0486u, cmd);           /* 0x002FFE */
        {   /* the second header byte is the ramp byte */
            uint32_t a2 = a5 - 0x7E2Cu + 3u;
            wr8(m, a2, rd8(m, a5 - 0x7E18u));
        }
        h_q2E8C(m, r, 0x003010u);                   /* 0x00300C bsr $2e8c */
        (void)h_hdr(m, a5, 0x0486u, cmd);           /* 0x003010 */
        wr8(m, a5 - 0x7E2Cu + 3u, d2);              /* 0x003018 move.b d2 */
        wr8(m, a5 - 0x7E2Cu + 4u, rd8(m, a5 - 0x7E18u));  /* 0x00301A */
        h_q2E8C(m, r, 0x003022u);                   /* 0x00301E bsr $2e8c */
        return;
    }
    wr8(m, a5 - 0x7EACu + d0, cmd);                 /* 0x002F98 */
    (void)h_hdr(m, a5, 0x0381u, cmd);               /* 0x002FA0 */
    h_q2E8C(m, r, 0x002FAAu);                       /* 0x002FA6 bsr $2e8c */
    wr16(m, a5 - 0x7E1Cu, 0u);                      /* 0x002FAA */
    wr16(m, a5 - 0x7E1Au, 0u);                      /* 0x002FAE */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));          /* 0x002FB2 */
    h_3706(m, r);                                   /* 0x002FB8 bsr $3706 */
    (void)h_hdr(m, a5, 0x0486u, cmd);               /* 0x002FBC */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a5 - 0x7E18u));  /* 0x002FC6 */
    h_q2E8C(m, r, 0x002FCEu);                       /* 0x002FCA bsr $2e8c */
}

/* 0x003024: "set instrument" command. */
static void h_3024(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    const uint8_t cmd = rd8(m, a0);
    const uint32_t d0 = (uint32_t)cmd & 0x7Fu;

    wr8(m, a5 - 0x7EACu + d0, cmd);                 /* 0x003030 */
    (void)h_hdr(m, a5, 0x0381u, cmd);               /* 0x003038 */
    h_q2E8C(m, r, 0x003042u);                       /* 0x00303E bsr $2e8c */
    wr16(m, a5 - 0x7E1Cu, 0u);                      /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                      /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));          /* 0x00304A */
    h_3706(m, r);                                   /* 0x003050 bsr $3706 */
    (void)h_hdr(m, a5, 0x0486u, cmd);               /* 0x003054 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a5 - 0x7E18u));  /* 0x00305E */
    h_q2E8C(m, r, 0x003066u);                       /* 0x003062 bsr $2e8c */
    (void)h_hdr(m, a5, 0x0488u, cmd);               /* 0x003066 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u));     /* 0x003070 */
    h_q2E8C(m, r, 0x003078u);                       /* 0x003074 bsr $2e8c */
}

/* 0x00307A: "set volume/envelope" command. */
static void h_307A(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    uint32_t p1, p2;
    uint16_t d0;

    d0 = (uint16_t)rd8(m, a0);                      /* 0x00307C move.b (a0),d0 */
    d0 = (uint16_t)(d0 - 1u);                       /* 0x00307E subi.w #$1 */
    d0 = (uint16_t)(d0 << 3);                       /* 0x003082 asl.w #$3 */
    d0 = (uint16_t)(d0 + (uint16_t)rd8(m, a0 + 2u));/* 0x003084 add.b */
    /* 0x003088 pea.l $9eae(a5,d0.w*2) ; 0x00308E pea.l $9e8f(a5,d0.w) */
    p1 = a5 + 0x9EAEu + (uint32_t)((int32_t)(int16_t)d0 * 2);
    p2 = a5 + 0x9E8Fu + (uint32_t)(int32_t)(int16_t)d0;
    if (rd16(m, p1) == 0u)                          /* 0x003094 beq */
        goto L_0030B8;
    {
        uint16_t v = (uint16_t)(uint32_t)rd8(m, p2);    /* 0x00309C */
        if (v == 0u)
            goto L_0030B8;
        (void)h_hdr(m, a5, 0x058Fu, rd8(m, a0));    /* 0x0030A4 */
        wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u)); /* 0x0030AE */
        wr8(m, a5 - 0x7E2Cu + 4u, (uint8_t)v);      /* 0x0030B2 */
        h_q2E8C(m, r, 0x0030B8u);                   /* 0x0030B4 bsr $2e8c */
    }
L_0030B8:
    (void)h_hdr(m, a5, 0x068Du, rd8(m, a0));        /* 0x0030B8 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u));     /* 0x0030C2 */
    wr8(m, a5 - 0x7E2Cu + 4u, rd8(m, a0 + 3u));     /* 0x0030C6 */
    wr8(m, a5 - 0x7E2Cu + 5u, rd8(m, a0 + 4u));     /* 0x0030CA */
    h_q2E8C(m, r, 0x0030D2u);                       /* 0x0030CE bsr $2e8c */
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                 /* 0x0030D2 */
    wr16(m, a5 - 0x7E1Au, 0u);                      /* 0x0030D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));          /* 0x0030DC */
    h_3706(m, r);                                   /* 0x0030E2 bsr $3706 */
    (void)h_hdr(m, a5, 0x068Eu, rd8(m, a0));        /* 0x0030E6 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u));     /* 0x0030F0 */
    wr8(m, a5 - 0x7E2Cu + 4u, rd8(m, a0 + 5u));     /* 0x0030F4 */
    wr8(m, a5 - 0x7E2Cu + 5u, rd8(m, a5 - 0x7E18u));/* 0x0030F8 */
    h_q2E8C(m, r, 0x003100u);                       /* 0x0030FC bsr $2e8c */
    /* 0x003100 movea.l (a7)+,a2 ; move.b $5(a0),(a2) */
    wr8(m, p2, rd8(m, a0 + 5u));
    /* 0x003106 movea.l (a7)+,a2 ; ... move.w d0,(a2) */
    {
        int16_t v = (int16_t)(uint32_t)rd8(m, a0 + 6u);  /* 0x003108 moveq #0 */
        if (v < 0)                                   /* 0x003110 bmi */
            goto L_00311A;
        if (v == 0)                                  /* 0x003112 bne */
            v = 1;                                   /* 0x003114 moveq #$1 */
        v = (int16_t)((int32_t)v * 0x3C);            /* 0x003116 muls.w */
L_00311A:
        wr16(m, p1, (uint16_t)v);                    /* 0x00311A move.w d0,(a2) */
    }
}

/* 0x00311E: raw byte stream into the DPRAM ring at A1+D1. */
static void h_311E(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t d0 = (uint16_t)(uint32_t)rd8(m, a0);   /* 0x003120 move.b (a0)+,d0 */
    uint32_t d1 = (uint16_t)r->d[1];
    uint32_t p = a0 + 1u;

    do {
        wr8(m, r->a[1] + (d1 & 0x3FFu), rd8(m, p)); /* 0x003124 */
        p++;
        d1 = (d1 + 1u) & 0x3FFu;                    /* 0x003128/0x00312A */
        d0--;
    } while (d0 != 0xFFFFu);                        /* 0x00312E dbra */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
}

/* 0x002F3A: dispatch sound command D0.w (word arg on the stack) through the
 * ROM byte table at (A5-0x7EB4)+id*4 and the 0x2F84 offset table; the DPRAM
 * write index at 0xC00480 is advanced by the handlers. */
static void h_2F3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t entry_sp = r->a[7];
    const uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    const uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t arg, ptr, cmd;

    r->a[7] = entry_sp - 24u;                       /* 0x002F3A movem.l d0-d2/a0-a2 */
    arg = (uint32_t)rd16(m, entry_sp + 2u);         /* 0x002F44 move.w $1c(a7),d0 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                 /* 0x002F3E bne */
        goto L_2F7E;
    if ((int16_t)arg < 0)                           /* 0x002F48 bmi */
        goto L_2F7E;
    if ((int16_t)arg > (int16_t)rd16(m, 0x008334u)) /* 0x002F4A/0x002F50 bgt */
        goto L_2F7E;
    r->a[1] = 0xC00000u;                            /* 0x002F54 lea.l */
    r->d[1] = set_word(r->d[1],                  /* 0x002F5A move.w $480(a1),d1 */
                       (uint16_t)(rd16(m, 0xC00480u) >> 1));
    ptr = rd32(m, a5 - 0x7EB4u);                    /* 0x002F60 movea.l */
    ptr = rd32(m, ptr + arg * 4u);                  /* 0x002F64 movea.l (a0,d0.w*4) */
    r->a[0] = ptr;
    cmd = (uint32_t)rd8(m, ptr);                    /* 0x002F68 moveq #0 ; move.b (a0)+,d0 */
    r->a[0] = ptr + 1u;
    /* 0x002F6C move.w $2f84(pc,d0.w*2),d0 */
    cmd = (uint16_t)rd16(m, 0x2F84u + (uint32_t)((int32_t)(int16_t)cmd * 2));
    r->d[0] = set_word(r->d[0], (uint16_t)cmd);
    switch (0x2F84u + (uint32_t)(int32_t)(int16_t)cmd) {
    case 0x002F8Eu: h_2F8E(m, r, r->a[0]); break;   /* 0x002F74 jsr $2f84(pc,d0.w) */
    case 0x003024u: h_3024(m, r, r->a[0]); break;
    case 0x00307Au: h_307A(m, r, r->a[0]); break;
    case 0x00311Eu: h_311E(m, r, r->a[0]); break;
    case 0x003134u: break;                          /* 0x003134 rts */
    default: break;                                 /* no such table entry */
    }
    /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] * 2u));
    wr16(m, 0xC00480u, (uint16_t)r->d[1]);

L_2F7E:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = entry_sp;                             /* 0x002F82 rts */
    r->a[7] += 4u;
}

int Ea_0BE906(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d6;

    h_C2872(m, r);                                  /* 0x0BE906 jsr $c2872 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]); /* 0x0BE90C move.w d0,d7 */
    r->d[6] = 0u;                                   /* 0x0BE90E moveq #$0,d6 */
    if ((r->d[7] >> 10) & 1u) {                     /* 0x0BE910 btst.b #$a */
        r->d[6] = 1u;                               /* 0x0BE916 moveq #$1,d6 */
        push_word(m, r, 0x00B2u);                   /* 0x0BE918 move.w #$b2,-(a7) */
        push_long(m, r, 0x0BE922u);                 /* 0x0BE91C jsr $2f3a */
        h_2F3A(m, r);
        r->a[7] += 2u;                              /* 0x0BE922 addq.l #$2,a7 */
    }
    if ((r->d[7] >> 11) & 1u) {                     /* 0x0BE924 btst.b #$b */
        r->d[6] = 1u;                               /* 0x0BE92A */
        push_word(m, r, 0x00B2u);                   /* 0x0BE92C */
        push_long(m, r, 0x0BE936u);                 /* 0x0BE930 */
        h_2F3A(m, r);
        r->a[7] += 2u;                              /* 0x0BE936 */
    }
    d6 = (uint16_t)r->d[6];
    /* 0x0BE938 add.w d6,$4e(a4) */
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) + d6));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0BE93C */
    /* 0x0BE940 cmp2.w (-1..0),d0 ; 0x0BE946 bcc.b */
    {
        int16_t lo = (int16_t)rd16(m, 0xBF336u), hi = (int16_t)rd16(m, 0xBF338u);
        int16_t s = (int16_t)r->d[0];
        if (!((lo <= hi) ? (s >= lo && s <= hi) : (s > hi || s < lo)))
            goto L_BE958;
    }
    if ((int16_t)r->d[0] < 0)                       /* 0x0BE948 tst/bmi */
        wr16(m, a4 + 0x4Eu, 0x0002u);               /* 0x0BE952 */
    else
        wr16(m, a4 + 0x4Eu, 0u);                    /* 0x0BE94C clr.w */

L_BE958:
    if (rd16(m, r->a[3]) == 0u)                     /* 0x0BE958 beq */
        goto L_BE98A;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0BE95C */
    if ((uint16_t)r->d[0] != rd16(m, r->a[3] + 0x4Eu))  /* 0x0BE960 bne */
        goto L_BE98A;
    if ((int16_t)r->d[6] < 0)                       /* 0x0BE966 bmi */
        goto L_BE97E;
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) + 1u));  /* 0x0BE96A */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0BE96E */
    if ((uint16_t)r->d[0] <= rd16(m, 0xBF33Au))     /* 0x0BE972 bls */
        goto L_BE98A;
    wr16(m, a4 + 0x4Eu, 0u);                        /* 0x0BE978 clr.w */
    goto L_BE98A;

L_BE97E:
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) - 1u));  /* 0x0BE97E */
    if ((int16_t)rd16(m, a4 + 0x4Eu) >= 0)          /* 0x0BE982 bpl */
        goto L_BE98A;
    wr16(m, a4 + 0x4Eu, rd16(m, 0xBF33Au));         /* 0x0BE984 */

L_BE98A:
    if ((r->d[7] >> 12) & 1u)                       /* 0x0BE98A btst.b #$c */
        goto L_BE9A6;
    if (rd16(m, a5 + 0x1BEEu) != 0u) {              /* 0x0BE990 beq */
        if ((int16_t)rd16(m, a5 - 0x6104u) == 5)    /* 0x0BE996 beq */
            goto L_BE9A6;
        goto L_BE9AA;                               /* 0x0BE99E bra */
    }
    wr16(m, a4 + 0x4Cu, (uint16_t)(rd16(m, a4 + 0x4Cu) - 1u));  /* 0x0BE9A0 */
    if ((int16_t)rd16(m, a4 + 0x4Cu) >= 0)          /* 0x0BE9A4 bpl */
        goto L_BE9AA;
L_BE9A6:
    wr16(m, a4, 0xFFFFu);                           /* 0x0BE9A6 move.w #$ffff,(a4) */
L_BE9AA:
    r->a[7] += 4u;                                  /* 0x0BE9AA rts */
    return 0;
}
