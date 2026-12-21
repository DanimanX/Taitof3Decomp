/* ROM 0x0096E2: sprite ("OBJ") viewer of the test mode: clear the screen, draw a grid of D1-wide
 * sprites from code D0 / colour D4 plus the text readouts, then loop once per frame (yield via
 * 0x000A86) changing code/width/colour with the pad, until the exit button jumps to 0x0095C8. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline null-terminated string after the return address as words to -(A0) with D6 high byte, return past it (even). */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */

    for (;;) {
        uint8_t b = rd8(m, a1++);                                  /* 0x0022B4 move.b (a1)+, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | b;
        if (b == 0u)                                               /* 0x0022B6 beq.b $22bc */
            break;
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C4 align return addr */
    wr32(m, r->a[7], a1);
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

static uint32_t swap32(uint32_t v)
{
    return (v >> 16) | (v << 16);
}

/* ROM 0x009896: print the CODE (8 digits), COLOR and WIDTH hex readouts. */
static int sKk_009896(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x009896 move.l d0, -(a7) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8100u;                   /* 0x009898 move.w #$8100, d6 */
    r->a[0] = 0x0061CEC4u;                                         /* 0x00989C lea.l $61cec4.l, a0 */
    r->d[0] = swap32(r->d[0]);                                     /* 0x0098A2 swap d0 */
    push_long(m, r, 0x000098A8u);                                  /* 0x0098A4 jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->d[0] = swap32(r->d[0]);                                     /* 0x0098A8 swap d0 */
    push_long(m, r, 0x000098AEu);                                  /* 0x0098AA jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->a[0] = 0x0061CEC8u;                                         /* 0x0098AE lea.l $61cec8.l, a0 */
    push_long(m, r, 0x000098B8u);                                  /* 0x0098B4 jsr $22b2.w ("CODE:") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061CEB2u;                                         /* 0x0098BE lea.l $61ceb2.l, a0 */
    push_long(m, r, 0x000098C8u);                                  /* 0x0098C4 jsr $22b2.w ("COLOR:") */
    sKk_0022B2(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[4] & 0xFFu);         /* 0x0098D0 move.w d4, d0 ; 0x0098D2 andi.w #$ff, d0 */
    push_long(m, r, 0x000098DAu);                                  /* 0x0098D6 jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->a[0] = 0x0061CE9Au;                                         /* 0x0098DA lea.l $61ce9a.l, a0 */
    push_long(m, r, 0x000098E4u);                                  /* 0x0098E0 jsr $22b2.w ("WIDTH:") */
    sKk_0022B2(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x0098EC move.w d1, d0 */
    push_long(m, r, 0x000098F2u);                                  /* 0x0098EE jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0098F2 move.l (a7)+, d0 */
    r->a[7] += 8u;                                                 /* pop d0 ; 0x0098F4 rts */
    return 0;
}

/* ROM 0x0097B6: write codes D0.. and colour D4 to the 14 x D1 sprite grid at 0x608400 and its copy at 0x600400. */
static void sKk_0097B6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t row = 0x000Du, col;                                   /* 0x0097BE move.w #$d, d5 */

    r->a[4] = 0x00608400u;                                         /* 0x0097B6 lea.l $608400.l, a4 */
    r->d[7] = r->d[0];                                             /* 0x0097BC move.l d0, d7 */
    do {
        r->a[3] = r->a[4];                                         /* 0x0097C2 movea.l a4, a3 */
        col = (uint16_t)(r->d[1] - 1u);                            /* 0x0097C4 move.w d1, d6 ; 0x0097C6 subq.w #$1, d6 */
        do {
            uint32_t a3 = r->a[3];
            wr16(m, a3, (uint16_t)r->d[7]);                        /* 0x0097C8 move.w d7, (a3) */
            wr16(m, a3 - 0x8000u, (uint16_t)r->d[7]);              /* 0x0097CA move.w d7, -$8000(a3) */
            wr16(m, a3 + 0x000Au, (uint16_t)(r->d[7] >> 16));      /* 0x0097CE swap d7 ; 0x0097D0 move.w d7, $a(a3) */
            wr16(m, a3 - 0x7FF6u, (uint16_t)(r->d[7] >> 16));      /* 0x0097D4 move.w d7, -$7ff6(a3) ; 0x0097D8 swap d7 */
            wr16(m, a3 + 0x0008u, (uint16_t)r->d[4]);              /* 0x0097DA move.w d4, $8(a3) */
            wr16(m, a3 - 0x7FF8u, (uint16_t)r->d[4]);              /* 0x0097DE move.w d4, -$7ff8(a3) */
            r->a[3] = a3 + 0x10u;                                  /* 0x0097E2 lea.l $10(a3), a3 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] + 1u); /* 0x0097E6 addq.w #$1, d7 */
        } while (col-- != 0u);                                     /* 0x0097E8 dbra d6, $97c8 */
        r->a[4] += 0x140u;                                         /* 0x0097EC lea.l $140(a4), a4 */
    } while (row-- != 0u);                                         /* 0x0097F0 dbra d5, $97c2 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0xFFFFu;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                 /* 0x0097F4 rts */
}

int Kk_0096E2(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d3b;

    switch (r->pc) {
    case 0x0096E2u: goto L_0096E2;
    case 0x009724u: goto L_009724;
    case 0x00972Au: goto L_00972A;
    default: return -1;
    }

L_0096E2:
    push_long(m, r, 0x000096E8u);                                  /* 0x0096E2 jsr $2640.l */
    if (Kk_002640(m, r) < 0)
        return -1;
    r->d[0] = 0u;                                                  /* 0x0096E8 moveq #$0, d0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0300u;                   /* 0x0096EA move.w #$300, d4 */
    r->d[1] = 0x10u;                                               /* 0x0096EE moveq #$10, d1 */

L_0096F0:
    push_long(m, r, r->d[4]);                                      /* 0x0096F0 movem.l d0-d1/d4, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000096FAu);                                  /* 0x0096F4 jsr $26ba.l */
    if (Kk_0026BA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000096FEu);                                  /* 0x0096FA bsr.w $97f6 */
    if (Kk_0097F6(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0096FE movem.l (a7)+, d0-d1/d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

L_009702:
    r->a[0] = 0x0061CED0u;                                         /* 0x009702 lea.l $61ced0.l, a0 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8100u;                   /* 0x009708 move.w #$8100, d6 */
    push_long(m, r, 0x00009710u);                                  /* 0x00970C jsr $22b2.w ("OBJ") */
    sKk_0022B2(m, r);
    push_long(m, r, 0x00009718u);                                  /* 0x009714 bsr.w $9896 */
    if (sKk_009896(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000971Cu);                                  /* 0x009718 bsr.w $97b6 */
    sKk_0097B6(m, r);

L_00971C:
    push_word(m, r, 1u);                                           /* 0x00971C move.w #$1, -(a7) */
    push_long(m, r, 0x00009724u);                                  /* 0x009720 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_009724:
    r->a[7] += 2u;                                                 /* 0x009724 addq.l #$2, a7 */
    push_long(m, r, 0x0000972Au);                                  /* 0x009726 bsr.w $9952 */
    if (Kk_009952(m, r) < 0)
        return -1;

L_00972A:
    d3b = (uint8_t)r->d[3];
    if ((d3b & 0x01u) == 0u) {                                     /* 0x00972A btst #$0, d3 ; 0x00972E beq.b $9758 */
        if ((d3b & 0x40u) == 0u) {                                 /* 0x009758 btst #$6, d3 ; 0x00975C bne.b $9766 */
            r->d[0] -= 0x1000u;                                    /* 0x00975E subi.l #$1000, d0 */
            r->d[0] += r->d[1];                                    /* 0x009764 add.l d1, d0 */
        }
        r->d[0] -= r->d[1];                                        /* 0x009766 sub.l d1, d0 */
        r->d[0] &= 0x0001FFFFu;                                    /* 0x009768 andi.l #$1ffff, d0 */
        push_long(m, r, 0x00009770u);                              /* 0x00976E bsr.b $97b6 */
        sKk_0097B6(m, r);
        goto L_009702;                                             /* 0x009770 bra.w $9702 */
    }
    if ((d3b & 0x02u) == 0u) {                                     /* 0x009730 btst #$1, d3 ; 0x009734 beq.b $9774 */
        if ((d3b & 0x40u) == 0u) {                                 /* 0x009774 btst #$6, d3 ; 0x009778 bne.b $9782 */
            r->d[0] += 0x1000u;                                    /* 0x00977A addi.l #$1000, d0 */
            r->d[0] -= r->d[1];                                    /* 0x009780 sub.l d1, d0 */
        }
        r->d[0] += r->d[1];                                        /* 0x009782 add.l d1, d0 */
        r->d[0] &= 0x0001FFFFu;                                    /* 0x009784 andi.l #$1ffff, d0 */
        push_long(m, r, 0x0000978Cu);                              /* 0x00978A bsr.b $97b6 */
        sKk_0097B6(m, r);
        goto L_009702;                                             /* 0x00978C bra.w $9702 */
    }
    if ((d3b & 0x08u) == 0u) {                                     /* 0x009736 btst #$3, d3 ; 0x00973A beq.b $9790 */
        if ((uint16_t)r->d[1] >= 0x0014u)                          /* 0x009790 cmpi.w #$14, d1 ; 0x009794 bcc.b $971c */
            goto L_00971C;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] + 1u); /* 0x009796 addq.w #$1, d1 */
        goto L_0096F0;                                             /* 0x009798 bra.w $96f0 */
    }
    if ((d3b & 0x04u) == 0u) {                                     /* 0x00973C btst #$2, d3 ; 0x009740 beq.b $979c */
        if ((uint16_t)r->d[1] < 0x0002u)                           /* 0x00979C cmpi.w #$2, d1 ; 0x0097A0 bcs.w $971c */
            goto L_00971C;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); /* 0x0097A4 subq.w #$1, d1 */
        goto L_0096F0;                                             /* 0x0097A6 bra.w $96f0 */
    }
    if ((d3b & 0x10u) == 0u) {                                     /* 0x009742 btst #$4, d3 ; 0x009746 beq.b $97aa */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(r->d[4] + 1u); /* 0x0097AA addq.b #$1, d4 */
        goto L_0096F0;                                             /* 0x0097AC bra.w $96f0 */
    }
    if ((d3b & 0x20u) == 0u) {                                     /* 0x009748 btst #$5, d3 ; 0x00974C beq.b $97b0 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(r->d[4] - 1u); /* 0x0097B0 subq.b #$1, d4 */
        goto L_0096F0;                                             /* 0x0097B2 bra.w $96f0 */
    }
    if ((d3b & 0x80u) != 0u)                                       /* 0x00974E btst #$7, d3 ; 0x009752 bne.b $971c */
        goto L_00971C;
    r->pc = 0x0095C8u;                                             /* 0x009754 jmp $95c8(pc) */
    return 0;
}
