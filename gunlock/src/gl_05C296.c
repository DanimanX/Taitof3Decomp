/* ROM 0x05C6FC: per-frame physics/draw step of an effect object: steer the
 * angle $8A with 0x3A982, derive the facing byte $8E with 0x4B69A, and while the
 * object is on screen draw its two rotated halves through 0x48B8A; then take the
 * shared damage/sprite tail 0x5C848 (energy $36, 0x2A4D4 entries, death/0x3058A). */
#include "gl_auto.h"

static uint32_t divu_w(uint32_t d0, uint16_t d2)
{
    uint32_t q, r;

    if (d2 == 0u)
        return d0;
    q = d0 / d2;
    r = d0 % d2;
    if (q > 0xFFFFu)
        return d0;
    return ((r & 0xFFFFu) << 16) | (q & 0xFFFFu);
}

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, r;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    r = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)r << 16) | (uint16_t)q;
}

/* ROM 0x04B69A: D0.b snapped to a multiple of 8 (+4) and D1.b = D0.b, unless the
 * bit-3-cleared angle stays within 0x10 of D1.b (then D0.b = D1.b). */
static int sGl_04B69A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0, d1, d2;
    int bit3;

    (void)m;
    d0 = (uint8_t)((uint8_t)r->d[0] + 0x04u);       /* 0x04B69A addq.b #$4, d0 */
    d0 = (uint8_t)(d0 & 0xF8u);                     /* 0x04B69C andi.b #$f8, d0 */
    bit3 = (d0 & 0x08u) != 0u;                      /* 0x04B6A0 bclr.b #$3, d0 */
    d0 = (uint8_t)(d0 & ~0x08u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (!bit3)                                      /* 0x04B6A4 beq.b $4b6b8 */
        goto move_d0_to_d1;
    d1 = (uint8_t)r->d[1];
    d2 = (uint8_t)(d0 - d1);                        /* 0x04B6A6 move.b d0,d2 ; 0x04B6A8 sub.b d1,d2 */
    if ((int8_t)d2 < 0)                             /* 0x04B6AA bpl.b $4b6ae */
        d2 = (uint8_t)(0u - d2);                    /* 0x04B6AC neg.b d2 */
    else
        d2 = (uint8_t)(d2 | 0u);
    if ((uint8_t)d2 > 0x10u)                        /* 0x04B6AE cmpi.b #$10, d2 ; bhi.b $4b6b8 */
        goto move_d0_to_d1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1;         /* 0x04B6B4 move.b d1, d0 */
    r->a[7] += 4u;                                  /* 0x04B6B6 rts */
    return 0;

move_d0_to_d1:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0]; /* 0x04B6B8 move.b d0, d1 */
    r->a[7] += 4u;                                  /* 0x04B6BA rts */
    return 0;
}

/* ROM 0x048FA0: D0/D1 = the two 32-bit (X,Y) offsets at 0x49078 + D0.b + 40*D1.w,
 * sign-flipped by the 45-degree octant of (D0.b+4)&0xF8. */
static int sGl_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t d2;
    uint32_t a0;

    d2 = (uint16_t)d1;                              /* 0x048FA0 move.w d1, d2 */
    d1 = (uint16_t)((uint16_t)d1 << 2);             /* 0x048FA2 lsl.w #$2, d1 */
    d1 = (uint16_t)((uint16_t)d1 + d2);             /* 0x048FA4 add.w d2, d1 */
    d1 = (uint16_t)((uint16_t)d1 << 3);             /* 0x048FA6 lsl.w #$3, d1 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x04u); /* 0x048FA8 addq.b #$4, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x00F8u); /* 0x048FAA andi.w #$f8, d0 */
    d2 = (uint16_t)((uint16_t)d0 >> 5);             /* 0x048FAE move.w d0,d2 ; 0x048FB0 lsr.w #$5,d2 */
    switch (d2) {                                   /* 0x048FB2 jmp ([$48fb8,pc,d2.w*4]) */
    case 0:                                         /* 0x048FD8 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = rd32(m, a0);
        d1 = rd32(m, a0 + 4u);
        break;
    case 1:                                         /* 0x048FE6 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x40u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = rd32(m, a0 + 4u);
        break;
    case 2:                                         /* 0x048FFA */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x40u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = 0u - rd32(m, a0 + 4u);
        break;
    case 3:                                         /* 0x04900E */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x80u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = 0u - rd32(m, a0);
        d1 = rd32(m, a0 + 4u);
        break;
    case 4:                                         /* 0x049024 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x80u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = 0u - rd32(m, a0);
        d1 = 0u - rd32(m, a0 + 4u);
        break;
    case 5:                                         /* 0x04903A */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0xC0u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = 0u - rd32(m, a0 + 4u);
        d1 = 0u - d1;
        break;
    case 6:                                         /* 0x049052 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0xC0u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = rd32(m, a0 + 4u);
        d1 = 0u - d1;
        break;
    default:                                        /* 0x049066 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = rd32(m, a0);
        d1 = 0u - rd32(m, a0 + 4u);
        break;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x049076 rts */
    return 0;
}

/* ROM 0x04B624: D0 = D0/2 / (D1.w + D2.w) unsigned, D1 = the signed remainder
 * spread of (D1.w - D2.w) / that quotient; Z set when the quotient is 0. */
static int sGl_04B624(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]); /* 0x04B624 move.w d1,d3 ; 0x04B626 add.w d2,d3 */
    uint32_t tmp;

    (void)m;
    r->d[0] = r->d[0] << 1;                         /* 0x04B628 add.l d0, d0 */
    tmp = divu_w(r->d[0], d3);                      /* 0x04B62A divu.w d3, d0 */
    if ((uint16_t)tmp == 0u && (tmp & 0xFFFFu) == 0u) { /* 0x04B62C beq.b $4b636 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)tmp;
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = tmp;
    {
        uint32_t t = r->d[1];                       /* 0x04B62E exg.l d1, d2 */
        r->d[1] = r->d[2];
        r->d[2] = t;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2]); /* 0x04B630 sub.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B632 ext.l d1 */
    r->d[1] = divs_w(r->d[1], (uint16_t)r->d[0]);   /* 0x04B634 divs.w d0, d1 */
    r->a[7] += 4u;                                  /* 0x04B636 rts */
    return 0;
}

/* ROM 0x03A51A: allocate a 0x80-byte child slot (0x418A08 upwards, or 0x419A08
 * downwards when A5+0x620A toggles negative) for type D3 from table 0x39434. */
static int sGl_03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A51A move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);        /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                       /* 0x03A540 lea.l $419a08.l, a1 */
        d7 = 0x001Fu;                           /* 0x03A546 move.w #$1f, d7 */
        do {
            a1 -= 0x80u;                        /* 0x03A54A lea.l -$80(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A54E tst.w (a1) */
                found = 1;                      /* 0x03A550 beq.b $3a55e */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A552 dbra d7, $3a54a */
    } else {
        a1 = 0x00418A08u;                       /* 0x03A522 lea.l $418a08.l, a1 */
        d7 = 0x001Fu;                           /* 0x03A528 move.w #$1f, d7 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A52C tst.w (a1) */
                found = 1;                      /* 0x03A52E beq.b $3a55e */
                break;
            }
            a1 += 0x80u;                        /* 0x03A530 lea.l $80(a1), a1 */
        } while (--d7 != 0xFFFFu);              /* 0x03A534 dbra d7, $3a52c */
    }

    if (found) {                                /* 0x03A55E */
        wr16(m, a1, d3);                        /* 0x03A55E move.w d3, (a1) */
        /* 0x03A560 move.l $eed2(pc, d3.w*4), 4(a1): table 0x39434 + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x00039434u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A568 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A56E move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A572 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A576 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A57A clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A57E move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A584 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A53A / 0x03A558 suba.l a1, a1 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A58A move.l (a7)+, d7 */
    r->a[7] += 8u;
    r->a[1] = a1;
    return 0;
}

/* ROM 0x048B8A: spawn/refresh one child sprite object for the effect: allocate a
 * slot (0x3A51A), store the parent pointer, place it at (D0,D1) scaled by 0x100,
 * add two rotated offsets from 0x048FA0 and fix the zoom/depth fields. */
static int sGl_048B8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w, d3w;
    uint8_t d3;

    if (rd8(m, a5 - 0x34EFu) == 0u)                 /* 0x048B8A tst.b -$34ef(a5) ; beq.b $48c6a */
        goto fail;
    if (rd8(m, a5 - 0x5CE4u) != 0u)                 /* 0x048B92 tst.b -$5ce4(a5) ; bne.b $48c6a */
        goto fail;

    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) << 8)
            + rd32(m, a5 - 0x2968u);                /* 0x048B9A ext.l d0 ; 0x048B9C asl.l #$8,d0 ; 0x048B9E add.l -$2968(a5),d0 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) << 8); /* 0x048BA2 ext.l d1 ; 0x048BA4 asl.l #$8,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u;    /* 0x048BA6 moveq #$2, d3 */
    push_long(m, r, 0x00048BAEu);                   /* 0x048BA8 jsr $3a51a.l */
    sGl_03A51A(m, r);
    if (r->a[1] == 0u)                              /* 0x048BAE beq.b $48c6a */
        goto fail;
    a1 = r->a[1];
    wr32(m, a1 + 0x70u, r->a[0]);                   /* 0x048BB2 move.l a0, $70(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x048BB6 move.b d5, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[6]; /* 0x048BB8 move.w d6, d1 */
    if ((r->d[1] & 0x8000u) == 0u) {                /* 0x048BBA bpl.b $48bc2 */
        /* fall through */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]); /* 0x048BBC neg.w d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x048BBE addi.b #$80, d0 */
    }
    d3 = (uint8_t)r->d[0];                          /* 0x048BC2 move.b d0, d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    push_long(m, r, 0x00048BC8u);                   /* 0x048BC4 jsr $48fa0(pc) */
    sGl_048FA0(m, r);
    wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]); /* 0x048BC8 add.l d0, $8(a1) */
    wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]); /* 0x048BCC add.l d1, $c(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d3;         /* 0x048BD0 move.b d3, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[7]; /* 0x048BD2 move.w d7, d1 */
    if ((r->d[1] & 0x8000u) == 0u) {                /* 0x048BD4 bpl.b $48bde */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x40u); /* 0x048BDE addi.b #$40, d0 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]); /* 0x048BD6 neg.w d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x40u); /* 0x048BD8 subi.b #$40, d0 */
    }
    push_long(m, r, 0x00048BE6u);                   /* 0x048BE2 jsr $48fa0(pc) */
    sGl_048FA0(m, r);
    wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]); /* 0x048BE6 add.l d0, $8(a1) */
    wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]); /* 0x048BEA add.l d1, $c(a1) */
    /* 0x048BEE bra.b $48c16 */

    r->d[0] = 0x00003000u;                          /* 0x048C16 move.l #$3000, d0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] & 0x000Fu); /* 0x048C1C andi.w #$f, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] << 4);      /* 0x048C20 lsl.w #$4, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u)); /* 0x048C22 add.w -$5cf0(a5), d4 */
    d2w = rd16(m, 0x00048AAAu + (uint32_t)(uint16_t)r->d[4] * 2u); /* 0x048C26 move.w table(pc,d4.w*2), d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    wr16(m, a1 + 0x64u, d2w);                       /* 0x048C2C move.w d2, $64(a1) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d2w;        /* 0x048C30 move.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x048C32 ext.l d1 */
    r->d[1] = r->d[1] << 8;                         /* 0x048C34 lsl.l #$8, d1 */
    d3w = (uint16_t)(rd32(m, a1 + 0x10u) >> 8);     /* 0x048C36 move.l $10(a1),d3 ; 0x048C3A lsr.l #$8,d3 */
    d3w = (uint16_t)(d3w + 0x0100u);                /* 0x048C3C addi.w #$100, d3 */
    r->d[1] = divu_w(r->d[1], d3w);                 /* 0x048C40 divu.w d3, d1 */
    wr16(m, a1 + 0x66u, (uint16_t)r->d[1]);         /* 0x048C42 move.w d1, $66(a1) */

    push_long(m, r, 0x00048C4Cu);                   /* 0x048C46 jsr $4b624.l */
    sGl_04B624(m, r);
    wr16(m, a1 + 0x60u, (uint16_t)r->d[0]);         /* 0x048C4C move.w d0, $60(a1) */
    wr16(m, a1 + 0x68u, (uint16_t)r->d[1]);         /* 0x048C50 move.w d1, $68(a1) */
    r->d[1] = rd32(m, a1 + 0x10u);                  /* 0x048C54 move.l $10(a1), d1 */
    r->d[1] = divu_w(r->d[1], (uint16_t)r->d[0]);   /* 0x048C58 divu.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]); /* 0x048C5A neg.w d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x048C5C ext.l d1 */
    wr32(m, a1 + 0x20u, r->d[1]);                   /* 0x048C5E move.l d1, $20(a1) */
    wr8(m, a1 + 0x62u, (uint8_t)r->d[5]);           /* 0x048C62 move.b d5, $62(a1) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x048C66 moveq #$ff, d0 */
    r->a[7] += 4u;                                  /* 0x048C68 rts */
    return 0;

fail:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0000u;    /* 0x048C6A moveq #$0, d0 */
    r->a[7] += 4u;                                  /* 0x048C6C rts */
    return 0;
}

/* ROM 0x02A0D4: D0 = (D0 / [A5-0x40FC]), D1 = (D1 - [A5-0x4100]) / [A5-0x40FC]. */
static int sGl_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = rd16(m, r->a[5] - 0x40FCu);       /* 0x02A0D4 move.w -$40fc(a5), d2 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[0] = divs_w(r->d[0], d2);                  /* 0x02A0D8 divs.w d2, d0 */
    r->d[1] = r->d[1] - rd32(m, r->a[5] - 0x4100u); /* 0x02A0DA sub.l -$4100(a5), d1 */
    r->d[1] = divs_w(r->d[1], d2);                  /* 0x02A0DE divs.w d2, d1 */
    r->a[7] += 4u;                                  /* 0x02A0E0 rts */
    return 0;
}

/* ROM 0x03A606: allocate a 0x80-byte effect slot (0x41C608 up / 0x41DE08 down). */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A606 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);        /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                       /* 0x03A62C lea.l $41de08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A632 move.w #$2f, d7 */
        do {
            a1 -= 0x80u;                        /* 0x03A636 */
            if (rd16(m, a1) == 0u) {            /* 0x03A63A tst.w (a1) */
                found = 1;                      /* 0x03A63C beq.b $3a64a */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A63E dbra d7 */
    } else {
        a1 = 0x0041C608u;                       /* 0x03A60E lea.l $41c608.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A614 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A618 tst.w (a1) */
                found = 1;                      /* 0x03A61A beq.b $3a64a */
                break;
            }
            a1 += 0x80u;                        /* 0x03A61C */
        } while (--d7 != 0xFFFFu);              /* 0x03A620 dbra d7 */
    }

    if (found) {                                /* 0x03A64A */
        wr16(m, a1, d3);                        /* 0x03A64A move.w d3, (a1) */
        /* 0x03A64C move.l $ee66(pc, d3.w*4), 4(a1): table 0x394B4 + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A654 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A65A move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A65E */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A662 */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A666 */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A66A */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A670 */
    } else {
        a1 = 0u;                                /* 0x03A628 / 0x03A644 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A676 move.l (a7)+, d7 */
    r->a[7] += 8u;
    r->a[1] = a1;
    return 0;
}

/* ROM 0x0308B8: release the two lock-on halves at A4+0x3C. */
static int sGl_0308B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;              /* 0x0308B8 lea.l $3c(a4), a0 */

    if (rd8(m, a0) != 0u)                       /* 0x0308BC tst.b (a0) ; beq.b $308ce */
        return -1;                              /* 0x0308C0 0x0308E4 lock-on release (no capture reaches it yet, not counted) */
    a0 += 2u;                                   /* 0x0308CE addq.l #$2, a0 */
    if (rd8(m, a0) != 0u)                       /* 0x0308D0 tst.b (a0) ; beq.b $308e2 */
        return -1;                              /* 0x0308D4 0x0308E4 lock-on release (no capture reaches it yet, not counted) */
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0308E2 rts */
    return 0;
}

/* ROM 0x05C848: damage/sprite tail (energy, 0x2A4D4 entries, death or 0x3058A). */
static int sGl_05C848(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d3;

    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);     /* 0x05C848 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    push_long(m, r, 0x0005C856u);               /* 0x05C84E jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] == 0u)                /* 0x05C854 beq.b $5c86e */
        goto queue_sprites;

    wr16(m, a4 + 0x34u, (uint16_t)r->d[1]);     /* 0x05C856 */
    wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1])); /* 0x05C85A */
    if ((rd16(m, a4 + 0x36u) & 0x8000u) != 0u)  /* 0x05C85E bmi.w $5c8f0 */
        goto destroyed;
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u)  /* 0x05C862 tst.w $3a(a4) ; bpl.b $5c86e */
        wr16(m, a4 + 0x3Au, 0x0001u);           /* 0x05C868 */

queue_sprites:
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u)); /* 0x05C86E..0x05C876 */
    d3 = rd16(m, a4 + 0x46u);                   /* 0x05C87A */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) { /* 0x05C87E tst.w $3a(a4) ; bmi.b $5c88c */
        wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u)); /* 0x05C884 */
        if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) /* 0x05C888 bmi.b $5c88c */
            d3 = 0x0002u;                       /* 0x05C88A */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x05C88C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x64u)); /* 0x05C892 */
    r->d[5] = (uint32_t)((uint8_t)rd8(m, a4 + 0x8Cu) >> 4); /* 0x05C896..0x05C89C (moveq #$0,d5 zeroes the long) */
    r->a[0] = 0x000C29EAu;                      /* 0x05C89E */
    push_long(m, r, 0x0005C8AAu);               /* 0x05C8A4 jsr $2a4d4.l */
    Gl_02A4D4(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x05C8AA */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x05C8B0 */
    if (rd8(m, a4 + 0x62u) != 0u)               /* 0x05C8BA tst.b $62(a4) ; beq.b $5c8c6 */
        r->a[0] = 0x000C29D0u;                  /* 0x05C8C0 */
    else
        r->a[0] = 0x000C29B6u;                  /* 0x05C8B4 */
    push_long(m, r, 0x0005C8CCu);               /* 0x05C8C6 jsr $2a4d4.l */
    Gl_02A4D4(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x05C8CC */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    if ((int16_t)rd16(m, a4 + 0x26u) >= (int16_t)0xFF48) /* 0x05C8D0 cmpi.w #$ff48 ; bge.b $5c8e2 */
        goto live;

    r->a[0] = a4 + 0x3Cu;                       /* 0x05C8D8 jsr $30880.l */
    push_long(m, r, 0x0005C8DEu);
    Gl_030884(m, r);
    wr16(m, a4, 0u);                            /* 0x05C8DE clr.w (a4) */
    r->a[7] += 4u;                              /* 0x05C8E0 rts */
    return 0;

live:
    r->d[4] = 0u;                               /* 0x05C8E2 moveq #$0, d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0003u; /* 0x05C8E4 move.w #$3, d2 */
    return Gl_03058A(m, r);                     /* 0x05C8E8 jmp $3058a.l */

destroyed:
    r->d[0] = 0x00000200u;                      /* 0x05C8F0 */
    push_long(m, r, 0x0005C8F8u);               /* 0x05C8F4 jsr $308b8.l */
    sGl_0308B8(m, r);
    push_long(m, r, 0x0005C8FCu);               /* 0x05C8F8 jsr $27cae.l */
    Gl_027CAE(m, r);
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u)); /* 0x05C8FC */
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x05C900 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[2] = r->d[2] - 0x00000100u;            /* 0x05C906 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0010u; /* 0x05C90C */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, a5 - 0x7F08u) & 1u) + 1u); /* 0x05C910..0x05C918 */
    push_long(m, r, 0x0005C920u);               /* 0x05C91A jsr $3a606.l */
    sGl_03A606(m, r);
    if (rd8(m, a4 + 0x41u) != 0x07u) {          /* 0x05C920 cmpi.b #7, $41(a4) ; beq.b $5c93a */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x05C928 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0010u; /* 0x05C92E */
        r->d[4] = 0x00000004u;                  /* 0x05C930 */
        push_long(m, r, 0x0005C938u);           /* 0x05C932 jsr $3a606.l */
        sGl_03A606(m, r);
        wr16(m, a4, 0u);                        /* 0x05C938 clr.w (a4) */
    }
    r->a[7] += 4u;                              /* 0x05C93A rts */
    return 0;
}

static int sGl_5C6FCbody(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd16(m, a4 + 0x80u) == 0u)                  /* 0x05C6FC tst.w $80(a4) ; beq.w $5c83a */
        goto tail;
    if ((rd16(m, a4 + 0x84u) & 0x8000u) == 0u) {    /* 0x05C704 tst.w $84(a4) ; bmi.b $5c712 */
        wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) - 1u)); /* 0x05C70A subq.w #$1 */
        if ((rd16(m, a4 + 0x84u) & 0x8000u) == 0u)  /* 0x05C70E bpl.w $5c83a */
            goto tail;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05C712 movem.w $24(a4),d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    push_long(m, r, 0x0005C71Eu);                   /* 0x05C718 jsr $4b4f6.l */
    Gl_04B4F6(m, r);
    wr8(m, a4 + 0x88u, (uint8_t)r->d[0]);           /* 0x05C71E move.b d0, $88(a4) */
    wr16(m, a4 + 0x86u, (uint16_t)r->d[1]);         /* 0x05C722 move.w d1, $86(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x8Au); /* 0x05C726 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0280u;    /* 0x05C72A move.w #$280, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x88u); /* 0x05C72E */
    push_long(m, r, 0x0005C738u);                   /* 0x05C732 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x8Au, (uint16_t)r->d[0]);         /* 0x05C738 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x8Au); /* 0x05C73C move.b $8a(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x8Eu); /* 0x05C740 move.b $8e(a4), d1 */
    push_long(m, r, 0x0005C74Au);                   /* 0x05C744 jsr $4b69a.l */
    sGl_04B69A(m, r);
    wr8(m, a4 + 0x8Cu, (uint8_t)r->d[0]);           /* 0x05C74A move.b d0, $8c(a4) */
    wr8(m, a4 + 0x8Eu, (uint8_t)r->d[1]);           /* 0x05C74E move.b d1, $8e(a4) */
    if (rd16(m, a4 + 0x80u) == 1u)                  /* 0x05C752 cmpi.w #1, $80(a4) ; beq.w $5c83a */
        goto tail;
    if ((rd16(m, a4 + 0x82u) & 0x8000u) == 0u) {    /* 0x05C75C tst.w $82(a4) ; bmi.b $5c76a */
        wr16(m, a4 + 0x82u, (uint16_t)(rd16(m, a4 + 0x82u) - 1u)); /* 0x05C762 */
        if ((rd16(m, a4 + 0x82u) & 0x8000u) == 0u)  /* 0x05C766 bpl.w $5c83a */
            goto tail;
    }
    if (rd8(m, a4 + 0x3Cu) != 0u)                   /* 0x05C76A tst.b $3c(a4) ; bne.w $5c83a */
        goto tail;
    if (rd8(m, a4 + 0x3Eu) != 0u)                   /* 0x05C772 tst.b $3e(a4) ; bne.w $5c83a */
        goto tail;
    {
        uint8_t b = (uint8_t)((uint8_t)rd8(m, a4 + 0x88u) - (uint8_t)rd8(m, a4 + 0x8Au)); /* 0x05C77A..0x05C77E */
        b = (uint8_t)(b + 0x10u);                   /* 0x05C782 addi.b #$10, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b > 0x20u)                              /* 0x05C786 cmpi.b #$20, d0 ; bhi.w $5c83a */
            goto tail;
    }
    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0030u); /* 0x05C78E..0x05C792 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if (w > 0x00C8u)                            /* 0x05C796 cmpi.w #$c8, d0 ; bhi.w $5c83a */
            goto tail;
    }
    if (rd16(m, a4 + 0x86u) <= 0x0060u) {           /* 0x05C79E cmpi.w #$60, $86(a4) ; bls.w $5c82c */
        wr16(m, a4 + 0x82u, (uint16_t)(0u - (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 1) + 0x0018u)); /* 0x05C82C..0x05C836 */
        goto tail;
    }
    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0072u); /* 0x05C7A8..0x05C7AC */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if (w > 0x00E4u) {                          /* 0x05C7B0 cmpi.w #$e4, d0 ; bhi.b $5c82c */
            wr16(m, a4 + 0x82u, (uint16_t)(0u - (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 1) + 0x0018u));
            goto tail;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05C7B6 movem.w $24(a4),d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x64u)); /* 0x05C7BC */
    r->d[2] = rd32(m, a4 + 0x10u);                  /* 0x05C7C0 */
    r->d[4] = 0x00010001u;                          /* 0x05C7C4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x8Cu) + 2u); /* 0x05C7CA..0x05C7CE */
    r->d[6] = 0x00000010u;                          /* 0x05C7D0 */
    r->d[7] = 0x00000004u;                          /* 0x05C7D2 */
    r->a[0] = a4 + 0x24u;                           /* 0x05C7D4 lea.l $24(a4), a0 */
    push_long(m, r, 0x0005C7DEu);                   /* 0x05C7D8 jsr $48b8a.l */
    sGl_048B8A(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05C7DE */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x64u)); /* 0x05C7E4 */
    r->d[2] = rd32(m, a4 + 0x10u);                  /* 0x05C7E8 */
    r->d[4] = 0x00010001u;                          /* 0x05C7EC */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x8Cu) - 2u); /* 0x05C7F2..0x05C7F6 */
    r->d[6] = 0x00000010u;                          /* 0x05C7F8 */
    r->d[7] = 0xFFFFFFFCu;                          /* 0x05C7FA moveq #-4, d7 */
    r->a[0] = a4 + 0x24u;                           /* 0x05C7FC */
    push_long(m, r, 0x0005C806u);                   /* 0x05C800 jsr $48b8a.l */
    sGl_048B8A(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)((rd16(m, a5 - 0x5CF0u) + 2u) >> 1) + 0x0030u); /* 0x05C806..0x05C810 */
    wr16(m, a4 + 0x82u, (uint16_t)r->d[0]);         /* 0x05C814 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)((rd16(m, a5 - 0x5CF0u) + 1u) >> 1) + 0x0010u); /* 0x05C818..0x05C822 */
    wr16(m, a4 + 0x84u, (uint16_t)r->d[0]);         /* 0x05C826 */
    /* 0x05C82A bra.b $5c83a */

tail:
    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x05C83A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                  /* 0x05C83E move.l $14(a4), d1 */
    push_long(m, r, 0x0005C848u);                   /* 0x05C842 jsr $2a0d4.l */
    sGl_02A0D4(m, r);
    return sGl_05C848(m, r);
}

/* ROM 0x05C680: speed-step prologue: decrement the frame timer $72(a4) and, when
 * it expires, step the animation frame index $70(a4) (0..5) forwards or backwards
 * (direction byte $62(a4) against the vertical velocity $1C(a4)), reload $72 from
 * the per-|velocity| table 0x5C942 and damp $18/$1C on frames 2 and 5; then falls
 * into the 0x5C6FC physics/draw body. */
static int sGl_5C680(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0;
    uint32_t v;

    wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) - 1u));   /* 0x05C680 subq.w #$1, $72(a4) */
    if ((rd16(m, a4 + 0x72u) & 0x8000u) == 0u)                   /* 0x05C684 bpl.b $5c6da */
        goto settle;
    if ((rd32(m, a4 + 0x1Cu) & 0x80000000u) == 0u) {             /* 0x05C686 tst.l $1c(a4) ; bpl.b $5c694 */
        if (rd8(m, a4 + 0x62u) != 0u)                            /* 0x05C694 tst.b $62(a4) ; beq.b $5c6ac */
            goto inc;
        goto dec;                                                /* 0x05C698 beq.b $5c6ac */
    }
    if (rd8(m, a4 + 0x62u) == 0u)                                /* 0x05C68C tst.b $62(a4) ; beq.b $5c69a */
        goto inc;
    goto dec;                                                    /* 0x05C692 bra.b $5c6ac */

inc:
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));   /* 0x05C69A addq.w #$1, $70(a4) */
    if (rd16(m, a4 + 0x70u) > 5u)                                /* 0x05C69E cmpi.w #$5, $70(a4) ; bls.b $5c6b8 */
        wr16(m, a4 + 0x70u, 0u);                                 /* 0x05C6A6 clr.w $70(a4) */
    goto compute;                                                /* 0x05C6AA bra.b $5c6b8 */

dec:
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) - 1u));   /* 0x05C6AC subq.w #$1, $70(a4) */
    if ((rd16(m, a4 + 0x70u) & 0x8000u) != 0u)                   /* 0x05C6B0 bpl.b $5c6b8 */
        wr16(m, a4 + 0x70u, 0x0005u);                            /* 0x05C6B2 move.w #$5, $70(a4) */

compute:
    v = rd32(m, a4 + 0x1Cu);                                     /* 0x05C6B8 move.l $1c(a4), d0 */
    if ((v & 0x80000000u) != 0u)                                 /* 0x05C6BC bpl.b $5c6c0 */
        v = 0u - v;                                              /* 0x05C6BE neg.l d0 */
    d0 = (uint16_t)((uint16_t)v >> 6);                           /* 0x05C6C0 lsr.w #$6, d0 */
    if (d0 > 7u)                                                 /* 0x05C6C2 cmpi.w #$7, d0 ; bls.b $5c6ca */
        d0 = 7u;                                                 /* 0x05C6C8 moveq #$7, d0 */
    r->d[0] = d0;
    a0 = rd32(m, 0x0005C942u + (uint32_t)d0 * 4u);               /* 0x05C6CA movea.l table(pc,d0.w*4), a0 */
    r->a[0] = a0;
    d0 = rd16(m, a4 + 0x70u);                                    /* 0x05C6D0 move.w $70(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a4 + 0x72u, rd16(m, a0 + (uint32_t)d0 * 2u));        /* 0x05C6D4 move.w (a0,d0.w*2), $72(a4) */

settle:
    if (rd16(m, a4 + 0x70u) == 2u                            /* 0x05C6DA cmpi.w #$2, $70(a4) ; beq.b $5c6ea */
        || rd16(m, a4 + 0x70u) == 5u) {                       /* 0x05C6E2 cmpi.w #$5, $70(a4) ; bne.b $5c6fc */
        uint32_t x = rd32(m, a4 + 0x18u);                    /* 0x05C6EA movem.l $18(a4), d0-d1 */
        uint32_t y = rd32(m, a4 + 0x1Cu);

        r->d[0] = (uint32_t)((int32_t)x >> 1);                /* 0x05C6F0 asr.l #$1, d0 */
        r->d[1] = (uint32_t)((int32_t)y >> 1);                /* 0x05C6F2 asr.l #$1, d1 */
        wr32(m, a4 + 0x18u, x - r->d[0]);                     /* 0x05C6F4 sub.l d0, $18(a4) */
        wr32(m, a4 + 0x1Cu, y - r->d[1]);                     /* 0x05C6F8 sub.l d1, $1c(a4) */
    }
    return sGl_5C6FCbody(m, r);                               /* 0x05C6FC falls into the physics body */
}

/* ROM 0x05C3A0: install the 0x5C6FC continuation and run the physics body. */
static int sGl_5C3A0(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x04u, 0x0005C6FCu);          /* 0x05C3A0 move.l #$5c6fc, $4(a4) */
    wr16(m, r->a[4] + 0x80u, 0x0002u);              /* 0x05C3A8 move.w #$2, $80(a4) */
    return sGl_5C6FCbody(m, r);                     /* 0x05C3AE bra.w $5c6fc */
}

/* ROM 0x04B736: advance the object script pointer A4+0x14C by one word, store the
 * opcode in A4+0x142 and dispatch through the 4-entry indirect pointer table
 * 0x4B746.  Returns 0 after the target's rts, 2 when the 0x4B75A target unwound a
 * second frame (addq.w #4,a7 ; rts). */
static int sGl_4B736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x14Cu);             /* 0x04B736 movea.l $14c(a4), a0 */
    uint16_t d0;

    for (;;) {
        d0 = rd16(m, a0);                           /* 0x04B73A move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a4 + 0x142u, d0);                   /* 0x04B73C move.w d0, $142(a4) */
        switch (d0) {                               /* 0x04B740 jmp ([$4b746,pc,d0.w*4]) */
        case 0:
            return Gl_04B766(m, r);                 /* 0x04B766 */
        case 1:
            r->a[7] += 4u;                          /* 0x04B764 rts */
            return 0;
        case 2:
            r->a[0] = a4 + 0x3Cu;                   /* 0x04B75A jsr $30880.l */
            push_long(m, r, 0x0004B75Eu);
            Gl_030884(m, r);
            wr16(m, a4, 0u);                        /* 0x04B75E clr.w (a4) */
            r->a[7] += 8u;                          /* 0x04B760 addq.w #$4, a7 ; 0x04B762 rts */
            return 2;
        case 3:
            a0 = rd32(m, a0);                       /* 0x04B756 movea.l (a0), a0 ; 0x04B758 bra.b $4b738 */
            r->a[0] = a0;
            break;
        default:
            return -1;                              /* 0x04B740 table index past the 4 entries (no capture reaches it yet, not counted) */
        }
    }
}

/* ROM 0x05C3DE: set state 2, run one 0x4B736 script step and either hand over to
 * the 0x5C6FC continuation (0x5C3A0) or, after clearing the armed flag $140(a4),
 * run 0x4B8B2 and continue with the 0x5C680 step. */
static int sGl_5C3DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    for (;;) {
        wr16(m, a4 + 0x80u, 0x0002u);               /* 0x05C3DE move.w #$2, $80(a4) */
        push_long(m, r, 0x0005C3EAu);               /* 0x05C3E4 jsr $4b736.l */
        rc = sGl_4B736(m, r);
        if (rc < 0)
            return -1;
        if (rc == 2)
            return 0;                               /* 0x4B75A unwound the frame itself */
        if (rd16(m, a4 + 0x142u) == 1u)             /* 0x05C3EA cmpi.w #$1, $142(a4) ; beq.b $5c3a0 */
            return sGl_5C3A0(m, r);
        wr32(m, a4 + 0x04u, 0x0005C3FAu);           /* 0x05C3F2 move.l #$5c3fa, $4(a4) */
        if (rd16(m, a4 + 0x140u) == 0u)             /* 0x05C3FA tst.w $140(a4) ; beq.b $5c3e4 */
            continue;
        push_long(m, r, 0x0005C406u);               /* 0x05C400 jsr $4b8b2.l */
        Gl_04B8B2(m, r);
        return sGl_5C680(m, r);                     /* 0x05C406 bra.w $5c680 */
    }
}

/* ROM 0x05C43E: if the target the object aims at (A1 from 0x4B4F6) is inside the
 * on-screen window (|dx| <= 0x70, |dy| <= 0x68 after the 0x38/0x70/0x48 margins)
 * run the 0x5C6FC physics body, else the 0x5C3DE script step. */
static int sGl_5C43E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05C43E movem.w $24(a4),d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    push_long(m, r, 0x0005C44Au);                   /* 0x05C444 jsr $4b4f6.l */
    Gl_04B4F6(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x05C44A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    w = (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[1] + 0x24u)); /* 0x05C450 sub.w $24(a1), d0 */
    w = (uint16_t)(w + 0x0038u);                    /* 0x05C454 addi.w #$38, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0070u)                                /* 0x05C458 cmpi.w #$70, d0 ; bhi.w $5c6fc */
        return sGl_5C6FCbody(m, r);
    w = (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[1] + 0x26u)); /* 0x05C460 sub.w $26(a1), d1 */
    w = (uint16_t)(w - 0x0070u);                    /* 0x05C464 subi.w #$70, d1 */
    w = (uint16_t)(w + 0x0048u);                    /* 0x05C468 addi.w #$48, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    if (w > 0x0068u)                                /* 0x05C46C cmpi.w #$68, d1 ; bhi.w $5c6fc */
        return sGl_5C6FCbody(m, r);
    return sGl_5C3DE(m, r);                         /* 0x05C474 bra.w $5c3de */
}

/* ROM 0x05C83A: shared tail of the physics body: convert the world position with
 * 0x2A0D4 and run the damage/sprite tail 0x5C848. */
static int sGl_5C83A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x05C83A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                  /* 0x05C83E move.l $14(a4), d1 */
    push_long(m, r, 0x0005C848u);                   /* 0x05C842 jsr $2a0d4.l */
    sGl_02A0D4(m, r);
    return sGl_05C848(m, r);
}

/* ROM 0x05C418: if the object still carries lock-on layers ($3C(a4) & 0x0F000F00)
 * run the 0x5C3DE script step; otherwise the 0x5C83A tail when $26(a4) is above
 * 0x58, else the 0x5C3DE script step as well. */
static int sGl_5C418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t v = rd32(m, a4 + 0x3Cu);               /* 0x05C418 move.l $3c(a4), d0 */

    v = v & 0x0F000F00u;                            /* 0x05C41C andi.l #$f000f00, d0 */
    r->d[0] = v;
    if (v != 0u)                                    /* 0x05C422 bne.b $5c3de */
        return sGl_5C3DE(m, r);
    if ((int16_t)rd16(m, a4 + 0x26u) > (int16_t)0x0058) /* 0x05C424 cmpi.w #$58, $26(a4) ; bgt.w $5c83a */
        return sGl_5C83A(m, r);
    return sGl_5C3DE(m, r);                         /* 0x05C42E bra.b $5c3de */
}

/* ROM 0x05C3E4: the 0x5C3DE loop entered at its jsr: one 0x4B736 script step,
 * then either the 0x5C3A0 continuation, the armed 0x4B8B2 + 0x5C680 step, or
 * another script step while $140(a4) stays clear. */
static int sGl_5C3E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    for (;;) {
        push_long(m, r, 0x0005C3EAu);               /* 0x05C3E4 jsr $4b736.l */
        rc = sGl_4B736(m, r);
        if (rc < 0)
            return -1;
        if (rc == 2)
            return 0;                               /* 0x4B75A unwound the frame itself */
        if (rd16(m, a4 + 0x142u) == 1u)             /* 0x05C3EA cmpi.w #$1, $142(a4) ; beq.b $5c3a0 */
            return sGl_5C3A0(m, r);
        wr32(m, a4 + 0x04u, 0x0005C3FAu);           /* 0x05C3F2 move.l #$5c3fa, $4(a4) */
        if (rd16(m, a4 + 0x140u) == 0u)             /* 0x05C3FA tst.w $140(a4) ; beq.b $5c3e4 */
            continue;
        push_long(m, r, 0x0005C406u);               /* 0x05C400 jsr $4b8b2.l */
        Gl_04B8B2(m, r);
        return sGl_5C680(m, r);                     /* 0x05C406 bra.w $5c680 */
    }
}

/* ROM 0x05C3FA: while the script arming flag $140(a4) is clear keep stepping the
 * script (0x5C3E4); once armed run 0x4B8B2 and continue with 0x5C680. */
static int sGl_5C3FA(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x140u) == 0u)            /* 0x05C3FA tst.w $140(a4) ; beq.b $5c3e4 */
        return sGl_5C3E4(m, r);
    push_long(m, r, 0x0005C406u);                   /* 0x05C400 jsr $4b8b2.l */
    Gl_04B8B2(m, r);
    return sGl_5C680(m, r);                         /* 0x05C406 bra.w $5c680 */
}

/* ROM 0x05C38E: install the 0x5C6FC continuation, state 1, run the body. */
static int sGl_5C38E(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x04u, 0x0005C6FCu);          /* 0x05C38E move.l #$5c6fc, $4(a4) */
    wr16(m, r->a[4] + 0x80u, 0x0001u);              /* 0x05C396 move.w #$1, $80(a4) */
    return sGl_5C6FCbody(m, r);                     /* 0x05C39C bra.w $5c6fc */
}

/* ROM 0x05C3B2: state 1 + one 0x4B736 script step; a finished script hands over to
 * 0x5C38E, otherwise 0x5C3CE is installed and the loop continues until $140(a4)
 * arms 0x4B8B2 + 0x5C680. */
static int sGl_5C3B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x80u, 0x0001u);                   /* 0x05C3B2 move.w #$1, $80(a4) */
    for (;;) {
        push_long(m, r, 0x0005C3BEu);               /* 0x05C3B8 jsr $4b736.l */
        rc = sGl_4B736(m, r);
        if (rc < 0)
            return -1;
        if (rc == 2)
            return 0;
        if (rd16(m, a4 + 0x142u) == 1u)             /* 0x05C3BE cmpi.w #$1, $142(a4) ; beq.b $5c38e */
            return sGl_5C38E(m, r);
        wr32(m, a4 + 0x04u, 0x0005C3CEu);           /* 0x05C3C6 move.l #$5c3ce, $4(a4) */
        if (rd16(m, a4 + 0x140u) == 0u)             /* 0x05C3CE tst.w $140(a4) ; beq.b $5c3b8 */
            continue;
        push_long(m, r, 0x0005C3DAu);               /* 0x05C3D4 jsr $4b8b2.l */
        Gl_04B8B2(m, r);
        return sGl_5C680(m, r);                     /* 0x05C3DA bra.w $5c680 */
    }
}

/* ROM 0x05C40A: install continuation 0x5C418, state 1, fall into its body. */
static int sGl_5C40A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x04u, 0x0005C418u);          /* 0x05C40A move.l #$5c418, $4(a4) */
    wr16(m, r->a[4] + 0x80u, 0x0001u);              /* 0x05C412 move.w #$1, $80(a4) */
    return sGl_5C418(m, r);                         /* 0x05C418 falls through */
}

/* ROM 0x05C430: install continuation 0x5C43E, state 2, fall into its body. */
static int sGl_5C430(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x04u, 0x0005C43Eu);          /* 0x05C430 move.l #$5c43e, $4(a4) */
    wr16(m, r->a[4] + 0x80u, 0x0002u);              /* 0x05C438 move.w #$2, $80(a4) */
    return sGl_5C43E(m, r);                         /* 0x05C43E falls through */
}

/* ROM 0x05C296: (re)initialise the effect object A4 from its setup bytes ($40,
 * $41, $42, $43): energy, timers, scroll-relative position, the 8-entry frame
 * delay table 0x5C33E, the animation script pointer table 0x5C36E, then jump into
 * the state handler from table 0x5C34E selected by the state byte $41. */
int Gl_05C296(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint32_t a0;
    uint8_t b;

    wr16(m, a4 + 0x46u, 0x0020u);                   /* 0x05C296 move.w #$20, $46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)                   /* 0x05C29C tst.b $40(a4) ; beq.b $5c2a8 */
        wr16(m, a4 + 0x46u, 0x003Eu);               /* 0x05C2A2 move.w #$3e, $46(a4) */
    wr16(m, a4 + 0x36u, 0x00DFu);                   /* 0x05C2A8 move.w #$df, $36(a4) */
    d0 = rd32(m, a4 + 0x0Cu);                       /* 0x05C2AE move.l $c(a4), d0 */
    wr32(m, a4 + 0x14u, d0);                        /* 0x05C2B2 move.l d0, $14(a4) */
    d0 = d0 - rd32(m, a5 - 0x2964u);                /* 0x05C2B6 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, d0);                        /* 0x05C2BA move.l d0, $c(a4) */
    wr16(m, a4 + 0x26u, 0x0100u);                   /* 0x05C2BE move.w #$100, $26(a4) */
    wr32(m, a4 + 0x18u, 0u);                        /* 0x05C2C4 clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0u);                        /* 0x05C2C8 clr.l $1c(a4) */
    d0 = rd16(m, a5 - 0x7F0Au) & 0x0007u;           /* 0x05C2CC move.w -$7f0a(a5),d0 ; 0x05C2D0 andi.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a4 + 0x70u, rd16(m, 0x0005C33Eu + d0 * 2u)); /* 0x05C2D4 move.w table(pc,d0.w*2), $70(a4) */
    wr16(m, a4 + 0x72u, 0u);                        /* 0x05C2DC clr.w $72(a4) */

    d2 = 0xFFFFFFFEu;                               /* 0x05C2E0 moveq #$fe, d2 */
    r->d[2] = d2;
    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x05C2E2 move.b $42(a4), d0 */
    r->d[0] = d0;
    d1 = (r->d[1] & 0xFFFFFF00u) | (d0 & 0x000000FFu); /* 0x05C2E6 move.b d0, d1 */
    r->d[1] = d1;
    b = (uint8_t)((uint8_t)d0 & 0xF0u);             /* 0x05C2E8 andi.b #$f0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x62u, (b != 0u) ? 0xFFu : 0x00u);  /* 0x05C2EC sne.b $62(a4) */
    if (b != 0u)                                    /* 0x05C2F0 beq.b $5c2f4 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d2); /* 0x05C2F2 neg.w d2 */
    r->d[2] = d2;
    wr16(m, a4 + 0x64u, (uint16_t)d2);              /* 0x05C2F4 move.w d2, $64(a4) */
    {
        uint16_t w = (uint16_t)((uint16_t)d1 & 0x000Fu); /* 0x05C2F8 andi.w #$f, d1 */
        w = (uint16_t)((w >> 4) | (w << 12));            /* 0x05C2FC ror.w #$4, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x88u, w);                     /* 0x05C2FE */
        wr16(m, a4 + 0x8Au, w);                     /* 0x05C302 */
        wr16(m, a4 + 0x8Cu, w);                     /* 0x05C306 */
        wr16(m, a4 + 0x8Eu, w);                     /* 0x05C30A */
    }
    wr16(m, a4 + 0x80u, 0u);                        /* 0x05C30E clr.w $80(a4) */
    wr16(m, a4 + 0x82u, 0u);                        /* 0x05C312 */
    wr16(m, a4 + 0x84u, 0u);                        /* 0x05C316 */

    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x05C31A moveq #$0,d0 ; 0x05C31C move.b $43(a4),d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x14Cu, rd32(m, 0x0005C36Eu + (uint32_t)(d0 & 0xFFu) * 4u)); /* 0x05C320 move.l table(pc,d0.w*4), $14c(a4) */
    wr16(m, a4 + 0x148u, 0u);                       /* 0x05C328 clr.w $148(a4) */

    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x05C32C moveq #$0,d0 ; 0x05C32E move.b $41(a4),d0 */
    r->d[0] = d0;
    a0 = rd32(m, 0x0005C34Eu + (uint32_t)(d0 & 0xFFu) * 4u); /* 0x05C332 movea.l table(pc,d0.w*4), a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x04u, a0);                        /* 0x05C338 move.l a0, $4(a4) */

    switch (d0 & 0xFFu) {                           /* 0x05C33C jmp (a0) */
    case 0: return sGl_5C38E(m, r);                 /* 0x05C38E */
    case 1: return sGl_5C3A0(m, r);                 /* 0x05C3A0 */
    case 2: return sGl_5C3B2(m, r);                 /* 0x05C3B2 */
    case 3: return sGl_5C3DE(m, r);                 /* 0x05C3DE */
    case 4: return sGl_5C40A(m, r);                 /* 0x05C40A */
    case 5: return sGl_5C430(m, r);                 /* 0x05C430 */
    case 6: return -1;                              /* 0x05C478 (no capture reaches it yet, not counted) */
    default: return -1;                             /* 0x05C4E0 (no capture reaches it yet, not counted) */
    }
}
