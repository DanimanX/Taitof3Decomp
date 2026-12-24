/* ROM 0x04474E: handle debug/animation viewer input bits D0 (bits 2-7) and mode D7 (0-4) via jump tables 0x04480E/0x04486C and advance frame playback at 0x044900. */
#include "kk_auto.h"

/* ROM 0x044A4C: toggle side bit 2 at A2+0x1E, increment index A2+0x18 (wrapping after 0x0B) if cleared, and load entry fields from table 0x08B058. */
static int sKk_044A4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t val1e = (uint16_t)(rd16(m, a2 + 0x1Eu) ^ 0x0004u);    /* 0x044A4C eori.w #$4, $1e(a2) */
    uint16_t idx;
    uint32_t prod, a0, a1;

    wr16(m, a2 + 0x1Eu, val1e);
    if (val1e == 0u) {                                             /* 0x044A52 bne.b $44a7a */
        idx = (uint16_t)(rd16(m, a2 + 0x18u) + 1u);                /* 0x044A54 addq.w #$1, $18(a2) */
        if (idx > 0x000Bu) {                                       /* 0x044A58..0x044A5E cmpi.w #$b, $18(a2) ; bls.b $44a7a */
            idx = 0u;                                              /* 0x044A60 clr.w $18(a2) ; 0x044A64 bra.b $44a7a */
        }
        wr16(m, a2 + 0x18u, idx);
    } else {
        idx = rd16(m, a2 + 0x18u);
    }

    a0 = 0x0008B058u;                                              /* 0x044A7A lea.l $8b058.l, a0 */
    prod = (uint32_t)idx * 0x002Au;                                /* 0x044A80..0x044A84 move.w $18(a2), d0 ; mulu.w #$2a, d0 */
    a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(prod & 0xFFFFu)); /* 0x044A88 adda.w d0, a0 */
    wr16(m, a2 + 0x14u, (uint16_t)(idx << 2));                     /* 0x044A8A..0x044A92 */
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x24u));                      /* 0x044A96 move.w $24(a0), $c(a2) */
    a1 = rd32(m, (uint32_t)((int32_t)a0 + 0x1C + (int32_t)(int16_t)val1e)); /* 0x044A9C..0x044AA0 */
    wr32(m, a2 + 0x1Au, a1);                                       /* 0x044AA4 move.l a1, $1a(a2) */
    wr16(m, a2 + 0x10u, rd16(m, a1 - 2u));                         /* 0x044AA8 move.w -$2(a1), $10(a2) */
    wr16(m, a2 + 0x0Eu, 0u);                                       /* 0x044AAE clr.w $e(a2) */

    r->d[0] = (prod & 0xFFFF0000u) | val1e;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x044AB2 rts */
    return 0;
}

int Kk_04474E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t d0b = (uint8_t)r->d[0];
    uint16_t d0w, d1w;
    int16_t idx;

    if (r->pc == 0x044948u) goto L_044948;
    if (r->pc == 0x044786u) goto L_044786;
    if ((d0b & 0x04u) != 0u) {                                     /* 0x04474E..0x044752 btst.b #$2, d0 ; bne.w $44822 */
        /* DATA 0x04480E-0x044821: 5 handler addresses, base of the jmp ([$4480e,pc,d7.w*4]) at 0x044822 */
        idx = (int16_t)(r->d[7] & 0xFFFFu);
        uint32_t target = rd32(m, (uint32_t)((int32_t)0x0004480Eu + (int32_t)idx * 4)); /* 0x044822 jmp ([$4480e, pc, d7.w * 4]) */
        switch (target) {
        case 0x00044828u:
            push_long(m, r, 0x0004482Cu);                          /* 0x044828 jsr $44a4c(pc) */
            if (sKk_044A4C(m, r) < 0) return -1;
            push_long(m, r, 0x00044830u);                          /* 0x04482C jsr $44af4(pc) */
            if (Kk_044AF4(m, r) < 0) return -1;
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044830 -> 0x044786 rts */
            return 0;
        case 0x00044834u:
            wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + 1u));   /* 0x044834 addq.w #$1, $4(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044838 -> 0x044786 rts */
            return 0;
        case 0x000447B0u:
            wr8(m, a2 + 0x15u, (uint8_t)(rd8(m, a2 + 0x15u) + 1u));/* 0x0447B0 addq.b #$1, $15(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x0447B4 -> 0x044786 rts */
            return 0;
        case 0x0004483Cu:
            wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) ^ 0x0100u)); /* 0x04483C eori.w #$100, $16(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044842 -> 0x044786 rts */
            return 0;
        case 0x00044846u:
            d1w = rd16(m, a2 + 0x16Cu);                            /* 0x044846 move.w $16c(a2), d1 */
            r->d[1] = set_word(r->d[1], d1w);
            d0w = rd16(m, (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d1w * 2)); /* 0x04484A move.w $cc(a2, d1.w * 2), d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w > 0x03E7u) {                                   /* 0x044850..0x044854 cmpi.w #$3e7, d0 ; bhi.w $44786 */
                r->pc = rd32(m, r->a[7]);
                r->a[7] += 4u;
                return 0;
            }
            d0w = d1w;                                             /* 0x044858 move.w d1, d0 */
            for (;;) {
                uint32_t ea = (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d0w * 2);
                wr16(m, ea, (uint16_t)(rd16(m, ea) + 1u));         /* 0x04485A addq.w #$1, $cc(a2, d0.w * 2) */
                d0w = (uint16_t)(d0w + 1u);                        /* 0x044860 addq.w #$1, d0 */
                if (d0w > rd16(m, a2 + 0x16Eu)) {                  /* 0x044862..0x044866 cmp.w $16e(a2), d0 ; bls.b $4485a */
                    break;
                }
            }
            r->d[0] = set_word(r->d[0], d0w);
            goto L_0448EE;                                         /* 0x044868 bra.w $448ee */
        default:
            return -1;
        }
    }

    if ((d0b & 0x08u) != 0u) {                                     /* 0x044756..0x04475A btst.b #$3, d0 ; bne.w $44880 */
        idx = (int16_t)(r->d[7] & 0xFFFFu);
        uint32_t target = rd32(m, (uint32_t)((int32_t)0x0004486Cu + (int32_t)idx * 4)); /* 0x044880 jmp ([$4486c, pc, d7.w * 4]) */
        switch (target) {
        case 0x00044886u:
            push_long(m, r, 0x0004488Au);                          /* 0x044886 jsr $44a66(pc) */
            if (Kk_044A66(m, r) < 0) return -1;
            push_long(m, r, 0x0004488Eu);                          /* 0x04488A jsr $44af4(pc) */
            if (Kk_044AF4(m, r) < 0) return -1;
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x04488E -> 0x044786 rts */
            return 0;
        case 0x00044892u:
            wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) - 1u));   /* 0x044892 subq.w #$1, $4(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044896 -> 0x044786 rts */
            return 0;
        case 0x000447F6u:
            wr8(m, a2 + 0x15u, (uint8_t)(rd8(m, a2 + 0x15u) - 1u));/* 0x0447F6 subq.b #$1, $15(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x0447FA -> 0x044786 rts */
            return 0;
        case 0x0004483Cu:
            wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) ^ 0x0100u)); /* 0x04483C eori.w #$100, $16(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044842 -> 0x044786 rts */
            return 0;
        case 0x0004489Au:
            d1w = rd16(m, a2 + 0x16Cu);                            /* 0x04489A move.w $16c(a2), d1 */
            r->d[1] = set_word(r->d[1], d1w);
            d0w = rd16(m, (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d1w * 2)); /* 0x04489E */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x0448A4 subq.w #$1, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w <= (int16_t)rd16(m, (uint32_t)((int32_t)a2 + 0xCA + (int32_t)(int16_t)d1w * 2))) { /* 0x0448A6..0x0448AC */
                r->pc = rd32(m, r->a[7]);
                r->a[7] += 4u;
                return 0;
            }
            d0w = d1w;                                             /* 0x0448B0 move.w d1, d0 */
            for (;;) {
                uint32_t ea = (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d0w * 2);
                wr16(m, ea, (uint16_t)(rd16(m, ea) - 1u));         /* 0x0448B2 subq.w #$1, $cc(a2, d0.w * 2) */
                d0w = (uint16_t)(d0w + 1u);                        /* 0x0448B8 addq.w #$1, d0 */
                if (d0w > rd16(m, a2 + 0x16Eu)) {                  /* 0x0448BA..0x0448BE cmp.w $16e(a2), d0 ; bls.b $448b2 */
                    break;
                }
            }
            r->d[0] = set_word(r->d[0], d0w);
            goto L_0448EE;                                         /* 0x0448C0 bra.w $448ee */
        default:
            return -1;
        }
    }

    if ((d0b & 0x10u) != 0u) {                                     /* 0x04475E..0x044762 btst.b #$4, d0 ; bne.w $448dc */
        wr8(m, a2 + 0x170u, 0xFFu);                                /* 0x0448DC st.b $170(a2) */
        goto L_044900;                                             /* 0x0448E0 bra.b $44900 */
    }
    if ((d0b & 0x20u) != 0u) {                                     /* 0x044766..0x04476A btst.b #$5, d0 ; bne.w $448e2 */
        wr8(m, a2 + 0x170u, 0x00u);                                /* 0x0448E2 sf.b $170(a2) */
        goto L_044900;                                             /* 0x0448E6 bra.b $44900 */
    }
    if ((d0b & 0x40u) != 0u) {                                     /* 0x04476E..0x044772 btst.b #$6, d0 ; bne.w $448e8 */
        wr8(m, a2 + 0x170u, 0x00u);                                /* 0x0448E8 sf.b $170(a2) */
        goto L_044948;                                             /* 0x0448EC bra.b $44948 */
    }
    if ((d0b & 0x80u) != 0u) {                                     /* 0x044776..0x04477A btst.b #$7, d0 ; bne.w $448c4 */
        if (rd16(m, a2 + 0x20u) == 4u) {                           /* 0x0448C4..0x0448CA cmpi.w #$4, $20(a2) ; bne.b $448d4 */
            wr16(m, a2 + 0x20u, 0u);                               /* 0x0448CC clr.w $20(a2) */
        } else {
            wr16(m, a2 + 0x20u, (uint16_t)(rd16(m, a2 + 0x20u) + 1u)); /* 0x0448D4 addq.w #$1, $20(a2) */
        }
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x0448D0/0x0448D8 -> 0x044786 rts */
        return 0;
    }

    if (rd8(m, a2 + 0x170u) == 0u) {                               /* 0x04477E..0x044782 tst.b $170(a2) ; bne.w $44900 */
L_044786:
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x044786 rts */
        return 0;
    }

L_044900:
    d0w = (uint16_t)(rd16(m, a2 + 0x16Au) + 1u);                   /* 0x044900 addq.w #$1, $16a(a2) */
    wr16(m, a2 + 0x16Au, d0w);
    r->d[0] = set_word(r->d[0], d0w);                              /* 0x044904 move.w $16a(a2), d0 */
    d1w = rd16(m, a2 + 0x16Cu);                                    /* 0x044908 move.w $16c(a2), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w > rd16(m, (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d1w * 2))) { /* 0x04490C..0x044912 */
        for (;;) {                                                 /* 0x044928..0x044930 */
            d1w = (uint16_t)(d1w + 1u);                            /* 0x044928 addq.w #$1, d1 */
            if (d0w <= rd16(m, (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d1w * 2))) { /* 0x04492A..0x044930 */
                break;
            }
        }
        r->d[1] = set_word(r->d[1], d1w);
        d0w = rd16(m, (uint32_t)((int32_t)a2 + 0x2A + (int32_t)(int16_t)d1w * 2)); /* 0x044932 move.w $2a(a2, d1.w * 2), d0 */
        d0w = (uint16_t)(d0w + 1u);                                /* 0x044936 addq.w #$1, d0 */
        if (d0w == 0u) {                                           /* 0x044938 beq.b $44948 */
            r->d[0] = set_word(r->d[0], d0w);
            goto L_044948;
        }
        d0w = (uint16_t)(d0w + 1u);                                /* 0x04493A addq.w #$1, d0 */
        if (d0w == 0u) {                                           /* 0x04493C beq.b $44954 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 0x16Cu, rd16(m, a2 + 0x24u));             /* 0x044954 move.w $24(a2), $16c(a2) */
            wr16(m, a2 + 0x16Au, 1u);                              /* 0x04495A move.w #$1, $16a(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044960 rts */
            return 0;
        }
        d0w = (uint16_t)(d0w + 1u);                                /* 0x04493E addq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x044940 beq.b $44962 */
            wr16(m, a2 + 0x16Au, 1u);                              /* 0x044962 move.w #$1, $16a(a2) */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;                                         /* 0x044968 rts */
            return 0;
        }
        wr16(m, a2 + 0x16Cu, d1w);                                 /* 0x044942 move.w d1, $16c(a2) */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x044946 rts */
        return 0;
    }
    if (d0w != rd16(m, (uint32_t)((int32_t)a2 + 0xCC + (int32_t)(int16_t)d1w * 2))) { /* 0x044914 bne.w $44786 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }
    if (rd16(m, (uint32_t)((int32_t)a2 + 0x2C + (int32_t)(int16_t)d1w * 2)) != 0xFFFFu) { /* 0x044918..0x04491E */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a2 + 0x170u, 0x00u);                                    /* 0x044922 sf.b $170(a2) */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x044926 rts */
    return 0;

L_0448EE:
    wr16(m, a2 + 0x16Cu, d1w);                                     /* 0x0448EE move.w d1, $16c(a2) */
    d0w = (uint16_t)(rd16(m, (uint32_t)((int32_t)a2 + 0xCA + (int32_t)(int16_t)d1w * 2)) + 1u); /* 0x0448F2..0x0448F8 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x16Au, d0w);                                     /* 0x0448FA move.w d0, $16a(a2) */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x0448FE rts */
    return 0;

L_044948:
    wr16(m, a2 + 0x16Cu, 0u);                                      /* 0x044948 clr.w $16c(a2) */
    wr16(m, a2 + 0x16Au, 1u);                                      /* 0x04494C move.w #$1, $16a(a2) */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x044952 rts */
    return 0;
}
