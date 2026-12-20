/* ROM 0x03F64E: Debug character/stage select menu task (looping until start/button exits to 0x03F880). */
#include "kk_auto.h"

/* ROM 0x001FC4: fill D1 bytes at A0 with zero words (D1 >> 1 words). */
static void sKk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0u;                                             /* 0x001FC4 clr.w d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)(d1 - 1u);                            /* 0x001FC8 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];
    do {
        wr16(m, a0, d0w);                                          /* 0x001FCA move.w d0,(a0)+ */
        a0 += 2u;
    } while (cnt-- != 0u);                                         /* 0x001FCC dbra d1,$1fca */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(d1, cnt);
    r->a[0] = a0;
}

/* ROM 0x001FC6: fill D1 bytes at A0 with word D0.w (D1 >> 1 words). */
static void sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)(d1 - 1u);                            /* 0x001FC8 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];
    do {
        wr16(m, a0, d0w);                                          /* 0x001FCA move.w d0,(a0)+ */
        a0 += 2u;
    } while (cnt-- != 0u);                                         /* 0x001FCC dbra d1,$1fca */
    r->d[1] = set_word(d1, cnt);
    r->a[0] = a0;
}

/* ROM 0x0025CA: mask D1 bytes (D1 >> 1 words) at A0 with 0xFE00. */
static void sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0xFE00u;                                        /* 0x0025CA move.w #$fe00,d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x0025CE lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)(d1 - 1u);                            /* 0x0025D0 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];
    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & d0w));                /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
    } while (cnt-- != 0u);                                         /* 0x0025D4 dbra d1,$25d2 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(d1, cnt);
    r->a[0] = a0;
}

/* ROM 0x00262A: clear tilemap/line/attribute layers 0..2 and text buffers. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0024D6 */
    push_long(m, r, 0x0000262Eu);
    r->a[0] = 0x00610000u; r->d[1] = 0x1000u;
    push_long(m, r, 0x000024E8u); sKk_001FC4(m, r); r->a[7] += 4u;
    r->a[0] = 0x0062A000u; r->d[1] = 0x0200u; r->d[0] = set_word(r->d[0], 0x3Fu);
    sKk_001FC6(m, r); r->a[7] += 4u;

    /* 0x0024FE */
    push_long(m, r, 0x00002632u);
    r->a[0] = 0x00611000u; r->d[1] = 0x1000u;
    push_long(m, r, 0x00002510u); sKk_001FC4(m, r); r->a[7] += 4u;
    r->a[0] = 0x0062A200u; r->d[1] = 0x0200u; r->d[0] = set_word(r->d[0], 0x3Fu);
    sKk_001FC6(m, r); r->a[7] += 4u;

    /* 0x002526 */
    push_long(m, r, 0x00002636u);
    r->a[0] = 0x00612000u; r->d[1] = 0x1000u;
    push_long(m, r, 0x00002538u); sKk_001FC4(m, r); r->a[7] += 4u;
    r->a[0] = 0x0062A400u; r->d[1] = 0x0200u; r->d[0] = set_word(r->d[0], 0x3Fu);
    push_long(m, r, 0x0000254Eu); sKk_001FC6(m, r); r->a[7] += 4u;
    r->a[0] = 0x00624400u; r->d[1] = 0x0200u;
    push_long(m, r, 0x0000255Eu); sKk_0025CA(m, r); r->a[7] += 4u;
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);
    r->d[0] = set_word(r->d[0], 0x80u); r->d[1] = 0x01C0u;
    sKk_001FC6(m, r); r->a[7] += 4u;

    /* 0x002578 */
    push_long(m, r, 0x0000263Au);
    if (Kk_002578(m, r) < 0) {
        return -1;
    }

    /* 0x0025DA */
    push_long(m, r, 0x0000263Eu);
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x00263E -> 0x00265C rts */
    return 0;
}

/* ROM 0x0022B2: write null-terminated inline string at caller PC downward into -(A0) with attribute high byte in D6.w. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r, uint32_t str_addr)
{
    uint32_t a1 = str_addr;                                        /* 0x0022B2 movea.l (a7),a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint8_t ch;

    for (;;) {
        ch = rd8(m, a1++);                                         /* 0x0022B4 move.b (a1)+,d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C6 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = d6;
    /* caller return address aligned to even by 0x0022BE..0x0022C4, popped by 0x0022C8 rts */
    r->a[7] += 4u;
}

/* ROM 0x002362: write low byte of D0 as 2 uppercase hex digits downward into -(A0) with attribute high byte in D6.w. */
static void sKk_002362(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint32_t d4 = r->d[0];
    uint16_t d4w = (uint16_t)((d4 << 8) | ((d4 >> 8) & 0xFFu));    /* 0x00236A..0x00236C */
    uint16_t d5w = 1u;                                             /* 0x002366 move.w #$1,d5 */

    wr32(m, sp - 4u, r->d[5]);                                     /* 0x002362 movem.l d4-d5,-(a7) */
    wr32(m, sp - 8u, r->d[4]);

    do {
        uint8_t nib;
        d4w = (uint16_t)((d4w << 4) | (d4w >> 12));                /* 0x00237A rol.w #$4,d4 */
        nib = (uint8_t)(d4w & 0x0Fu);                              /* 0x00237C..0x00237E */
        nib = (uint8_t)(nib + 0x30u);                              /* 0x002382 addi.b #$30,d6 */
        if (nib >= 0x3Au) {                                        /* 0x002386..0x00238A */
            nib = (uint8_t)(nib + 7u);                             /* 0x00238C addq.b #$7,d6 */
        }
        d6 = (d6 & 0xFFFFFF00u) | nib;
        a0 -= 2u;                                                  /* 0x00238E move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    } while (d5w-- != 0u);                                         /* 0x002390 dbra d5,$237a */

    r->a[0] = a0;
    r->d[6] = d6;
    r->a[7] = sp + 4u;                                             /* restore d4-d5 and rts */
}

int Kk_03F64E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d6b, d7b;
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x03F64Eu: goto L_03F64E;
    case 0x03F66Au: goto L_03F66A;
    case 0x03F694u: goto L_03F694;
    case 0x03F870u: goto L_03F870;
    default: return -1;
    }

L_03F64E:
    push_long(m, r, 0x0003F652u);                                  /* 0x03F64E jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003F656u);                                  /* 0x03F652 jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003F65Au);                                  /* 0x03F656 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003F65Eu);                                  /* 0x03F65A jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x03F65E sf.b -$7ea0(a5) */
    push_word(m, r, 1u);                                           /* 0x03F662 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F66Au);                                  /* 0x03F666 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_03F66A:
    r->a[7] += 2u;                                                 /* 0x03F66A addq.l #$2,a7 */
    push_long(m, r, 0x0003F672u);                                  /* 0x03F66C jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 9u);                                           /* 0x03F672 move.w #$9,-(a7) */
    push_long(m, r, 0x0003F67Au);                                  /* 0x03F676 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03F67A addq.l #$2,a7 */
    push_word(m, r, 5u);                                           /* 0x03F67C move.w #$5,-(a7) */
    push_long(m, r, 0x0003F684u);                                  /* 0x03F680 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03F684 addq.l #$2,a7 */
    push_long(m, r, 0x0003F68Cu);                                  /* 0x03F686 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x03F68C move.w #$1,-(a7) */
    push_long(m, r, 0x0003F694u);                                  /* 0x03F690 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_03F694:
    r->a[7] += 2u;                                                 /* 0x03F694 addq.l #$2,a7 */
    push_long(m, r, 0x00042A32u);                                  /* 0x03F696 move.l #$42a32,-(a7) */
    push_word(m, r, 0x14u);                                        /* 0x03F69C move.w #$14,-(a7) */
    push_long(m, r, 0x0003F6A4u);                                  /* 0x03F6A0 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03F6A4 addq.l #$6,a7 */
    push_long(m, r, 0x00042AA0u);                                  /* 0x03F6A6 move.l #$42aa0,-(a7) */
    push_word(m, r, 0x15u);                                        /* 0x03F6AC move.w #$15,-(a7) */
    push_long(m, r, 0x0003F6B4u);                                  /* 0x03F6B0 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03F6B4 addq.l #$6,a7 */
    push_long(m, r, 0x0003F8E8u);                                  /* 0x03F6B6 move.l #$3f8e8,-(a7) */
    push_word(m, r, 3u);                                           /* 0x03F6BC move.w #$3,-(a7) */
    push_long(m, r, 0x0003F6C4u);                                  /* 0x03F6C0 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03F6C4 addq.l #$6,a7 */
    if (rd8(m, a5 + 0x455Au) == 0u) {                              /* 0x03F6C6..0x03F6CA */
        wr8(m, a5 + 0x455Au, 1u);                                  /* 0x03F6CC move.b #$1,$455a(a5) */
    }
    if (rd8(m, a5 + 0x455Bu) == 0u) {                              /* 0x03F6D2..0x03F6D6 */
        wr8(m, a5 + 0x455Bu, 1u);                                  /* 0x03F6D8 move.b #$1,$455b(a5) */
    }
    wr8(m, a5 + 0x455Cu, 0xFFu);                                   /* 0x03F6DE st.b $455c(a5) */
    wr8(m, a5 + 0x455Du, 0xFFu);                                   /* 0x03F6E2 st.b $455d(a5) */
    goto L_03F6E6;

L_03F870:
    r->a[7] += 2u;                                                 /* 0x03F870 addq.l #$2,a7 */
    push_word(m, r, 0x0Au);                                        /* 0x03F872 move.w #$a,-(a7) */
    push_long(m, r, 0x0003F87Au);                                  /* 0x03F876 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03F87A addq.l #$2,a7 */

L_03F6E6:
    d6b = (uint8_t)(rd8(m, a5 + 0x138Au) & (uint8_t)~rd8(m, a5 + 0x138Bu)); /* 0x03F6E6..0x03F6F0 */
    d7b = (uint8_t)(rd8(m, a5 + 0x138Cu) & (uint8_t)~rd8(m, a5 + 0x138Du)); /* 0x03F6F2..0x03F6FC */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6b;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;

    d0w = rd16(m, a5 + 0x454Cu);                                   /* 0x03F6FE move.w $454c(a5),d0 */
    d1w = d0w;                                                     /* 0x03F702 move.w d0,d1 */
    if ((d6b & 0x01u) != 0u) {                                     /* 0x03F704..0x03F70E */
        d0w = (uint16_t)(d0w - 1u);
        if ((int16_t)d0w < 0) {
            d0w = 0x000Bu;
        }
    }
    if ((d6b & 0x02u) != 0u) {                                     /* 0x03F710..0x03F71E */
        d0w = (uint16_t)(d0w + 1u);
        if (d0w >= 0x000Cu) {
            d0w = 0u;
        }
    }
    wr16(m, a5 + 0x454Cu, d0w);                                    /* 0x03F720 move.w d0,$454c(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w != d1w) {                                              /* 0x03F724..0x03F726 */
        push_long(m, r, 0x00042A32u);                              /* 0x03F728 */
        push_word(m, r, 0x14u);                                    /* 0x03F72E */
        push_long(m, r, 0x0003F736u);                              /* 0x03F732 jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x03F736 addq.l #$6,a7 */
    }

    d0w = rd16(m, a5 + 0x454Eu);                                   /* 0x03F738 move.w $454e(a5),d0 */
    d1w = d0w;                                                     /* 0x03F73C move.w d0,d1 */
    if ((d7b & 0x01u) != 0u) {                                     /* 0x03F73E..0x03F748 */
        d0w = (uint16_t)(d0w - 1u);
        if ((int16_t)d0w < 0) {
            d0w = 0x000Bu;
        }
    }
    if ((d7b & 0x02u) != 0u) {                                     /* 0x03F74A..0x03F758 */
        d0w = (uint16_t)(d0w + 1u);
        if (d0w >= 0x000Cu) {
            d0w = 0u;
        }
    }
    wr16(m, a5 + 0x454Eu, d0w);                                    /* 0x03F75A move.w d0,$454e(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w != d1w) {                                              /* 0x03F75E..0x03F760 */
        push_long(m, r, 0x00042AA0u);                              /* 0x03F762 */
        push_word(m, r, 0x15u);                                    /* 0x03F768 */
        push_long(m, r, 0x0003F770u);                              /* 0x03F76C jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x03F770 addq.l #$6,a7 */
    }

    if ((d6b & 0x40u) != 0u) {                                     /* 0x03F772..0x03F778 */
        wr8(m, a5 + 0x455Au, (uint8_t)(0u - rd8(m, a5 + 0x455Au)));
    }
    if ((d7b & 0x40u) != 0u) {                                     /* 0x03F77C..0x03F782 */
        wr8(m, a5 + 0x455Bu, (uint8_t)(0u - rd8(m, a5 + 0x455Bu)));
    }
    if ((d6b & 0x0Cu) != 0u) {                                     /* 0x03F786..0x03F78E */
        wr8(m, a5 + 0x4558u, (uint8_t)~rd8(m, a5 + 0x4558u));
    }
    if ((d7b & 0x0Cu) != 0u) {                                     /* 0x03F792..0x03F79A */
        wr8(m, a5 + 0x4559u, (uint8_t)~rd8(m, a5 + 0x4559u));
    }

    d0w = rd16(m, a5 + 0x45ACu);                                   /* 0x03F79E move.w $45ac(a5),d0 */
    if ((d7b & 0x80u) != 0u) {                                     /* 0x03F7A2..0x03F7AC */
        d0w = (uint16_t)(d0w - 1u);
        if ((int16_t)d0w < 0) {
            d0w = 0x000Bu;
        }
    }
    if ((d6b & 0x80u) != 0u) {                                     /* 0x03F7AE..0x03F7BC */
        d0w = (uint16_t)(d0w + 1u);
        if (d0w >= 0x000Cu) {
            d0w = 0u;
        }
    }
    wr16(m, a5 + 0x45ACu, d0w);                                    /* 0x03F7BE move.w d0,$45ac(a5) */

    if ((d6b & 0x30u) != 0u || (d7b & 0x30u) != 0u) {              /* 0x03F7C2..0x03F7D2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((d7b & 0x30u) ? (d7b & 0x30u) : (d6b & 0x30u));
        r->pc = 0x03F880u;
        return 0;
    }
    {
        uint8_t e1 = (uint8_t)(rd8(m, a5 + 0x138Eu) & (uint8_t)~rd8(m, a5 + 0x138Fu) & 0x07u); /* 0x03F7D6..0x03F7E2 */
        if (e1 != 0u) {                                            /* 0x03F7E6 bne.w $3f880 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | e1;
            r->pc = 0x03F880u;
            return 0;
        }
        uint8_t e2 = (uint8_t)(rd8(m, a5 + 0x1390u) & (uint8_t)~rd8(m, a5 + 0x1391u) & 0x07u); /* 0x03F7EA..0x03F7F6 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | e2;
        if (e2 != 0u) {                                            /* 0x03F7FA bne.w $3f880 */
            r->pc = 0x03F880u;
            return 0;
        }
    }

    r->a[0] = 0x0061CAB0u;                                         /* 0x03F7FE lea.l $61cab0.l,a0 */
    if ((int8_t)rd8(m, a5 + 0x4558u) >= 0) {                       /* 0x03F804..0x03F808 */
        r->d[6] = set_word(r->d[6], 0x8900u);                      /* 0x03F80A move.w #$8900,d6 */
        push_long(m, r, 0x0003F812u);                              /* 0x03F80E jsr $22b2.w */
        sKk_0022B2(m, r, 0x0003F812u);                             /* "1P " */
    } else {
        r->d[6] = set_word(r->d[6], 0x8500u);                      /* 0x03F818 move.w #$8500,d6 */
        push_long(m, r, 0x0003F820u);                              /* 0x03F81C jsr $22b2.w */
        sKk_0022B2(m, r, 0x0003F820u);                             /* "COM" */
    }

    r->a[0] = 0x0061CAA6u;                                         /* 0x03F824 lea.l $61caa6.l,a0 */
    if ((int8_t)rd8(m, a5 + 0x4559u) >= 0) {                       /* 0x03F82A..0x03F82E */
        r->d[6] = set_word(r->d[6], 0x8900u);                      /* 0x03F830 move.w #$8900,d6 */
        push_long(m, r, 0x0003F838u);                              /* 0x03F834 jsr $22b2.w */
        sKk_0022B2(m, r, 0x0003F838u);                             /* " 2P" */
    } else {
        r->d[6] = set_word(r->d[6], 0x8500u);                      /* 0x03F83E move.w #$8500,d6 */
        push_long(m, r, 0x0003F846u);                              /* 0x03F842 jsr $22b2.w */
        sKk_0022B2(m, r, 0x0003F846u);                             /* "COM" */
    }

    r->d[6] = set_word(r->d[6], 0x8300u);                          /* 0x03F84A move.w #$8300,d6 */
    r->a[0] = 0x0061C92Eu;                                         /* 0x03F84E lea.l $61c92e.l,a0 */
    push_long(m, r, 0x0003F858u);                                  /* 0x03F854 jsr $22b2.w */
    sKk_0022B2(m, r, 0x0003F858u);                                 /* "MAP " */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x45ADu);      /* 0x03F85E move.b $45ad(a5),d0 */
    push_long(m, r, 0x0003F868u);                                  /* 0x03F862 jsr $2362.l */
    sKk_002362(m, r);

    push_word(m, r, 1u);                                           /* 0x03F868 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F870u);                                  /* 0x03F86C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
