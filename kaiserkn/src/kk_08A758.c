/* ROM 0x08A758: ending credits task; waits for A5+0x760F != A5+0x760E, renders stage cast page from table 0x08A96C, fades palettes via Kk_02A060, yields via 0x000A86, and exits via 0x000CFE. */
#include "kk_auto.h"

static void yield_frames(const f3mem_t *m, f3regs_t *r, uint16_t count, uint32_t ret_pc)
{
    push_word(m, r, count);                                        /* move.w #count, -(a7) */
    push_long(m, r, ret_pc);                                       /* jsr $a86.w */
    r->pc = 0x000A86u;
}

int Kk_08A758(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x08A8D0u: goto L_08A8D0;
    case 0x08A8C6u: goto L_08A8C6;
    case 0x08A814u: goto L_08A814;
    case 0x08A806u: goto L_08A806;
    case 0x08A79Cu: goto L_08A79C;
    case 0x08A792u: goto L_08A792;
    case 0u:
    case 0x08A758u:
        goto L_08A758;
    case 0x08A764u:
        goto L_08A764;
    case 0x08A7A8u:
        goto L_08A7A8;
    case 0x08A7B6u:
        goto L_08A7B6;
    case 0x08A7F0u:
        goto L_08A7F0;
    case 0x08A81Cu:
        goto L_08A81C;
    case 0x08A82Au:
        goto L_08A82A;
    case 0x08A86Au:
        goto L_08A86A;
    case 0x08A8A4u:
        goto L_08A8A4;
    case 0x08A8D8u:
        goto L_08A8D8;
    default:
        return -1;
    }

L_08A758:
    push_long(m, r, r->a[6]);                                      /* 0x08A758 link.w a6, #$ff80 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x80u;

L_08A75C:
    yield_frames(m, r, 0x0001u, 0x0008A764u);                      /* 0x08A75C..0x08A760 */
    return 0;

L_08A764:
    r->a[7] += 2u;                                                 /* 0x08A764 addq.l #$2, a7 */
    {
        uint8_t d5b = rd8(m, a5 + 0x760Fu);                        /* 0x08A766 move.b $760f(a5), d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5b;
        if (d5b == rd8(m, a5 + 0x760Eu)) {                         /* 0x08A76A..0x08A76E cmp.b $760e(a5), d5 ; beq.b $8a75c */
            goto L_08A75C;
        }
        d5b = (uint8_t)(d5b + 1u);                                 /* 0x08A770 addq.b #$1, d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5b;
        wr8(m, a5 + 0x760Fu, d5b);                                 /* 0x08A772 move.b d5, $760f(a5) */
        if (d5b >= 0x0Bu) {                                        /* 0x08A776..0x08A77A cmpi.b #$b, d5 ; bcc.w $8a8e4 */
            goto L_08A8E4;
        }
    }

    {
        int16_t idx = (int16_t)r->d[5];
        uint32_t a4 = (uint32_t)(0x0008A96Cu + (int32_t)idx * 2);  /* 0x08A77E..0x08A784 lea.l $1ec(pc, d5.w * 2), a4 */
        a4 = (uint32_t)((int32_t)a4 + (int32_t)(int16_t)rd16(m, a4)); /* 0x08A786 adda.w (a4), a4 */
        r->a[4] = a4;
    }

    r->d[0] = 0x0110000Fu;                                         /* 0x08A788 move.l #$110000f, d0 */
    push_long(m, r, 0x0008A792u);                                  /* 0x08A78E jsr $874a6(pc) */
    if (Kk_0874A6(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_08A792:
    r->d[0] = 0x0120000Fu;                                         /* 0x08A792 move.l #$120000f, d0 */
    push_long(m, r, 0x0008A79Cu);                                  /* 0x08A798 jsr $874a6(pc) */
    if (Kk_0874A6(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_08A79C:
    push_long(m, r, 0x0008A7A0u);                                  /* 0x08A79C jsr $8a932(pc) */
    if (Kk_08A932(m, r) < 0) {
        return -1;
    }
    yield_frames(m, r, 0x0001u, 0x0008A7A8u);                      /* 0x08A7A0..0x08A7A4 */
    return 0;

L_08A7A8:
    r->a[7] += 2u;                                                 /* 0x08A7A8 addq.l #$2, a7 */
    push_long(m, r, 0x0008A7AEu);                                  /* 0x08A7AA jsr $8a966(pc) */
    if (Kk_08A966(m, r) < 0) {
        return -1;
    }
    yield_frames(m, r, 0x0001u, 0x0008A7B6u);                      /* 0x08A7AE..0x08A7B2 */
    return 0;

L_08A7B6:
    r->a[7] += 2u;                                                 /* 0x08A7B6 addq.l #$2, a7 */
    push_long(m, r, 0x0008A7BCu);                                  /* 0x08A7B8 jsr $8a8e8(pc) */
    if (Kk_08A8E8(m, r) < 0) {
        return -1;
    }
    r->d[2] = set_word(r->d[2], 0x00F0u);                          /* 0x08A7BC move.w #$f0, d2 */

L_08A7C0:
    r->d[0] = set_word(r->d[0], 0x0440u);                          /* 0x08A7C0 move.w #$440, d0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x08A7C4 moveq #$f, d1 */
    r->a[0] = 0x000869EEu;                                         /* 0x08A7C6 lea.l $869ee(pc), a0 */
    r->a[1] = r->a[6] - 0x40u;                                     /* 0x08A7CA lea.l -$40(a6), a1 */
    push_long(m, r, 0x0008A7D4u);                                  /* 0x08A7CE jsr $2a060.l */
    if (Kk_02A060(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], 0x0480u);                          /* 0x08A7D4 move.w #$480, d0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x08A7D8 moveq #$f, d1 */
    r->a[0] = 0x000869EEu;                                         /* 0x08A7DA lea.l $869ee(pc), a0 */
    r->a[1] = r->a[6] - 0x80u;                                     /* 0x08A7DE lea.l -$80(a6), a1 */
    push_long(m, r, 0x0008A7E8u);                                  /* 0x08A7E2 jsr $2a060.l */
    if (Kk_02A060(m, r) < 0) {
        return -1;
    }
    yield_frames(m, r, 0x0001u, 0x0008A7F0u);                      /* 0x08A7E8..0x08A7EC */
    return 0;

L_08A7F0:
    r->a[7] += 2u;                                                 /* 0x08A7F0 addq.l #$2, a7 */
    {
        uint16_t d2w = (uint16_t)((uint16_t)r->d[2] - 0x0010u);    /* 0x08A7F2 subi.w #$10, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        if ((int16_t)d2w >= 0) {                                   /* 0x08A7F6 bpl.b $8a7c0 */
            goto L_08A7C0;
        }
    }
    r->d[0] = 0x0110000Fu;                                         /* 0x08A7F8 move.l #$110000f, d0 */
    r->a[0] = 0x000869CEu;                                         /* 0x08A7FE lea.l $869ce(pc), a0 */
    push_long(m, r, 0x0008A806u);                                  /* 0x08A802 jsr $87492(pc) */
    if (Kk_087492(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_08A806:
    r->d[0] = 0x0120000Fu;                                         /* 0x08A806 move.l #$120000f, d0 */
    r->a[0] = 0x000869CEu;                                         /* 0x08A80C lea.l $869ce(pc), a0 */
    push_long(m, r, 0x0008A814u);                                  /* 0x08A810 jsr $87492(pc) */
    if (Kk_087492(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_08A814:
    yield_frames(m, r, 0x0001u, 0x0008A81Cu);                      /* 0x08A814..0x08A818 */
    return 0;

L_08A81C:
    r->a[7] += 2u;                                                 /* 0x08A81C addq.l #$2, a7 */
    push_long(m, r, 0x0008A822u);                                  /* 0x08A81E jsr $8a94c(pc) */
    if (Kk_08A94C(m, r) < 0) {
        return -1;
    }
    yield_frames(m, r, 0x0001u, 0x0008A82Au);                      /* 0x08A822..0x08A826 */
    return 0;

L_08A82A:
    r->a[7] += 2u;                                                 /* 0x08A82A addq.l #$2, a7 */
    r->d[0] = 0x0110000Fu;                                         /* 0x08A82C move.l #$110000f, d0 */
    r->d[1] = 0x20080020u;                                         /* 0x08A832 move.l #$20080020, d1 */
    r->a[0] = 0x000A2020u;                                         /* 0x08A838 lea.l $a2020.l, a0 */
    push_long(m, r, 0x0008A842u);                                  /* 0x08A83E jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    r->d[0] = 0x0120000Fu;                                         /* 0x08A842 move.l #$120000f, d0 */
    r->d[1] = 0x20080020u;                                         /* 0x08A848 move.l #$20080020, d1 */
    r->a[0] = 0x000A2080u;                                         /* 0x08A84E lea.l $a2080.l, a0 */
    push_long(m, r, 0x0008A858u);                                  /* 0x08A854 jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    if (rd8(m, a5 + 0x760Fu) >= 0x0Au) {                           /* 0x08A858..0x08A85E cmpi.b #$a, $760f(a5) ; bcc.w $8a8e4 */
        goto L_08A8E4;
    }
    yield_frames(m, r, 0x0082u, 0x0008A86Au);                      /* 0x08A862..0x08A866 */
    return 0;

L_08A86A:
    r->a[7] += 2u;                                                 /* 0x08A86A addq.l #$2, a7 */
    r->d[2] = set_word(r->d[2], 0x0048u);                          /* 0x08A86C move.w #$48, d2 */

L_08A870:
    r->d[0] = set_word(r->d[0], 0x0440u);                          /* 0x08A870 move.w #$440, d0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x08A874 moveq #$f, d1 */
    r->a[0] = 0x000A2020u;                                         /* 0x08A876 lea.l $a2020.l, a0 */
    r->a[1] = r->a[6] - 0x40u;                                     /* 0x08A87C lea.l -$40(a6), a1 */
    push_long(m, r, 0x0008A886u);                                  /* 0x08A880 jsr $2a060.l */
    if (Kk_02A060(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], 0x0480u);                          /* 0x08A886 move.w #$480, d0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x08A88A moveq #$f, d1 */
    r->a[0] = 0x000A2080u;                                         /* 0x08A88C lea.l $a2080.l, a0 */
    r->a[1] = r->a[6] - 0x80u;                                     /* 0x08A892 lea.l -$80(a6), a1 */
    push_long(m, r, 0x0008A89Cu);                                  /* 0x08A896 jsr $2a060.l */
    if (Kk_02A060(m, r) < 0) {
        return -1;
    }
    yield_frames(m, r, 0x0001u, 0x0008A8A4u);                      /* 0x08A89C..0x08A8A0 */
    return 0;

L_08A8A4:
    r->a[7] += 2u;                                                 /* 0x08A8A4 addq.l #$2, a7 */
    if ((uint16_t)r->d[2] == 0x0048u) {                            /* 0x08A8A6..0x08A8AA cmpi.w #$48, d2 ; bne.b $8a8b4 */
        push_word(m, r, (uint16_t)r->d[2]);                        /* 0x08A8AC move.w d2, -(a7) */
        push_long(m, r, 0x0008A8B2u);                              /* 0x08A8AE jsr $8a966(pc) */
        if (Kk_08A966(m, r) < 0) {
            return -1;
        }
        r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));            /* 0x08A8B2 move.w (a7)+, d2 */
        r->a[7] += 2u;
    }
    {
        uint16_t d2w = (uint16_t)((uint16_t)r->d[2] + 8u);         /* 0x08A8B4 addq.w #$8, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w < 0x0100u) {                                       /* 0x08A8B6..0x08A8BA cmpi.w #$100, d2 ; bcs.b $8a870 */
            goto L_08A870;
        }
    }
    r->d[0] = 0x0110000Fu;                                         /* 0x08A8BC move.l #$110000f, d0 */
    push_long(m, r, 0x0008A8C6u);                                  /* 0x08A8C2 jsr $874a6(pc) */
    if (Kk_0874A6(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_08A8C6:
    r->d[0] = 0x0120000Fu;                                         /* 0x08A8C6 move.l #$120000f, d0 */
    push_long(m, r, 0x0008A8D0u);                                  /* 0x08A8CC jsr $874a6(pc) */
    if (Kk_0874A6(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_08A8D0:
    yield_frames(m, r, 0x0001u, 0x0008A8D8u);                      /* 0x08A8D0..0x08A8D4 */
    return 0;

L_08A8D8:
    r->a[7] += 2u;                                                 /* 0x08A8D8 addq.l #$2, a7 */
    push_long(m, r, 0x0008A8E0u);                                  /* 0x08A8DA jsr $25da.l */
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    goto L_08A75C;                                                 /* 0x08A8E0 bra.w $8a75c */

L_08A8E4:
    push_long(m, r, 0x0008A8E8u);                                  /* 0x08A8E4 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
