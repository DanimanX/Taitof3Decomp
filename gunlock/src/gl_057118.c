/* ROM 0x057118: update boss stage-2 body, turrets, multi-joint arms, and damage/death logic. */
#include "gl_auto.h"

static void s_divs_w(uint32_t *dn, int16_t divisor)
{
    int32_t dividend = (int32_t)*dn;
    int32_t q, rem;

    if (divisor == 0)
        return;
    q = dividend / (int32_t)divisor;
    rem = dividend % (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return;
    *dn = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

static void s_divu_w(uint32_t *dn, uint16_t divisor)
{
    uint32_t dividend = *dn;
    uint32_t q, rem;

    if (divisor == 0u)
        return;
    q = dividend / (uint32_t)divisor;
    rem = dividend % (uint32_t)divisor;
    if (q > 0xFFFFu)
        return;
    *dn = ((rem & 0xFFFFu) << 16) | (q & 0xFFFFu);
}

/* ROM 0x03A51A: allocate a secondary projectile/bullet slot and initialize it. */
static int sGl_03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                               /* 0x03A51A move.l d7,-(a7) */
    tog = (uint8_t)(~rd8(m, a5 + 0x620Au));                 /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, tog);
    if ((int8_t)tog >= 0) {                                 /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00418A08u;                                   /* 0x03A522 lea.l $418a08.l,a1 */
        d7w = 0x001Fu;                                      /* 0x03A528 move.w #$1f,d7 */
        do {
            if (rd16(m, a1) == 0u)                          /* 0x03A52C..0x03A52E */
                goto found;
            a1 += 0x80u;                                    /* 0x03A530 */
            d7w = (uint16_t)(d7w - 1u);                     /* 0x03A534 dbra */
        } while (d7w != 0xFFFFu);
        r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;          /* 0x03A538 */
        r->a[1] = 0u;                                       /* 0x03A53A */
        r->a[7] += 4u;                                      /* 0x03A53E rts */
        return 0;
    }

    a1 = 0x00419A08u;                                       /* 0x03A540 lea.l $419a08.l,a1 */
    d7w = 0x001Fu;                                          /* 0x03A546 move.w #$1f,d7 */
    do {
        a1 -= 0x80u;                                        /* 0x03A54A */
        if (rd16(m, a1) == 0u)                              /* 0x03A54E..0x03A550 */
            goto found;
        d7w = (uint16_t)(d7w - 1u);                         /* 0x03A552 dbra */
    } while (d7w != 0xFFFFu);
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x03A556 */
    r->a[1] = 0u;                                           /* 0x03A558 */
    r->a[7] += 4u;                                          /* 0x03A55C rts */
    return 0;

found:
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x03A55E move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x00039434u + (uint32_t)((int32_t)(int16_t)r->d[3] * 4))); /* 0x03A560 */
    wr32(m, a1 + 0x08u, r->d[0]);                           /* 0x03A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                           /* 0x03A56E */
    wr32(m, a1 + 0x3Cu, 0u);                                /* 0x03A572 */
    wr16(m, a1 + 0x34u, 0u);                                /* 0x03A576 */
    wr16(m, a1 + 0x3Au, 0u);                                /* 0x03A57A */
    wr16(m, a1 + 0x24u, 0x07FFu);                           /* 0x03A57E */
    wr16(m, a1 + 0x26u, 0x07FFu);                           /* 0x03A584 */
    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x03A58A */
    r->a[7] += 4u;                                          /* 0x03A58E rts */
    return 0;
}

/* ROM 0x048FA0: look up 2D velocity vector (d0, d1) from angle d0.b and speed d1.w. */
static int sGl_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    uint16_t d0w;
    uint8_t d0b;
    uint32_t a0;

    d1w <<= 2;                                              /* 0x048FA2 */
    d1w = (uint16_t)(d1w + d2w);                            /* 0x048FA4 */
    d1w <<= 3;                                              /* 0x048FA6 */
    r->d[1] = set_word(r->d[1], d1w);

    d0b = (uint8_t)((uint8_t)r->d[0] + 4u);                 /* 0x048FA8 */
    d0w = (uint16_t)d0b & 0x00F8u;                          /* 0x048FAA */
    d2w = d0w >> 5;                                         /* 0x048FAE..0x048FB0 */
    r->d[2] = set_word(r->d[2], d2w);

    switch (d2w) {                                          /* 0x048FB2 */
    case 0:
        d0w = (uint16_t)(d0w + d1w);                        /* 0x048FD8 */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x048FDA */
        r->d[0] = rd32(m, a0);                              /* 0x048FE0 */
        r->d[1] = rd32(m, a0 + 4u);                         /* 0x048FE2 */
        break;
    case 1:
        d0b = (uint8_t)(-(int8_t)d0b + 0x40);               /* 0x048FE6..0x048FE8 */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x048FEC */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x048FEE */
        r->d[1] = rd32(m, a0);                              /* 0x048FF4 */
        r->d[0] = rd32(m, a0 + 4u);                         /* 0x048FF6 */
        break;
    case 2:
        d0b = (uint8_t)(d0b - 0x40u);                       /* 0x048FFA */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x048FFE */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x049000 */
        r->d[1] = rd32(m, a0);                              /* 0x049006 */
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));   /* 0x049008..0x04900A */
        break;
    case 3:
        d0b = (uint8_t)(-(int8_t)d0b + 0x80);               /* 0x04900E..0x049010 */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x049014 */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x049016 */
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0));        /* 0x04901C..0x049020 */
        r->d[1] = rd32(m, a0 + 4u);                         /* 0x04901E */
        break;
    case 4:
        d0b = (uint8_t)(d0b - 0x80u);                       /* 0x049024 */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x049028 */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x04902A */
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0));        /* 0x049030..0x049034 */
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));   /* 0x049032..0x049036 */
        break;
    case 5:
        d0b = (uint8_t)(-(int8_t)d0b + 0xC0);               /* 0x04903A..0x04903C */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x049040 */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x049042 */
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0));        /* 0x049048..0x04904E */
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));   /* 0x04904A..0x04904C */
        break;
    case 6:
        d0b = (uint8_t)(d0b - 0xC0u);                       /* 0x049052 */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x049056 */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x049058 */
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0));        /* 0x04905E..0x049062 */
        r->d[0] = rd32(m, a0 + 4u);                         /* 0x049060 */
        break;
    default:
        d0b = (uint8_t)(-(int8_t)d0b);                      /* 0x049066 */
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;      /* 0x049068 */
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x04906A */
        r->d[0] = rd32(m, a0);                              /* 0x049070 */
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));   /* 0x049072..0x049074 */
        break;
    }
    r->a[0] = a0 + 4u;
    r->a[7] += 4u;                                          /* 0x048FE4 etc. rts */
    return 0;
}

/* ROM 0x04B624: compute frame step count (d0.w) and interpolation step (d1.w). */
static int sGl_04B624(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)(d1w + d2w);                   /* 0x04B624..0x04B626 */
    uint16_t q;

    (void)m;
    r->d[3] = set_word(r->d[3], d3w);
    r->d[0] += r->d[0];                                     /* 0x04B628 add.l d0,d0 */
    s_divu_w(&r->d[0], d3w);                                /* 0x04B62A divu.w d3,d0 */
    q = (uint16_t)r->d[0];
    if (q != 0u) {                                          /* 0x04B62C beq.b $4b636 */
        uint16_t tmp = d1w;                                 /* 0x04B62E exg.l d1,d2 (low words) */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d2w;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | tmp;
        {
            uint32_t t = r->d[1]; r->d[1] = r->d[2]; r->d[2] = t; /* full exg.l */
            d1w = (uint16_t)(r->d[1] - r->d[2]);            /* 0x04B630 sub.w d2,d1 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;      /* 0x04B632 ext.l d1 */
            s_divs_w(&r->d[1], (int16_t)q);                 /* 0x04B634 divs.w d0,d1 */
        }
    }
    r->a[7] += 4u;                                          /* 0x04B636 rts */
    return 0;
}

/* ROM 0x048B8A: spawn an angled projectile with initial offset and perspective speed. */
static int sGl_048B8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t d3b;
    uint16_t d4w;

    if (rd8(m, a5 - 0x34EFu) == 0u || rd8(m, a5 - 0x5CE4u) != 0u) { /* 0x048B8A..0x048B96 */
        r->d[0] = 0u;                                       /* 0x048C6A */
        r->a[7] += 4u;                                      /* 0x048C6C rts */
        return 0;
    }

    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] << 8) + rd32(m, a5 - 0x2968u); /* 0x048B9A..0x048B9E */
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[1] << 8);   /* 0x048BA2..0x048BA4 */
    r->d[3] = 2u;                                           /* 0x048BA6 */
    push_long(m, r, 0x00048BAEu);                           /* 0x048BA8 jsr $3a51a.l */
    sGl_03A51A(m, r);
    a1 = r->a[1];
    if (a1 == 0u) {                                         /* 0x048BAE */
        r->d[0] = 0u;                                       /* 0x048C6A */
        r->a[7] += 4u;                                      /* 0x048C6C rts */
        return 0;
    }

    wr32(m, a1 + 0x70u, r->a[0]);                           /* 0x048BB2 */
    {
        uint8_t ang = (uint8_t)r->d[5];                     /* 0x048BB6 */
        int16_t spd = (int16_t)r->d[6];                     /* 0x048BB8 */
        if (spd < 0) {                                      /* 0x048BBA */
            spd = (int16_t)(-spd);                          /* 0x048BBC */
            ang = (uint8_t)(ang + 0x80u);                   /* 0x048BBE */
        }
        d3b = ang;                                          /* 0x048BC2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
        r->d[1] = set_word(r->d[1], (uint16_t)spd);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
        push_long(m, r, 0x00048BC8u);                       /* 0x048BC4 jsr $48fa0(pc) */
        sGl_048FA0(m, r);
        wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]); /* 0x048BC8 */
        wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]); /* 0x048BCC */
    }
    {
        uint8_t ang = d3b;                                  /* 0x048BD0 */
        int16_t spd = (int16_t)r->d[7];                     /* 0x048BD2 */
        if (spd < 0) {                                      /* 0x048BD4 */
            spd = (int16_t)(-spd);                          /* 0x048BD6 */
            ang = (uint8_t)(ang - 0x40u);                   /* 0x048BD8 */
        } else {
            ang = (uint8_t)(ang + 0x40u);                   /* 0x048BDE */
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
        r->d[1] = set_word(r->d[1], (uint16_t)spd);
        push_long(m, r, 0x00048BE6u);                       /* 0x048BE2 jsr $48fa0(pc) */
        sGl_048FA0(m, r);
        wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]); /* 0x048BE6 */
        wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]); /* 0x048BEA */
    }

    r->d[0] = 0x00003000u;                                  /* 0x048C16 */
    d4w = (uint16_t)(((uint16_t)r->d[4] & 0x000Fu) << 4);   /* 0x048C1C..0x048C20 */
    d4w = (uint16_t)(d4w + rd16(m, a5 - 0x5CF0u));          /* 0x048C22 */
    r->d[4] = set_word(r->d[4], d4w);
    {
        uint16_t d2w = rd16(m, 0x00048AAAu + (uint32_t)((int32_t)(int16_t)d4w * 2)); /* 0x048C26 */
        uint32_t d3;
        r->d[2] = set_word(r->d[2], d2w);
        wr16(m, a1 + 0x64u, d2w);                           /* 0x048C2C */
        r->d[1] = (uint32_t)((int32_t)(int16_t)d2w << 8);   /* 0x048C30..0x048C34 */
        d3 = (rd32(m, a1 + 0x10u) >> 8);                    /* 0x048C36..0x048C3A */
        d3 = set_word(d3, (uint16_t)d3 + 0x0100u);          /* 0x048C3C */
        r->d[3] = d3;
        s_divu_w(&r->d[1], (uint16_t)d3);                   /* 0x048C40 */
        wr16(m, a1 + 0x66u, (uint16_t)r->d[1]);             /* 0x048C42 */
    }
    push_long(m, r, 0x00048C4Cu);                           /* 0x048C46 jsr $4b624.l */
    sGl_04B624(m, r);
    wr16(m, a1 + 0x60u, (uint16_t)r->d[0]);                 /* 0x048C4C */
    wr16(m, a1 + 0x68u, (uint16_t)r->d[1]);                 /* 0x048C50 */
    r->d[1] = rd32(m, a1 + 0x10u);                          /* 0x048C54 */
    s_divu_w(&r->d[1], (uint16_t)r->d[0]);                  /* 0x048C58 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(-(int16_t)(uint16_t)r->d[1]); /* 0x048C5A..0x048C5C */
    wr32(m, a1 + 0x20u, r->d[1]);                           /* 0x048C5E */
    wr8(m, a1 + 0x62u, (uint8_t)r->d[5]);                   /* 0x048C62 */
    r->d[0] = 0xFFFFFFFFu;                                  /* 0x048C66 */
    r->a[7] += 4u;                                          /* 0x048C68 rts */
    return 0;
}

/* ROM 0x057AAA: position part relative to boss screen coords and draw sprite. */
static int sGl_057AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d4w = (int16_t)(0x0100 - (int16_t)rd16(m, a4 + 0x44u)); /* 0x057AAA..0x057AAE */
    uint16_t d6w = (uint16_t)r->d[6] & 0x000Fu;             /* 0x057AB2 */
    int16_t offx = (int16_t)rd16(m, 0x00057AF6u + (uint32_t)d6w * 2u); /* 0x057AB6 */
    int16_t offy = (int16_t)rd16(m, 0x00057B16u + (uint32_t)d6w * 2u); /* 0x057ABC */
    int16_t offz = (int16_t)rd16(m, 0x00057B36u + (uint32_t)d6w * 2u); /* 0x057AD2 */
    uint32_t p0 = (uint32_t)((int32_t)offx * (int32_t)d4w); /* 0x057AC2 muls.w d4,d0 */
    uint32_t p1 = (uint32_t)((int32_t)offy * (int32_t)d4w); /* 0x057ACA muls.w d4,d1 */
    int16_t x, y;

    r->d[6] = set_word(r->d[6], d6w);
    x = (int16_t)((int16_t)p0 >> 8) + (int16_t)rd16(m, a4 + 0x24u); /* 0x057AC4..0x057AC6 */
    y = (int16_t)((int16_t)p1 >> 8) + (int16_t)rd16(m, a4 + 0x26u); /* 0x057ACC..0x057ACE */
    r->d[0] = set_word(p0, (uint16_t)x);
    r->d[1] = set_word(p1, (uint16_t)y);
    r->d[2] = rd32(m, a4 + 0x10u) + (uint32_t)(int32_t)offz; /* 0x057AD8..0x057ADA */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));       /* 0x057ADE */
    if ((uint8_t)r->d[7] == 0u) {                           /* 0x057AE2 */
        push_long(m, r, 0x00057AECu);                       /* 0x057AE6 */
        if (Gl_029A0E(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                      /* 0x057AEC rts */
        return 0;
    }
    push_long(m, r, 0x00057AF4u);                           /* 0x057AEE */
    if (Gl_029A60(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                          /* 0x057AF4 rts */
    return 0;
}

/* ROM 0x057B56: project boss sub-part with custom Z offset and draw sprite. */
static int sGl_057B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int16_t d6w = (int16_t)r->d[6];
    uint32_t d2 = rd32(m, a4 + 0x10u) + (uint32_t)(int32_t)(int16_t)rd16(m, 0x00057B36u + (uint32_t)(d6w * 2)); /* 0x057B56..0x057B5C */
    uint32_t d0 = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u); /* 0x057B60, 0x057B70 */
    uint32_t d1 = rd32(m, a4 + 0x0Cu);                      /* 0x057B64 */
    uint16_t d4w = (uint16_t)(((int32_t)d2 >> 8) + 0x0100); /* 0x057B68..0x057B6C */
    int16_t d4s;

    r->d[2] = d2;
    r->d[4] = set_word(d2, d4w);
    r->d[0] = d0;
    r->d[1] = d1;
    s_divs_w(&r->d[0], (int16_t)d4w);                       /* 0x057B74 */
    s_divs_w(&r->d[1], (int16_t)d4w);                       /* 0x057B76 */
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]);                /* 0x057B78 */
    wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);                /* 0x057B7C */

    d4s = (int16_t)(0x0100 - (int16_t)rd16(m, a4 + 0x44u)); /* 0x057B8A..0x057B8E */
    {
        uint32_t p0 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00057AF6u + (uint32_t)(d6w * 2)) * (int32_t)d4s); /* 0x057B80, 0x057B92 muls.w */
        uint32_t p1 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00057B16u + (uint32_t)(d6w * 2)) * (int32_t)d4s); /* 0x057B86, 0x057B96 muls.w */
        d0 = set_word(p0, (uint16_t)(((int16_t)p0 >> 8) + (int16_t)rd16(m, a4 + 0x144u))); /* 0x057B94, 0x057B9E */
        d1 = set_word(p1, (uint16_t)(((int16_t)p1 >> 8) + (int16_t)rd16(m, a4 + 0x146u))); /* 0x057B98, 0x057BA2 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));       /* 0x057B9A */
    if ((uint16_t)r->d[7] == 0u) {                          /* 0x057BA6 */
        /* 0x057BAA (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x00057BB8u);                           /* 0x057BB2 */
    if (Gl_029A60(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                          /* 0x057BB8 rts */
    return 0;
}

int Gl_057118(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x2BCu) - 1u);              /* 0x057118 subq.w */
    wr16(m, a4 + 0x2BCu, w);
    if ((int16_t)w < 0) {                                   /* 0x05711C bpl.w $57180 */
        uint16_t d0w = (uint16_t)(0x0020u - (rd16(m, a5 - 0x5CF0u) & 0x000Eu)); /* 0x057120..0x05712C */
        wr16(m, a4 + 0x2BCu, d0w);                          /* 0x05712E */
        d0w = (uint16_t)((rd16(m, a5 - 0x7F08u) & 7u) << 2); /* 0x057132..0x05713A */
        wr8(m, a4 + 0xC8u, (uint8_t)d0w);                   /* 0x05713C */
        wr8(m, a4 + 0xC9u, 7u);                             /* 0x057140 */
        do {
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u)); /* 0x057146 */
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x26u) + 0x0018u)); /* 0x05714A..0x05714E */
            r->d[2] = rd32(m, a4 + 0x10u) - 0x00000100u;    /* 0x057152..0x057156 */
            r->d[4] = 0xFF070002u;                          /* 0x05715C */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0xC8u); /* 0x057162 */
            r->d[6] = 0x00000010u;                          /* 0x057166 */
            r->d[7] = 0u;                                   /* 0x057168 */
            r->a[0] = a4 + 0x24u;                           /* 0x05716A */
            push_long(m, r, 0x00057174u);                   /* 0x05716E */
            sGl_048B8A(m, r);
            wr8(m, a4 + 0xC8u, (uint8_t)(rd8(m, a4 + 0xC8u) + 0x20u)); /* 0x057174 */
            {
                uint8_t c9 = (uint8_t)(rd8(m, a4 + 0xC9u) - 1u); /* 0x05717A */
                wr8(m, a4 + 0xC9u, c9);
                if ((int8_t)c9 < 0)                         /* 0x05717E */
                    break;
            }
        } while (1);
    }

    {                                                       /* 0x057180..0x0571A8 */
        uint32_t d0 = rd32(m, a4 + 0x130u) - rd32(m, a4 + 0x18u);
        uint32_t d1 = rd32(m, a4 + 0x134u) - rd32(m, a4 + 0x1Cu);
        d0 = (uint32_t)((int32_t)d0 >> 6);
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);
        d1 = (uint32_t)((int32_t)d1 >> 6);
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d1);
        d0 = rd32(m, a4 + 0x18u);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
        d1 = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);
        r->d[0] = d0;
        r->d[1] = d1;
    }

    if ((int16_t)rd16(m, a4 + 0x2F0u) >= 0)                 /* 0x0571AC..0x0571B0 */
        wr16(m, a4 + 0x2F0u, (uint16_t)(rd16(m, a4 + 0x2F0u) - 1u)); /* 0x0571B2 */

    if (rd8(m, a4 + 0x122u) == 0u && rd8(m, a4 + 0x62u) == 0u &&
        rd8(m, a5 - 0x34EFu) != 0u && (int16_t)rd16(m, a4 + 0x2F0u) < 0) { /* 0x0571B6..0x0571CC */
        /* 0x0571CE..0x057206 (no capture reaches it yet, not counted) */
        return -1;
    }

    {                                                       /* 0x05720C..0x057220 */
        uint8_t b = (uint8_t)(rd8(m, a4 + 0x274u) + 1u);
        uint16_t d0w = 0x009Eu;
        wr8(m, a4 + 0x274u, b);
        if ((b & 1u) != 0u)
            d0w = 0x00A2u;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x276u, d0w);
    }

    if (rd8(m, a4 + 0x10Cu) != 0u) {                        /* 0x057224..0x057228 */
        /* 0x05722A..0x05727C (no capture reaches it yet, not counted) */
        return -1;
    }

    {                                                       /* 0x057282..0x0572C6 */
        uint32_t d1 = 0x00012000u;
        uint32_t d0 = rd32(m, a4 + 0x10u);
        uint16_t d2w, d4w;
        d0 = (uint32_t)((int32_t)d0 >> 8) & 0x0000FFFFu;
        d0 = set_word(d0, (uint16_t)d0 + 0x0100u);
        r->d[0] = d0;
        r->d[1] = d1;
        s_divs_w(&r->d[1], (int16_t)(uint16_t)d0);
        d4w = (uint16_t)(0x0100 - (int16_t)(uint16_t)r->d[1]);
        if ((int16_t)d4w < 0)
            d4w = 0u;
        r->d[4] = (int16_t)d4w == 0 ? 0u : set_word(r->d[4], d4w);
        wr16(m, a4 + 0x44u, d4w);

        r->d[0] = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        d2w = (uint16_t)(((int32_t)rd32(m, a4 + 0x10u) >> 8) + 0x0100);
        r->d[2] = set_word(rd32(m, a4 + 0x10u), d2w);
        s_divs_w(&r->d[0], (int16_t)d2w);
        s_divs_w(&r->d[1], (int16_t)d2w);
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    }

    r->d[2] = rd32(m, a4 + 0x10u);                          /* 0x0572CA */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));       /* 0x0572CE */
    r->d[5] = 0u;                                           /* 0x0572D2 */
    r->a[0] = 0x000C1CCEu;                                  /* 0x0572D4 */
    push_long(m, r, 0x000572E0u);                           /* 0x0572DA */
    if (Gl_029A60(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 0x62u) != 0u) {                         /* 0x0572E0..0x0572E4 */
        /* 0x0572E8..0x057368 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0xC7u) == 0u) {                         /* 0x05736C..0x057370 */
        /* 0x057374..0x057458 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0xC6u) == 0u) {                         /* 0x05745E..0x057462 */
        if (rd8(m, a4 + 0x62u) == 0u && rd8(m, a4 + 0x118u) == 0u) { /* 0x057466..0x057470 */
            r->a[0] = a4 + 0xB8u;                           /* 0x057472 */
            push_long(m, r, 0x0005747Cu);                   /* 0x057476 */
            if (Gl_0307F8(m, r) < 0)
                return -1;
            {
                uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu; /* 0x05747C..0x05747E */
                r->d[0] = set_word(r->d[0], d0w);
                if (d0w != 0u) {                            /* 0x057482 beq.b $574b0 */
                    uint16_t hp = (uint16_t)(rd16(m, a4 + 0x98u) - d0w); /* 0x057484 */
                    wr16(m, a4 + 0x98u, hp);
                    if ((int16_t)hp < 0) {                  /* 0x057488 */
                        /* 0x05748A..0x0574A0 (no capture reaches it yet, not counted) */
                        return -1;
                    }
                    if ((int16_t)rd16(m, a4 + 0x90u) < 0)   /* 0x0574A4..0x0574A8 */
                        wr16(m, a4 + 0x90u, 1u);            /* 0x0574AA */
                }
            }
        }
        r->d[5] = 0u;                                       /* 0x0574B0 */
        {
            uint32_t d3 = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x0574B2 */
            if (rd16(m, a5 - 0x5CE4u) == 0u) {              /* 0x0574B6..0x0574BA */
                int16_t w90 = (int16_t)rd16(m, a4 + 0x90u); /* 0x0574BC */
                if (w90 >= 0) {                             /* 0x0574C0 */
                    w90--;                                  /* 0x0574C2 */
                    wr16(m, a4 + 0x90u, (uint16_t)w90);     /* 0x0574C4 */
                    if (w90 >= 0)                           /* 0x0574C8 */
                        d3 = 2u;                            /* 0x0574CA */
                }
            }
            r->d[3] = d3;
        }
        if (rd32(m, a4 + 0x10u) == 0u) {                    /* 0x0574CC..0x0574D0 */
            /* 0x0574D2..0x0574F8 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[6] = 6u;                                       /* 0x0574FA */
        r->d[7] = 0u;                                       /* 0x0574FC */
        r->a[0] = 0x000C22ECu;                              /* 0x0574FE */
        push_long(m, r, 0x00057508u);                       /* 0x057504 */
        if (sGl_057AAA(m, r) < 0)
            return -1;

        if (rd8(m, a4 + 0x118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x62u) == 0u) { /* 0x057508..0x057518 */
            r->d[2] = ((uint32_t)rd16(m, a4 + 0x98u) << 16) | 0x0004u; /* 0x05751A..0x057520 */
            r->d[3] = 4u;                                   /* 0x057524 */
            r->d[5] = rd32(m, a4 + 0x08u) + 0x00001B00u;    /* 0x057526..0x05752A */
            r->d[6] = rd32(m, a4 + 0x0Cu) - 0x00000900u;    /* 0x057530..0x057534 */
            r->d[7] = rd32(m, a4 + 0x10u) - 0x00000200u;    /* 0x05753A..0x05753E */
            r->a[0] = a4 + 0xB8u;                           /* 0x057544 */
            push_long(m, r, 0x0005754Eu);                   /* 0x057548 */
            if (Gl_030446(m, r) < 0)
                return -1;
        }
    }

    if (rd8(m, a4 + 0x62u) != 0u) {                         /* 0x05754E..0x057552 */
        /* 0x057556..0x057676 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0xC5u) != 2u) {                         /* 0x05767C..0x057682 */
        /* 0x057686..0x0576CE (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0xC4u) != 2u) {                         /* 0x0576D2..0x0576D8 */
        uint32_t d3 = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x0576DC */
        r->d[3] = d3;
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x62u) == 0u) { /* 0x0576E0..0x0576EA */
            if (rd8(m, a4 + 0x118u) == 0u && rd32(m, a4 + 0x10u) <= 0x00002000u) { /* 0x0576EC..0x0576FA */
                push_long(m, r, 0x00057700u);               /* 0x0576FC */
                if (Gl_058778(m, r) < 0)
                    return -1;
            }
        }
        d3 = set_word(r->d[3], rd16(m, a4 + 0x46u));        /* 0x057700 */
        {
            int16_t w80 = (int16_t)rd16(m, a4 + 0x80u);     /* 0x057704 */
            if (w80 >= 0) {                                 /* 0x057708 */
                w80--;                                      /* 0x05770A */
                wr16(m, a4 + 0x80u, (uint16_t)w80);         /* 0x05770C */
                if (w80 >= 0)                               /* 0x057710 */
                    d3 = 2u;                                /* 0x057712 */
            }
        }
        r->d[3] = d3;
        r->d[5] = (uint32_t)rd8(m, a4 + 0xC4u);             /* 0x057714..0x057716 */
        r->d[6] = 9u;                                       /* 0x05771A */
        r->d[7] = 1u;                                       /* 0x05771C */
        r->a[0] = 0x000C22FEu;                              /* 0x05771E */
        push_long(m, r, 0x00057728u);                       /* 0x057724 */
        if (sGl_057B56(m, r) < 0)
            return -1;
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x2BAu));      /* 0x057728 */
    if (rd8(m, a4 + 0x118u) == 0u) {                        /* 0x05772C..0x057730 */
        r->a[0] = a4 + 0xC0u;                               /* 0x057732 */
        push_long(m, r, 0x0005773Cu);                       /* 0x057736 */
        if (Gl_0307F8(m, r) < 0)
            return -1;
        {
            uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;     /* 0x05773C..0x05773E */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w != 0u) {                                /* 0x057742 beq.b $57760 */
                if ((int16_t)rd16(m, a4 + 0x66u) > 0 && rd8(m, a4 + 0x122u) == 0u) /* 0x057744..0x05774E */
                    wr16(m, a4 + 0x66u, (uint16_t)(rd16(m, a4 + 0x66u) - d0w)); /* 0x057750 */
                if ((int16_t)rd16(m, a4 + 0x64u) < 0)       /* 0x057754..0x057758 */
                    wr16(m, a4 + 0x64u, 1u);                /* 0x05775A */
            }
        }
        {
            uint32_t d3 = set_word(r->d[3], rd16(m, a4 + 0x2BAu)); /* 0x057760 */
            int16_t w64 = (int16_t)rd16(m, a4 + 0x64u);     /* 0x057764 */
            if (w64 >= 0) {                                 /* 0x057768 */
                w64--;                                      /* 0x05776A */
                wr16(m, a4 + 0x64u, (uint16_t)w64);         /* 0x05776C */
                if (w64 >= 0)                               /* 0x057770 */
                    d3 = 2u;                                /* 0x057770 */
            }
            r->d[3] = d3;
        }
        {
            int16_t d5w = (int16_t)((int16_t)rd16(m, a4 + 0xB2u) >> 7); /* 0x057772..0x057776 */
            d5w = (int16_t)((d5w + 2) & 3);                 /* 0x057778..0x05777A */
            r->d[5] = set_word(r->d[5], (uint16_t)d5w);
        }
        r->d[7] = 1u;                                       /* 0x05777E */
        r->d[6] = 0x0000000Au;                              /* 0x057780 */
        r->a[0] = 0x000C230Au;                              /* 0x057782 */
        push_long(m, r, 0x0005778Cu);                       /* 0x057788 */
        if (sGl_057AAA(m, r) < 0)
            return -1;
    }

    if (rd8(m, a4 + 0x118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0xAEu) == 0u) { /* 0x05778C..0x05779C */
        r->d[5] = rd32(m, a4 + 0x08u);                      /* 0x05779E */
        r->d[6] = rd32(m, a4 + 0x0Cu) + 0x00001B00u;        /* 0x0577A2..0x0577A6 */
        {
            uint32_t d7 = rd32(m, a4 + 0x10u);              /* 0x0577AC */
            r->d[7] = set_word(d7, (uint16_t)d7 - 0x0100u); /* 0x0577B0 subi.w #$100,d7 */
        }
        r->d[2] = ((uint32_t)rd16(m, a4 + 0x66u) << 16) | 0x0004u; /* 0x0577B4..0x0577BA */
        r->d[3] = 4u;                                       /* 0x0577BE */
        r->a[0] = a4 + 0xC0u;                               /* 0x0577C2 */
        push_long(m, r, 0x000577CCu);                       /* 0x0577C6 */
        if (Gl_030446(m, r) < 0)
            return -1;
    }

    if (rd8(m, a4 + 0x6Au) == 0u) {                         /* 0x0577CC..0x0577D0 */
        uint32_t d2;
        uint16_t d6w;
        int16_t d7w;
        uint32_t a3;

        r->d[0] = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u); /* 0x0577D4, 0x0577F2 */
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x00001000u;        /* 0x0577D8..0x0577DC */
        d2 = rd32(m, a4 + 0x10u) + 0x00001400u;             /* 0x0577E2..0x0577E6 */
        r->d[2] = set_word(d2, (uint16_t)(((int32_t)d2 >> 8) + 0x0100)); /* 0x0577EC..0x0577EE */
        s_divs_w(&r->d[0], (int16_t)(uint16_t)r->d[2]);     /* 0x0577F6 */
        s_divs_w(&r->d[1], (int16_t)(uint16_t)r->d[2]);     /* 0x0577F8 */
        wr16(m, a4 + 0x13Cu, (uint16_t)r->d[0]);            /* 0x0577FA */
        wr16(m, a4 + 0x13Eu, (uint16_t)r->d[1]);            /* 0x0577FE */

        r->d[0] = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u); /* 0x057802, 0x057820 */
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x00001000u;        /* 0x057806..0x05780A */
        d2 = rd32(m, a4 + 0x10u) + 0x00001F00u;             /* 0x057810..0x057814 */
        r->d[2] = set_word(d2, (uint16_t)(((int32_t)d2 >> 8) + 0x0100)); /* 0x05781A..0x05781C */
        s_divs_w(&r->d[0], (int16_t)(uint16_t)r->d[2]);     /* 0x057824 */
        s_divs_w(&r->d[1], (int16_t)(uint16_t)r->d[2]);     /* 0x057826 */
        wr16(m, a4 + 0x140u, (uint16_t)r->d[0]);            /* 0x057828 */
        wr16(m, a4 + 0x142u, (uint16_t)r->d[1]);            /* 0x05782C */

        {
            int16_t s6 = (int16_t)(0x0100 - (int16_t)rd16(m, a4 + 0x44u)); /* 0x057830..0x057834 */
            d6w = (uint16_t)(((int32_t)s6 * 0x30) >> 8);    /* 0x057838..0x05783C */
        }
        wr8(m, a4 + 0x119u, ((rd16(m, a4 + 0xB0u) & 0x07F8u) == 0u) ? 0xFFu : 0x00u); /* 0x05783E..0x057846 */
        {
            uint16_t d0w = 0u;                              /* 0x05784A */
            if (rd8(m, a4 + 0x118u) == 0u)                  /* 0x05784C..0x057850 */
                d0w = rd16(m, a4 + 0x120u);                 /* 0x057852 */
            wr16(m, a4 + 0xB0u, (uint16_t)(rd16(m, a4 + 0xB0u) + d0w) & 0x07FFu); /* 0x057856..0x05785A */
            d0w += d0w;                                     /* 0x057860 */
            wr16(m, a4 + 0xB2u, (uint16_t)(rd16(m, a4 + 0xB2u) - d0w) & 0x07FFu); /* 0x057862..0x057866 */
        }

        d7w = 0;                                            /* 0x05786C */
        a3 = a4 + 0x160u;                                   /* 0x05786E */
        do {
            uint16_t d5w;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x057872 */
            d5w = (uint16_t)(((int16_t)rd16(m, a4 + 0xB0u) >> 4) & 0x007F); /* 0x057876..0x05787C */
            d5w = (uint16_t)((int16_t)d5w >> 4);            /* 0x057880 */
            d5w = (uint16_t)(d5w + ((d7w >> 4) & 0x0038));  /* 0x057882..0x05788A */
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, a3, d5w);                               /* 0x05788C */

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)rd16(m, a4 + 0xB0u) >> 4) + d7w) & 0x03FF)); /* 0x05788E..0x057896 */
            push_long(m, r, 0x000578A0u);                   /* 0x05789A */
            if (Gl_00A3F6(m, r) < 0)
                return -1;
            {
                int16_t y1 = (int16_t)((((int32_t)(int16_t)((int32_t)r->d[0] >> 6) * (int32_t)(int16_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x13Eu)); /* 0x0578A0..0x0578A8 */
                r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)rd16(m, a4 + 0xB0u) >> 4) + d7w) & 0x03FF)); /* 0x0578AC..0x0578B4 */
                r->d[1] = set_word(r->d[1], (uint16_t)y1);
            }
            push_long(m, r, 0x000578BEu);                   /* 0x0578B8 */
            if (Gl_00A454(m, r) < 0)
                return -1;
            {
                int16_t x1 = (int16_t)((((int32_t)(int16_t)((int32_t)r->d[0] >> 6) * (int32_t)(int16_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x13Cu)); /* 0x0578BE..0x0578C4 */
                r->d[0] = set_word(r->d[0], (uint16_t)x1);
            }
            r->d[2] = rd32(m, a4 + 0x10u) + 0x00001400u;    /* 0x0578C8..0x0578CC */
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u)); /* 0x0578D2 */
            r->a[0] = 0x000C1CE6u;                          /* 0x0578D6 */
            push_long(m, r, (uint32_t)d6w);                 /* 0x0578DC movem.l d6-d7/a3,-(a7) */
            push_long(m, r, (uint32_t)(int32_t)d7w);        /* note: keep exact stack bytes: high word of d6/d7 */
            push_long(m, r, a3);
            /* wait: fix movem.l order and exact register high words */
            r->a[7] += 12u;
            r->d[6] = set_word(r->d[6], d6w);
            r->d[7] = set_word(r->d[7], (uint16_t)d7w);
            r->a[3] = a3;
            push_long(m, r, r->a[3]);
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x000578E6u);                   /* 0x0578E0 */
            if (Gl_029A60(m, r) < 0)
                return -1;
            r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;      /* 0x0578E6 */
            r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
            r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
            d6w = (uint16_t)r->d[6];
            d7w = (int16_t)r->d[7];
            a3 = r->a[3];

            if (rd8(m, a4 + 0x62u) != 0u) {                 /* 0x0578EA..0x0578EE */
                /* 0x0578F2..0x057964 (no capture reaches it yet, not counted) */
                return -1;
            }

            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x057968 */
            d5w = (uint16_t)(((int16_t)rd16(m, a4 + 0xB2u) >> 4) & 0x007F); /* 0x05796C..0x057972 */
            d5w = (uint16_t)((int16_t)d5w >> 4);            /* 0x057976 */
            d5w = (uint16_t)(d5w + ((d7w >> 4) & 0x0038));  /* 0x057978..0x057980 */
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, a3 + 0x80u, d5w);                       /* 0x057982 */

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)rd16(m, a4 + 0xB2u) >> 4) + d7w) & 0x03FF)); /* 0x057986..0x05798E */
            push_long(m, r, 0x00057998u);                   /* 0x057992 */
            if (Gl_00A3F6(m, r) < 0)
                return -1;
            {
                int16_t y1 = (int16_t)((((int32_t)(int16_t)((int32_t)r->d[0] >> 6) * (int32_t)(int16_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x142u)); /* 0x057998..0x0579A0 */
                r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)rd16(m, a4 + 0xB2u) >> 4) + d7w) & 0x03FF)); /* 0x0579A4..0x0579AC */
                r->d[1] = set_word(r->d[1], (uint16_t)y1);
            }
            push_long(m, r, 0x000579B6u);                   /* 0x0579B0 */
            if (Gl_00A454(m, r) < 0)
                return -1;
            {
                int16_t x1 = (int16_t)((((int32_t)(int16_t)((int32_t)r->d[0] >> 6) * (int32_t)(int16_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x140u)); /* 0x0579B6..0x0579BC */
                r->d[0] = set_word(r->d[0], (uint16_t)x1);
            }
            r->d[2] = rd32(m, a4 + 0x10u) + 0x00001F00u;    /* 0x0579C0..0x0579C4 */
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u)); /* 0x0579CA */
            r->a[0] = 0x000C1E66u;                          /* 0x0579CE */
            r->d[6] = set_word(r->d[6], d6w);
            r->d[7] = set_word(r->d[7], (uint16_t)d7w);
            r->a[3] = a3;
            push_long(m, r, r->a[3]);                       /* 0x0579D4 movem.l d6-d7/a3,-(a7) */
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x000579DEu);                   /* 0x0579D8 */
            if (Gl_029A60(m, r) < 0)
                return -1;
            r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;      /* 0x0579DE */
            r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
            r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
            d6w = (uint16_t)r->d[6];
            d7w = (int16_t)r->d[7];
            a3 = r->a[3];

            if (rd8(m, a4 + 0x62u) != 0u) {                 /* 0x0579E2..0x0579E6 */
                /* 0x0579EA..0x057A62 (no capture reaches it yet, not counted) */
                return -1;
            }

            d7w = (int16_t)(d7w + 0x0080);                  /* 0x057A66 */
            a3 += 0x10u;                                    /* 0x057A6A */
            r->d[7] = set_word(r->d[7], (uint16_t)d7w);
            r->a[3] = a3;
        } while (d7w < 0x0400);                             /* 0x057A70..0x057A74 */
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));       /* 0x057A78 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x057A7C */
    r->d[5] = 0u;                                           /* 0x057A80 */
    r->d[7] = 1u;                                           /* 0x057A82 */
    r->d[6] = 0x0000000Bu;                                  /* 0x057A84 */
    r->a[0] = 0x000C1CD4u;                                  /* 0x057A86 */
    push_long(m, r, 0x00057A90u);                           /* 0x057A8C */
    if (sGl_057B56(m, r) < 0)
        return -1;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));       /* 0x057A90 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x057A94 */
    r->d[5] = 0u;                                           /* 0x057A98 */
    r->d[7] = 1u;                                           /* 0x057A9A */
    r->d[6] = 0x0000000Bu;                                  /* 0x057A9C */
    r->a[0] = 0x000C1CDAu;                                  /* 0x057A9E */
    push_long(m, r, 0x00057AA8u);                           /* 0x057AA4 */
    if (sGl_057B56(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                          /* 0x057AA8 rts */
    return 0;
}
