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
static int sKk_002362(const f3mem_t *m, f3regs_t *r)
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
    return 0;
}

int Kk_03F64E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003F64Eu: goto L_03F64E;
    case 0x0003F66Au: goto L_03F66A;
    case 0x0003F694u: goto L_03F694;
    case 0x0003F870u: goto L_03F870;
    case 0x0003F880u: goto L_03F880;
    case 0x0003F8E4u: goto L_03F8E4;
    default: return -1;
    }

L_03F64E:
    push_long(m, r, 0x0003F652u); if (Kk_0026BA(m, r) < 0) return -1;   /* 0x03F64E jsr $26ba.w */
    push_long(m, r, 0x0003F656u); if (sKk_00262A(m, r) < 0) return -1;  /* 0x03F652 jsr $262a.w */
    push_long(m, r, 0x0003F65Au); if (Kk_00268E(m, r) < 0) return -1;   /* 0x03F656 jsr $268e.w */
    push_long(m, r, 0x0003F65Eu); if (Kk_0003D2(m, r) < 0) return -1;   /* 0x03F65A jsr $3d2.w */
    wr8(m, r->a[5] - 0x7EA0u, 0u);                                      /* 0x03F65E sf -$7ea0(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x03F662 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F66Au); r->pc = 0x00000A86u; return 0;        /* 0x03F666 jsr $a86.w */
L_03F66A:
    r->a[7] += 2u;                                                      /* 0x03F66A addq.l #2,a7 */
    push_long(m, r, 0x0003F672u); if (Kk_00276A(m, r) < 0) return -1;   /* 0x03F66C jsr $276a.l */
    push_word(m, r, 0x0009u);                                           /* 0x03F672 move.w #$9,-(a7) */
    push_long(m, r, 0x0003F67Au); if (Kk_000CD2(m, r) < 0) return -1;   /* 0x03F676 jsr $cd2.w */
    r->a[7] += 2u;                                                      /* 0x03F67A addq.l #2,a7 */
    push_word(m, r, 0x0005u);                                           /* 0x03F67C move.w #$5,-(a7) */
    push_long(m, r, 0x0003F684u); if (Kk_000CD2(m, r) < 0) return -1;   /* 0x03F680 jsr $cd2.w */
    r->a[7] += 2u;                                                      /* 0x03F684 addq.l #2,a7 */
    push_long(m, r, 0x0003F68Cu); if (Kk_0055B2(m, r) < 0) return -1;   /* 0x03F686 jsr $55b2.l */
    push_word(m, r, 0x0001u);                                           /* 0x03F68C move.w #$1,-(a7) */
    push_long(m, r, 0x0003F694u); r->pc = 0x00000A86u; return 0;        /* 0x03F690 jsr $a86.w */
L_03F694:
    r->a[7] += 2u;                                                      /* 0x03F694 addq.l #2,a7 */
    push_long(m, r, 0x00042A32u);                                       /* 0x03F696 move.l #$42a32,-(a7) */
    push_word(m, r, 0x0014u);                                           /* 0x03F69C move.w #$14,-(a7) */
    push_long(m, r, 0x0003F6A4u); if (Kk_000C4C(m, r) < 0) return -1;   /* 0x03F6A0 jsr $c4c.w */
    r->a[7] += 6u;                                                      /* 0x03F6A4 addq.l #6,a7 */
    push_long(m, r, 0x00042AA0u);                                       /* 0x03F6A6 move.l #$42aa0,-(a7) */
    push_word(m, r, 0x0015u);                                           /* 0x03F6AC move.w #$15,-(a7) */
    push_long(m, r, 0x0003F6B4u); if (Kk_000C4C(m, r) < 0) return -1;   /* 0x03F6B0 jsr $c4c.w */
    r->a[7] += 6u;                                                      /* 0x03F6B4 addq.l #6,a7 */
    push_long(m, r, 0x0003F8E8u);                                       /* 0x03F6B6 move.l #$3f8e8,-(a7) */
    push_word(m, r, 0x0003u);                                           /* 0x03F6BC move.w #$3,-(a7) */
    push_long(m, r, 0x0003F6C4u); if (Kk_000C4C(m, r) < 0) return -1;   /* 0x03F6C0 jsr $c4c.w */
    r->a[7] += 6u;                                                      /* 0x03F6C4 addq.l #6,a7 */
    if (rd8(m, r->a[5] + 0x455Au) != 0u) goto L_03F6D2;                 /* 0x03F6C6 tst.b $455a(a5); 0x03F6CA bne $3f6d2 */
    wr8(m, r->a[5] + 0x455Au, 0x01u);                                   /* 0x03F6CC move.b #$1,$455a(a5) */
L_03F6D2:
    if (rd8(m, r->a[5] + 0x455Bu) != 0u) goto L_03F6DE;                 /* 0x03F6D2 tst.b $455b(a5); 0x03F6D6 bne $3f6de */
    wr8(m, r->a[5] + 0x455Bu, 0x01u);                                   /* 0x03F6D8 move.b #$1,$455b(a5) */
L_03F6DE:
    wr8(m, r->a[5] + 0x455Cu, 0xFFu);                                   /* 0x03F6DE st $455c(a5) */
    wr8(m, r->a[5] + 0x455Du, 0xFFu);                                   /* 0x03F6E2 st $455d(a5) */
L_03F6E6:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x138Au);      /* 0x03F6E6 move.b $138a(a5),d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[6]);   /* 0x03F6EA not.b d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] | rd8(m, r->a[5] + 0x138Bu)); /* 0x03F6EC or.b $138b(a5),d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[6]);   /* 0x03F6F0 not.b d6 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x138Cu);      /* 0x03F6F2 move.b $138c(a5),d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[7]);   /* 0x03F6F6 not.b d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[7] | rd8(m, r->a[5] + 0x138Du)); /* 0x03F6F8 or.b $138d(a5),d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[7]);   /* 0x03F6FC not.b d7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu));            /* 0x03F6FE move.w $454c(a5),d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03F702 move.w d0,d1 */
    if ((r->d[6] & 0x00000001u) == 0u) goto L_03F710;                   /* 0x03F704 btst #0,d6; 0x03F708 beq $3f710 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03F70A subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_03F710;                 /* 0x03F70C bpl $3f710 */
    r->d[0] = 0x0000000Bu;                                              /* 0x03F70E moveq #$b,d0 */
L_03F710:
    if ((r->d[6] & 0x00000002u) == 0u) goto L_03F720;                   /* 0x03F710 btst #1,d6; 0x03F714 beq $3f720 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03F716 addq.w #1,d0 */
    if ((uint16_t)r->d[0] < 0x000Cu) goto L_03F720;                     /* 0x03F718 cmpi.w #$c,d0; 0x03F71C bcs $3f720 */
    r->d[0] = 0u;                                                       /* 0x03F71E moveq #$0,d0 */
L_03F720:
    wr16(m, r->a[5] + 0x454Cu, (uint16_t)r->d[0]);                      /* 0x03F720 move.w d0,$454c(a5) */
    if ((uint16_t)r->d[1] == (uint16_t)r->d[0]) goto L_03F738;          /* 0x03F724 cmp.w d0,d1; 0x03F726 beq $3f738 */
    push_long(m, r, 0x00042A32u);                                       /* 0x03F728 move.l #$42a32,-(a7) */
    push_word(m, r, 0x0014u);                                           /* 0x03F72E move.w #$14,-(a7) */
    push_long(m, r, 0x0003F736u); if (Kk_000C4C(m, r) < 0) return -1;   /* 0x03F732 jsr $c4c.w */
    r->a[7] += 6u;                                                      /* 0x03F736 addq.l #6,a7 */
L_03F738:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Eu));            /* 0x03F738 move.w $454e(a5),d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03F73C move.w d0,d1 */
    if ((r->d[7] & 0x00000001u) == 0u) goto L_03F74A;                   /* 0x03F73E btst #0,d7; 0x03F742 beq $3f74a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03F744 subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_03F74A;                 /* 0x03F746 bpl $3f74a */
    r->d[0] = 0x0000000Bu;                                              /* 0x03F748 moveq #$b,d0 */
L_03F74A:
    if ((r->d[7] & 0x00000002u) == 0u) goto L_03F75A;                   /* 0x03F74A btst #1,d7; 0x03F74E beq $3f75a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03F750 addq.w #1,d0 */
    if ((uint16_t)r->d[0] < 0x000Cu) goto L_03F75A;                     /* 0x03F752 cmpi.w #$c,d0; 0x03F756 bcs $3f75a */
    r->d[0] = 0u;                                                       /* 0x03F758 moveq #$0,d0 */
L_03F75A:
    wr16(m, r->a[5] + 0x454Eu, (uint16_t)r->d[0]);                      /* 0x03F75A move.w d0,$454e(a5) */
    if ((uint16_t)r->d[1] == (uint16_t)r->d[0]) goto L_03F772;          /* 0x03F75E cmp.w d0,d1; 0x03F760 beq $3f772 */
    push_long(m, r, 0x00042AA0u);                                       /* 0x03F762 move.l #$42aa0,-(a7) */
    push_word(m, r, 0x0015u);                                           /* 0x03F768 move.w #$15,-(a7) */
    push_long(m, r, 0x0003F770u); if (Kk_000C4C(m, r) < 0) return -1;   /* 0x03F76C jsr $c4c.w */
    r->a[7] += 6u;                                                      /* 0x03F770 addq.l #6,a7 */
L_03F772:
    if ((r->d[6] & 0x00000040u) == 0u) goto L_03F77C;                   /* 0x03F772 btst #6,d6; 0x03F776 beq $3f77c */
    wr8(m, r->a[5] + 0x455Au, (uint8_t)(0u - rd8(m, r->a[5] + 0x455Au))); /* 0x03F778 neg.b $455a(a5) */
L_03F77C:
    if ((r->d[7] & 0x00000040u) == 0u) goto L_03F786;                   /* 0x03F77C btst #6,d7; 0x03F780 beq $3f786 */
    wr8(m, r->a[5] + 0x455Bu, (uint8_t)(0u - rd8(m, r->a[5] + 0x455Bu))); /* 0x03F782 neg.b $455b(a5) */
L_03F786:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[6];               /* 0x03F786 move.b d6,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Cu); /* 0x03F788 andi.b #$c,d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_03F792;                          /* 0x03F78C beq $3f792 */
    wr8(m, r->a[5] + 0x4558u, (uint8_t)(~rd8(m, r->a[5] + 0x4558u)));   /* 0x03F78E not.b $4558(a5) */
L_03F792:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x03F792 move.b d7,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Cu); /* 0x03F794 andi.b #$c,d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_03F79E;                          /* 0x03F798 beq $3f79e */
    wr8(m, r->a[5] + 0x4559u, (uint8_t)(~rd8(m, r->a[5] + 0x4559u)));   /* 0x03F79A not.b $4559(a5) */
L_03F79E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x45ACu));            /* 0x03F79E move.w $45ac(a5),d0 */
    if ((r->d[7] & 0x00000080u) == 0u) goto L_03F7AE;                   /* 0x03F7A2 btst #7,d7; 0x03F7A6 beq $3f7ae */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03F7A8 subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_03F7AE;                 /* 0x03F7AA bpl $3f7ae */
    r->d[0] = 0x0000000Bu;                                              /* 0x03F7AC moveq #$b,d0 */
L_03F7AE:
    if ((r->d[6] & 0x00000080u) == 0u) goto L_03F7BE;                   /* 0x03F7AE btst #7,d6; 0x03F7B2 beq $3f7be */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03F7B4 addq.w #1,d0 */
    if ((uint16_t)r->d[0] < 0x000Cu) goto L_03F7BE;                     /* 0x03F7B6 cmpi.w #$c,d0; 0x03F7BA bcs $3f7be */
    r->d[0] = 0u;                                                       /* 0x03F7BC moveq #$0,d0 */
L_03F7BE:
    wr16(m, r->a[5] + 0x45ACu, (uint16_t)r->d[0]);                      /* 0x03F7BE move.w d0,$45ac(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[6];               /* 0x03F7C2 move.b d6,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x30u); /* 0x03F7C4 andi.b #$30,d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x0003F880u; return 0; }               /* 0x03F7C8 bne $3f880 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x03F7CC move.b d7,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x30u); /* 0x03F7CE andi.b #$30,d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x0003F880u; return 0; }               /* 0x03F7D2 bne $3f880 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x138Eu);      /* 0x03F7D6 move.b $138e(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[0]);   /* 0x03F7DA not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | rd8(m, r->a[5] + 0x138Fu)); /* 0x03F7DC or.b $138f(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[0]);   /* 0x03F7E0 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x07u); /* 0x03F7E2 andi.b #$7,d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x0003F880u; return 0; }               /* 0x03F7E6 bne $3f880 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x1390u);      /* 0x03F7EA move.b $1390(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[0]);   /* 0x03F7EE not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | rd8(m, r->a[5] + 0x1391u)); /* 0x03F7F0 or.b $1391(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[0]);   /* 0x03F7F4 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x07u); /* 0x03F7F6 andi.b #$7,d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x0003F880u; return 0; }               /* 0x03F7FA bne $3f880 */
    r->a[0] = 0x0061CAB0u;                                              /* 0x03F7FE lea $61cab0.l,a0 */
    if ((int8_t)rd8(m, r->a[5] + 0x4558u) < 0) goto L_03F818;           /* 0x03F804 tst.b $4558(a5); 0x03F808 bmi $3f818 */
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x03F80A move.w #$8900,d6 */
    push_long(m, r, 0x0003F812u); sKk_0022B2(m, r, 0x0003F812u);        /* 0x03F80E jsr $22b2.w */
    /* DATA 0x03F812-0x03F815: inline string '1P ' read by the call above */
    goto L_03F824;                                                      /* 0x03F816 bra $3f824 */
L_03F818:
    r->d[6] = set_word(r->d[6], 0x8500u);                               /* 0x03F818 move.w #$8500,d6 */
    push_long(m, r, 0x0003F820u); sKk_0022B2(m, r, 0x0003F820u);        /* 0x03F81C jsr $22b2.w */
    /* DATA 0x03F820-0x03F823: inline string 'COM' read by the call above */
L_03F824:
    r->a[0] = 0x0061CAA6u;                                              /* 0x03F824 lea $61caa6.l,a0 */
    if ((int8_t)rd8(m, r->a[5] + 0x4559u) < 0) goto L_03F83E;           /* 0x03F82A tst.b $4559(a5); 0x03F82E bmi $3f83e */
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x03F830 move.w #$8900,d6 */
    push_long(m, r, 0x0003F838u); sKk_0022B2(m, r, 0x0003F838u);        /* 0x03F834 jsr $22b2.w */
    /* DATA 0x03F838-0x03F83B: inline string ' 2P' read by the call above */
    goto L_03F84A;                                                      /* 0x03F83C bra $3f84a */
L_03F83E:
    r->d[6] = set_word(r->d[6], 0x8500u);                               /* 0x03F83E move.w #$8500,d6 */
    push_long(m, r, 0x0003F846u); sKk_0022B2(m, r, 0x0003F846u);        /* 0x03F842 jsr $22b2.w */
    /* DATA 0x03F846-0x03F849: inline string 'COM' read by the call above */
L_03F84A:
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x03F84A move.w #$8300,d6 */
    r->a[0] = 0x0061C92Eu;                                              /* 0x03F84E lea $61c92e.l,a0 */
    push_long(m, r, 0x0003F858u); sKk_0022B2(m, r, 0x0003F858u);        /* 0x03F854 jsr $22b2.w */
    /* DATA 0x03F858-0x03F85D: inline string 'MAP ' read by the call above */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x45ADu);      /* 0x03F85E move.b $45ad(a5),d0 */
    push_long(m, r, 0x0003F868u); if (sKk_002362(m, r) < 0) return -1;  /* 0x03F862 jsr $2362.l */
    push_word(m, r, 0x0001u);                                           /* 0x03F868 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F870u); r->pc = 0x00000A86u; return 0;        /* 0x03F86C jsr $a86.w */
L_03F870:
    r->a[7] += 2u;                                                      /* 0x03F870 addq.l #2,a7 */
    push_word(m, r, 0x000Au);                                           /* 0x03F872 move.w #$a,-(a7) */
    push_long(m, r, 0x0003F87Au);   /* 0x03F876 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x03F87A addq.l #2,a7 */
    goto L_03F6E6;                                                      /* 0x03F87C bra $3f6e6 */
L_03F880:
    r->a[2] = r->a[5] + 0x31CCu;                                                 /* 0x03F880 */
    r->a[3] = r->a[5] + 0x33CCu;                                                 /* 0x03F884 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Cu));                     /* 0x03F888 */
    wr8(m, r->a[2] + 0xE8u, rd8(m, rd32(m, 0x0003F1ACu + 4u * (uint32_t)(int16_t)r->d[0]) + 1u)); /* 0x03F88C */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x454Eu));                     /* 0x03F896 */
    wr8(m, r->a[3] + 0xE8u, rd8(m, rd32(m, 0x0003F1ACu + 4u * (uint32_t)(int16_t)r->d[0]) + 1u)); /* 0x03F89A */
    wr8(m, r->a[2] + 0xE9u, (rd8(m, r->a[5] + 0x4558u) & 0x80u) ? 0xFFu : 0u); /* 0x03F8A8 */ /* 0x03F8A4 */
    wr8(m, r->a[3] + 0xE9u, (rd8(m, r->a[5] + 0x4559u) & 0x80u) ? 0xFFu : 0u); /* 0x03F8B0 */ /* 0x03F8AC */
    r->d[0] = set_word(r->d[0], rd8(m, r->a[5] + 0x455Au) >> 7); /* 0x03F8B8..0x03F8BA */ /* 0x03F8B4 */
    wr16(m, r->a[2] + 0xF0u, (uint16_t)r->d[0]);                                 /* 0x03F8BE */
    r->d[0] = set_word(r->d[0], rd8(m, r->a[5] + 0x455Bu) >> 7); /* 0x03F8C6..0x03F8C8 */ /* 0x03F8C2 */
    wr16(m, r->a[3] + 0xF0u, (uint16_t)r->d[0]);                                 /* 0x03F8CC */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xF1u));                       /* 0x03F8D0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0xE8u);                 /* 0x03F8D4 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0xF1u));                       /* 0x03F8D8 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xE8u);                 /* 0x03F8DC */
    push_long(m, r, 0x0003F8E4u);  /* 0x03F8E0 jsr palette task */
    r->pc = 0x0004353Cu;
    return 0;
L_03F8E4:
    r->pc = 0x0003FF26u;           /* 0x03F8E4 bra.w */
    return 0;
}
