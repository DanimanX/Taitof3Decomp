/* ROM 0x05C6D8: scrolling text writer at A5+0x670E (start: D0.w < 0, message D0.b, window D1 & 3; step: D0.w >= 0).
 * The text was unpacked to a tile layer at $10(a0); each step copies one tile to the visible line and
 * starts its fade slot (0x05C496). ROM word 0x1FFFFE is the region: only region 1 (Japan) runs this body,
 * the others go to 0x056CE4. This ROM set has 0x1FFFFE = 3, so the captures enter at 0x05C6E4. */
#include "kk_auto.h"

static void sKk_step(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    (void)Kk_05C496(m, r);
}

int Kk_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if (r->pc != 0x0005C6E4u && rd16(m, 0x001FFFFEu) != 1u)        /* 0x05C6D8..0x05C6E0 cmpi.w #$1, $1ffffe.l ; bne.w $56ce4 */
        return Kk_056CE4(m, r);

    push_movem(m, r, 0x0F1Eu);                                     /* 0x05C6E4 movem.l d1-d4/a0-a3, -(a7) */
    a0 = r->a[0] = a5 + 0x670Eu;                                   /* 0x05C6E8 lea.l $670e(a5), a0 */
    if ((int16_t)r->d[0] < 0)                                      /* 0x05C6EC..0x05C6EE tst.w d0 ; bmi.w $5c8f6 */
        goto L_5C8F6;
    if (rd16(m, a5 + 0x677Cu) == 0u)                               /* 0x05C6F2..0x05C6F6 tst.w $677c(a5) ; beq.w $5c758 */
        goto L_5C758;
    goto L_5C8B0;                                                  /* 0x05C6FA bra.w $5c8b0 */

L_5C6FE:
    push_long(m, r, r->d[0]);                                      /* 0x05C6FE movem.l d0, -(a7) */
    r->d[0] = 0u;                                                  /* 0x05C702 moveq #$0, d0 */
    sKk_step(m, r, 0x0005C708u);                                   /* 0x05C704 jsr $5c496(pc) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x05C708 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    for (unsigned i = 0; i < 4u; i++) {                            /* 0x05C70C movem.l (a7)+, d1-d4/a0-a3 */
        r->d[1u + i] = rd32(m, r->a[7] + 4u * i);
        r->a[i] = rd32(m, r->a[7] + 16u + 4u * i);
    }
    r->a[7] += 32u;
    r->pc = rd32(m, r->a[7]);                                      /* 0x05C710 rts */
    r->a[7] += 4u;
    return 0;

L_5C758:
    r->a[0] = a0;                                                  /* 0x05C758 lea.l $670e(a5), a0 */
    if ((int32_t)rd32(m, a0) < 0)                                  /* 0x05C75C..0x05C75E tst.l (a0) ; bmi.w $5c838 */
        goto L_5C838;
    r->d[0] = 0u;                                                  /* 0x05C762 moveq #$0, d0 */
    r->d[1] = 0u;                                                  /* 0x05C764 moveq #$0, d1 */
    r->a[3] = rd32(m, a0);                                         /* 0x05C766 movea.l (a0), a3 */
    r->d[0] = rd8(m, r->a[3]);                                     /* 0x05C768 move.b (a3), d0 */
    if (rd16(m, a5 - 0x1E96u) != 0u) {                             /* 0x05C76A..0x05C76E tst.w -$1e96(a5) ; beq.b $5c77e */
        if ((int16_t)rd16(m, a0 + 4u) >= 0)                        /* 0x05C770..0x05C776 cmpi.w #$0, $4(a0) ; bge.w $5c78c */
            goto L_5C78C;
        goto L_5C7DA;                                              /* 0x05C77A bra.w $5c7da */
    }
    if ((int16_t)rd16(m, a0 + 4u) >= 1)                            /* 0x05C77E..0x05C784 cmpi.w #$1, $4(a0) ; bge.w $5c78c */
        goto L_5C78C;
    goto L_5C7DA;                                                  /* 0x05C788 bra.w $5c7da */

L_5C78C:
    r->a[1] = rd32(m, a0 + 8u) - 4u;                               /* 0x05C78C..0x05C790 movea.l $8(a0), a1 ; subq.w #$4, a1 */
    if (rd32(m, r->a[1]) == 0u)                                    /* 0x05C792..0x05C794 tst.l (a1) ; beq.w $5c7ea */
        goto L_5C7EA;
    r->a[2] = r->a[1] - 0x580u;                                    /* 0x05C798..0x05C79A movea.l a1, a2 ; suba.w #$580, a2 */
    wr32(m, r->a[2], rd32(m, r->a[1]));                            /* 0x05C79E move.l (a1), (a2) */
    push_long(m, r, a0);                                           /* 0x05C7A0 movem.l a0, -(a7) */
    r->d[0] = 0x80008000u | rd8(m, a0 + 0xEu);                     /* 0x05C7A4..0x05C7AA move.l #$80008000, d0 ; move.b $e(a0), d0 */
    r->a[0] = r->a[2];                                             /* 0x05C7AE movea.l a2, a0 */
    sKk_step(m, r, 0x0005C7B6u);                                   /* 0x05C7B0 jsr $5c496.l */
    r->a[0] = a0;                                                  /* 0x05C7B6 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    wr8(m, a0 + 0xEu, (uint8_t)(rd8(m, a0 + 0xEu) + 1u));          /* 0x05C7B8 addq.b #$1, $e(a0) */
    wr16(m, a0 + 6u, (uint16_t)(rd16(m, a0 + 6u) + 2u));           /* 0x05C7BC addq.w #$2, $6(a0) */
    r->a[2] = rd32(m, a0);                                         /* 0x05C7C0 movea.l (a0), a2 */
    r->d[0] = set_word(r->d[0], rd8(m, r->a[2]));                  /* 0x05C7C2..0x05C7C6 move.w (a2), d0 ; rol.w #$8, d0 ; andi.w #$ff, d0 */
    wr32(m, a0 + 8u, r->a[1]);                                     /* 0x05C7CA move.l a1, $8(a0) */
    wr16(m, a0 + 4u, 0u);                                          /* 0x05C7CE move.w #$0, $4(a0) */
    wr32(m, a0, rd32(m, a0) + 1u);                                 /* 0x05C7D4 addq.l #$1, (a0) */
    goto L_5C6FE;                                                  /* 0x05C7D6 bra.w $5c6fe */

L_5C7DA:
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05C7DA addq.w #$1, $4(a0) */
    r->d[0] = set_word(r->d[0], rd8(m, r->a[3]));                  /* 0x05C7DE..0x05C7E2 move.w (a3), d0 ; rol.w #$8, d0 ; andi.w #$ff, d0 */
    goto L_5C6FE;                                                  /* 0x05C7E6 bra.w $5c6fe */

L_5C7EA:
    wr16(m, a0 + 6u, 0xC626u);                                     /* 0x05C7EA move.w #$c626, $6(a0) */
    wr8(m, a0 + 0xEu, 0u);                                         /* 0x05C7F0 move.b #$0, $e(a0) */
    {
        uint16_t n = rd16(m, a0 + 0xCu);                           /* 0x05C7F6 move.w $c(a0), d0 */

        r->d[1] = 0u;                                              /* 0x05C7FA moveq #$0, d1 */
        do {
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x80u)); /* 0x05C7FC addi.w #$80, d1 */
        } while (n-- != 0u);                                       /* 0x05C800 dbra d0, $5c7fc */
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    }
    r->a[1] = rd32(m, a0 + 0x10u) - (uint32_t)(int32_t)(int16_t)r->d[1]; /* 0x05C804..0x05C808 movea.l $10(a0), a1 ; suba.w d1, a1 */
    r->a[2] = r->a[1] - 4u;                                        /* 0x05C80A..0x05C80E movea.l a1, a2 ; tst.l -(a2) ; beq.w $5c832 */
    if (rd32(m, r->a[2]) == 0u)
        goto L_5C832;
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + 1u));       /* 0x05C812 addq.w #$1, $c(a0) */
    if ((int16_t)rd16(m, a0 + 0xCu) >= 3)                          /* 0x05C816..0x05C81C cmpi.w #$3, $c(a0) ; bge.w $5c87e */
        goto L_5C87E;
    goto L_5C824;                                                  /* 0x05C820 bra.w $5c824 */

L_5C824:
    wr32(m, a0 + 8u, r->a[1]);                                     /* 0x05C824 move.l a1, $8(a0) */
    wr16(m, a0 + 4u, 0u);                                          /* 0x05C828 move.w #$0, $4(a0) */
    goto L_5C78C;                                                  /* 0x05C82E bra.w $5c78c */

L_5C832:
    wr32(m, a0, 0xFFFFFFFFu);                                      /* 0x05C832 move.l #$ffffffff, (a0) */
L_5C838:
    r->d[2] = set_word(r->d[2], 0x28u);                            /* 0x05C838 move.w #$28, d2 */
    do {
        r->d[0] = 0u;                                              /* 0x05C83C moveq #$0, d0 */
        sKk_step(m, r, 0x0005C842u);                               /* 0x05C83E jsr $5c496(pc) */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));     /* 0x05C842 dbra d2, $5c83c */
    } while ((uint16_t)r->d[2] != 0xFFFFu);
    r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x05C846 move.w #$ffff, d0 */
    goto L_5C6FE;                                                  /* 0x05C84A bra.w $5c6fe */

    /* DATA 0x05C84E-0x05C87D: 4 windows x 3 longs (scroll flag, scroll counter, tile layer), read through 0x05C852(pc,d0.w)
     * at 0x05C8BE and by 0x05C950 */

L_5C87E:
    r->a[0] = a0;                                                  /* 0x05C87E lea.l $670e(a5), a0 */
    r->a[2] = rd32(m, a0 + 0x10u) - 0x580u;                        /* 0x05C882..0x05C886 movea.l $10(a0), a2 ; suba.w #$580, a2 */
    r->a[2] += 0x80u;                                              /* 0x05C88E adda.w #$80, a2 */
    {
        uint16_t n = (uint16_t)(rd16(m, a0 + 0xCu) - 3u);          /* 0x05C88A move.w $c(a0), d0 ; 0x05C892 subq.w #$3, d0 */

        do {
            r->a[2] -= 0x80u;                                      /* 0x05C894 suba.w #$80, a2 */
        } while (n-- != 0u);                                       /* 0x05C898 dbra d0, $5c894 */
        n = 0x13u;                                                 /* 0x05C89C move.w #$13, d0 */
        do {
            r->a[2] -= 4u;                                         /* 0x05C8A0 move.l #$0, -(a2) */
            wr32(m, r->a[2], 0u);
        } while (n-- != 0u);                                       /* 0x05C8A6 dbra d0, $5c8a0 */
    }
    wr16(m, a5 + 0x677Cu, 0x11u);                                  /* 0x05C8AA move.w #$11, $677c(a5) */
L_5C8B0:
    r->d[0] = rd32(m, a0 + 0x10u);                                 /* 0x05C8B0 move.l $10(a0), d0 */
    r->d[0] = ((r->d[0] & 0xF000u) >> 12) * 12u;                   /* 0x05C8B4..0x05C8BA andi.w #$f000, d0 ; rol.w #$4, d0 ; muls.w #$c, d0 */
    r->a[3] = rd32(m, 0x0005C852u + r->d[0]);                      /* 0x05C8BE movea.l $5c852(pc, d0.w), a3 */
    wr16(m, a5 + 0x677Cu, (uint16_t)(rd16(m, a5 + 0x677Cu) - 1u)); /* 0x05C8C2 subq.w #$1, $677c(a5) */
    if (rd16(m, a5 + 0x677Cu) == 0u)                               /* 0x05C8C6..0x05C8CA tst.w $677c(a5) ; beq.w $5c8d8 */
        goto L_5C8D8;
    wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) - 1u));           /* 0x05C8CE addi.w #$ffff, (a3) */
    r->d[0] = 0u;                                                  /* 0x05C8D2 moveq #$0, d0 */
    goto L_5C6FE;                                                  /* 0x05C8D4 bra.w $5c6fe */

L_5C8D8:
    r->a[0] = a0;                                                  /* 0x05C8D8 lea.l $670e(a5), a0 */
    {
        uint16_t n = (uint16_t)(rd16(m, a0 + 0xCu) - 1u);          /* 0x05C8DC..0x05C8E0 move.w $c(a0), d0 ; subq.w #$1, d0 */

        r->d[1] = 0u;                                              /* 0x05C8E2 moveq #$0, d1 */
        do {
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x80u)); /* 0x05C8E4 addi.w #$80, d1 */
        } while (n-- != 0u);                                       /* 0x05C8E8 dbra d0, $5c8e4 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    }
    r->a[1] = rd32(m, a0 + 0x10u) - (uint32_t)(int32_t)(int16_t)r->d[1]; /* 0x05C8EC..0x05C8F0 movea.l $10(a0), a1 ; suba.w d1, a1 */
    goto L_5C824;                                                  /* 0x05C8F2 bra.w $5c824 */

L_5C8F6:
    r->a[0] = a0;                                                  /* 0x05C8F6 lea.l $670e(a5), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFu) << 3)); /* 0x05C8FE..0x05C906 andi.w #$ff, d0 ; add.w d0, d0 x3 */
    r->a[1] = 0x0005C98Au + (r->d[0] & 0xFFFFu);                   /* 0x05C8FA lea.l $5c98a(pc), a1 ; 0x05C908 lea.l (a1, d0.w), a1 */
    r->a[2] = rd32(m, r->a[1]);                                    /* 0x05C90C movea.l (a1), a2 */
    r->a[1] = rd32(m, r->a[1] + 4u);                               /* 0x05C90E movea.l $4(a1), a1 */
    wr32(m, a0, r->a[1]);                                          /* 0x05C912 move.l a1, (a0) */
    wr16(m, a0 + 6u, 0xC626u);                                     /* 0x05C914 move.w #$c626, $6(a0) */
    wr16(m, a0 + 0xCu, 0u);                                        /* 0x05C91A move.w #$0, $c(a0) */
    wr8(m, a0 + 0xEu, 0u);                                         /* 0x05C920 move.b #$0, $e(a0) */
    wr16(m, a0 + 4u, 1u);                                          /* 0x05C926 move.w #$1, $4(a0) */
    wr16(m, a5 + 0x677Cu, 0u);                                     /* 0x05C92C move.w #$0, $677c(a5) */
    push_long(m, r, 0x0005C936u);                                  /* 0x05C932 jsr $5c950(pc) */
    if (Kk_05C950(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, a0 + 0x10u);                                 /* 0x05C936 movea.l $10(a0), a0 */
    push_word(m, r, 0xC626u);                                      /* 0x05C93A move.w #$c626, -(a7) */
    push_long(m, r, r->a[0]);                                      /* 0x05C93E move.l a0, -(a7) */
    push_long(m, r, r->a[2]);                                      /* 0x05C940 move.l a2, -(a7) */
    push_long(m, r, 0x0005C948u);                                  /* 0x05C942 jsr $3fbe.l */
    if (Kk_003FBE(m, r) < 0)
        return -1;
    r->a[7] += 0xAu;                                               /* 0x05C948 lea.l $a(a7), a7 */
    goto L_5C6FE;                                                  /* 0x05C94C bra.w $5c6fe */
}
