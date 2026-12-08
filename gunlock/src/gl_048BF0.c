/* ROM 0x048BF0: spawn one child of the object at A4 (0x03A51A, type 2) from
 * the 8.8 coordinates D0/D1, scaled by 0x100 and offset by the scroll base
 * A5-0x2968, then derive its length/speed: A1+0x64 = 0x048AAA[15&(count<<4)],
 * A1+0x66 = that <<8 / (A1+0x10>>8 + 0x100), D0/D1 from 0x04B624(0x3000),
 * which also give A1+0x60/+0x68 and the vertical step at A1+0x20.
 * Returns D0 = 0xFF, or 0 when the game is paused / the pool is off / full.
 *
 *   048BF0  tst.b A5-0x34EF ; beq 0x048C6A
 *   048BF6  tst.b A5-0x5CE4 ; bne 0x048C6A
 *   048BFC  D0 = (D0.w<<8) + scroll ; D1 = D1.w<<8 ; D3 = 2 ; 0x03A51A
 *   048C12  A1+0x70 = A0 ; D0 = 0x3000 ; D2 = 0x048AAA[15&(count<<4)+A5-0x5CF0]
 *   048C2C  A1+0x64 = D2 ; A1+0x66 = (D2<<8) / (A1+0x10>>8 + 0x100)
 *   048C46  0x04B624 ; A1+0x60 = D0.w, A1+0x68 = D1.w, A1+0x20 = -(A1+0x10 / D0.w)
 *   048C62  A1+0x62 = D5.b ; D0 = 0xFF ; rts
 */
#include "gl_auto.h"

/* 16-bit divisor, 32-bit dividend: quotient low word, remainder high word; the
 * register keeps its value on overflow (the 68000 leaves Dn unchanged). */
static uint32_t sDivu(uint32_t n, uint16_t d)
{
    if (d == 0u)
        return n;
    if ((n / d) > 0xFFFFu)
        return n;
    return ((n % d) << 16) | (n / d);
}

/* signed 32/16 divide: quotient low word, remainder high word, Dn unchanged on
 * overflow. */
static uint32_t sDivs(uint32_t n, uint16_t d)
{
    int32_t q, rem;

    if (d == 0u)
        return n;
    q = (int32_t)n / (int32_t)(int16_t)d;
    rem = (int32_t)n % (int32_t)(int16_t)d;
    if (q < -32768 || q > 32767)
        return n;
    return ((uint32_t)(uint16_t)rem << 16) | (uint32_t)(uint16_t)q;
}

/* ROM 0x03A51A: take a free 0x80-byte slot from 0x418A08 forward or 0x419A08
 * backward (bit 7 of the byte NOTed at A5+0x620A), store type D3.w, the
 * handler 0x039434[D3], D0-D2 at +8, D4 at +0x40 and clear the counters.
 * A1 = the slot or 0. D7 is saved/restored on the stack like the ROM. */
static int s03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t nb;
    uint16_t d7;

    r->a[7] -= 4u;                                 /* 0x03A51A move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);           /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                      /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                          /* 0x03A540 lea.l $419a08.l,a1 */
        d7 = 0x001Fu;                              /* 0x03A546 move.w #$1f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A54A lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u)                 /* 0x03A54E tst.w (a1) */
                goto found;
            d7 = (uint16_t)(d7 - 1u);              /* 0x03A552 dbra d7,$3a54a */
            if (d7 == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);        /* 0x03A556 move.l (a7)+,d7 */
                r->a[7] += 4u;
                r->a[1] = 0u;                      /* 0x03A558 suba.l a1,a1 */
                r->a[7] += 4u;                     /* 0x03A55C rts */
                return 0;
            }
        }
    }

    a1 = 0x00418A08u;                              /* 0x03A522 lea.l $418a08.l,a1 */
    d7 = 0x001Fu;                                  /* 0x03A528 move.w #$1f,d7 */
    for (;;) {
        if (rd16(m, a1) == 0u)                     /* 0x03A52C tst.w (a1) */
            goto found;
        a1 += 0x80u;                               /* 0x03A530 lea.l $80(a1),a1 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x03A534 dbra d7,$3a52c */
        if (d7 == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);            /* 0x03A538 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                          /* 0x03A53A suba.l a1,a1 */
            r->a[7] += 4u;                         /* 0x03A53E rts */
            return 0;
        }
    }

found:
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x03A55E move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x00039434u +   /* 0x03A560 move.l $eed2(...),$4(a1) */
        (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A56E move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A576 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A57E move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A584 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A58A move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x03A58E rts */
    return 0;
}

/* ROM 0x04B624: D0 = (2*D0) / (D1.w + D2.w) as a 16.16 quotient; unless that
 * quotient is 0, D1 = (D1.w - D2.w) / D0.w signed (quotient low, remainder
 * high). One shared rts. */
static int s04B624(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3;

    (void)m;
    d3 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]); /* 0x04B624/0x04B626 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;        /* word ops keep D3's high word */
    r->d[0] = r->d[0] + r->d[0];                   /* 0x04B628 add.l d0,d0 */
    r->d[0] = sDivu(r->d[0], d3);                  /* 0x04B62A divu.w d3,d0 */
    if ((uint16_t)r->d[0] == 0u) {                 /* 0x04B62C beq.b $4b636 */
        r->a[7] += 4u;                             /* 0x04B636 rts */
        return 0;
    }
    {                                              /* 0x04B62E exg.l d1,d2 */
        uint32_t t = r->d[1];
        r->d[1] = r->d[2];
        r->d[2] = t;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2]); /* 0x04B630 sub.w d2,d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x04B632 ext.l d1 */
    r->d[1] = sDivs(r->d[1], (uint16_t)r->d[0]);   /* 0x04B634 divs.w d0,d1 */
    r->a[7] += 4u;                                 /* 0x04B636 rts */
    return 0;
}

int Gl_048BF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    if (rd8(m, a5 - 0x34EFu) == 0u)                /* 0x048BF0 tst.b -$34ef(a5) */
        goto l48C6A;
    if (rd8(m, a5 - 0x5CE4u) != 0u)                /* 0x048BF6 tst.b -$5ce4(a5) */
        goto l48C6A;

    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x048BFC ext.l d0 */
    r->d[0] = r->d[0] << 8;                        /* 0x048BFE asl.l #$8,d0 */
    r->d[0] += rd32(m, a5 - 0x2968u);              /* 0x048C00 add.l -$2968(a5),d0 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x048C04 ext.l d1 */
    r->d[1] = r->d[1] << 8;                        /* 0x048C06 asl.l #$8,d1 */
    r->d[3] = 0x00000002u;                         /* 0x048C08 moveq #$2,d3 */
    push_long(m, r, 0x048C10u);                    /* 0x048C0A jsr $3a51a.l */
    s03A51A(m, r);
    a1 = r->a[1];
    if (a1 == 0u)                                  /* 0x048C10 beq.b $48c6a */
        goto l48C6A;

    wr32(m, a1 + 0x70u, r->a[0]);                  /* 0x048C12 move.l a0,$70(a1) */
    r->d[0] = 0x00003000u;                         /* 0x048C16 move.l #$3000,d0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |       /* 0x048C1C/0x048C20 andi.w + lsl.w */
              (uint16_t)(((uint16_t)r->d[4] & 0x000Fu) << 4);
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u)); /* 0x048C22 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              rd16(m, 0x00048AAAu +
                   (uint32_t)(int16_t)(uint16_t)r->d[4] * 2u); /* 0x048C26 */
    wr16(m, a1 + 0x64u, (uint16_t)r->d[2]);        /* 0x048C2C move.w d2,$64(a1) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[2]; /* 0x048C30 move.w d2,d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x048C32 ext.l d1 */
    r->d[1] = r->d[1] << 8;                        /* 0x048C34 lsl.l #$8,d1 */
    r->d[3] = rd32(m, a1 + 0x10u) >> 8;            /* 0x048C36/0x048C3A lsr.l #$8,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[3] + 0x0100u); /* 0x048C3C addi.w #$100,d3 */
    r->d[1] = sDivu(r->d[1], (uint16_t)r->d[3]);   /* 0x048C40 divu.w d3,d1 */
    wr16(m, a1 + 0x66u, (uint16_t)r->d[1]);        /* 0x048C42 move.w d1,$66(a1) */

    push_long(m, r, 0x048C4Cu);                    /* 0x048C46 jsr $4b624.l */
    s04B624(m, r);
    wr16(m, a1 + 0x60u, (uint16_t)r->d[0]);        /* 0x048C4C move.w d0,$60(a1) */
    wr16(m, a1 + 0x68u, (uint16_t)r->d[1]);        /* 0x048C50 move.w d1,$68(a1) */
    r->d[1] = rd32(m, a1 + 0x10u);                 /* 0x048C54 move.l $10(a1),d1 */
    r->d[1] = sDivu(r->d[1], (uint16_t)r->d[0]);   /* 0x048C58 divu.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)(0u - (uint16_t)r->d[1]);  /* 0x048C5A neg.w d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x048C5C ext.l d1 */
    wr32(m, a1 + 0x20u, r->d[1]);                  /* 0x048C5E move.l d1,$20(a1) */
    wr8(m, a1 + 0x62u, (uint8_t)r->d[5]);          /* 0x048C62 move.b d5,$62(a1) */

    r->d[0] = 0xFFFFFFFFu;                         /* 0x048C66 moveq #$ff,d0 */
    r->a[7] += 4u;                                 /* 0x048C68 rts */
    return 0;

l48C6A:
    r->d[0] = 0u;                                  /* 0x048C6A moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0x048C6C rts */
    return 0;
}
