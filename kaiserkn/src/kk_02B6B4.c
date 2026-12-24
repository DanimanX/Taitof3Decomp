/* ROM 0x02B6B4: roll PRNG byte and dispatch via difficulty/aggression table at 0x02B5DC to projectile-defense handlers (0x02B6E8/0x02B71A/0x02B74C/0x02B7B6/0x02B81E/0x02B850), exiting to 0x02AE64 when no projectile is active. */
#include "kk_auto.h"

int Kk_02B6B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint32_t a0 = 0x0002B5DCu;                                     /* 0x02B6BC lea.l $2b5dc(pc),a0 */
    uint16_t d0w, d1w, d4w, d5w;

    push_long(m, r, 0x0002B6B8u);                                  /* 0x02B6B4 jsr $1ffa.w */
    Kk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02B6B8 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x02B6C0..0x02B6C6 move.w $13be(a5),d1 ; asr.w #3,d1 ; andi.w #3,d1 */
    d4w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 4u);                  /* 0x02B6CA..0x02B6D0 move.w $13bc(a5),d4 ; add.w d4,d4 ; add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x02B6D2..0x02B6D4 add.w d4,d1 ; add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        /* DATA 0x02B5DC-0x02B5E3: first four weights of record zero, indexed by D1 at $2b6d6. */
        /* DATA 0x02B634-0x02B647: weights 8..15 and handler pointer of record two, read at $2b6d6 and $2b6e2. */
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02B6D6 sub.w (a0,d1.w),d0 */
        int borrow = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x02B6DA bcs.b $2b6e2 */
            break;
        }
        a0 += 0x24u;                                               /* 0x02B6DC..0x02B6E0 lea.l $24(a0),a0 ; bra.b $2b6d6 */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x02B6E2 movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x02B6E6 jmp (a0) */
    case 0x0002B6E8u:                                              /* ROM 0x02B6E8 */
    case 0x0002B71Au:                                              /* ROM 0x02B71A */
        if ((int16_t)rd16(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {      /* 0x02B6E8/0x02B71A tst.w ([$2c,a3],$1) ; bmi */
            r->pc = a0; /* 0x02B6FE/0x02B730: the loop in the file of the handler */
            return a0 == 0x0002B6E8u ? Kk_02B6E8(m, r) : Kk_02B71A(m, r);
        }
        if ((int16_t)rd16(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {     /* 0x02B6F2/0x02B724 tst.w ([$30,a3],$1) ; bpl.w $2ae64 */
            { r->pc = 0x02AE64u; return 0; }                                              /* exits to 0x02AE64 (stack untouched) */
        }
        r->pc = a0; /* 0x02B6FE/0x02B730: the loop in the file of the handler */
        return a0 == 0x0002B6E8u ? Kk_02B6E8(m, r) : Kk_02B71A(m, r);

    case 0x0002B74Cu:                                              /* ROM 0x02B74C */
        push_long(m, r, 0x0002B752u);                              /* 0x02B74C jsr $2add8.l */
        Kk_02ADD8(m, r);
        d4w = (uint16_t)((uint16_t)r->d[0] + 0x000Cu);             /* 0x02B752..0x02B754 move.w d0,d4 ; addi.w #$c,d4 */
        d5w = (uint16_t)(d4w - 8u);                                /* 0x02B758..0x02B75A move.w d4,d5 ; subq.w #8,d5 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02B75C..0x02B764 tst.b ([$2c,a3],$1) ; bmi.b $2b772 */
            r->pc = a0; /* 0x02B772: the loop in the file of the handler, which repeats the tests above */
            return Kk_02B74C(m, r);
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02B766..0x02B76E tst.b ([$30,a3],$1) ; bpl.w $2ae64 */
            { r->pc = 0x02AE64u; return 0; }                                              /* exits to 0x02AE64 (stack untouched) */
        }
        r->pc = a0; /* 0x02B772: the loop in the file of the handler, which repeats the tests above */
        return Kk_02B74C(m, r);

    case 0x0002B7B6u:                                              /* ROM 0x02B7B6 */
        push_long(m, r, 0x0002B7BCu);                              /* 0x02B7B6 jsr $2add8.l */
        Kk_02ADD8(m, r);
        d4w = (uint16_t)((uint16_t)r->d[0] + 0x0018u);             /* 0x02B7BC..0x02B7BE move.w d0,d4 ; addi.w #$18,d4 */
        d5w = (uint16_t)(d4w - 4u);                                /* 0x02B7C2..0x02B7C4 move.w d4,d5 ; subq.w #4,d5 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02B7C6..0x02B7CE tst.b ([$2c,a3],$1) ; bmi.b $2b7dc */
            r->pc = a0; /* 0x02B7DC: the loop in the file of the handler, which repeats the tests above */
            return Kk_02B7B6(m, r);
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02B7D0..0x02B7D8 tst.b ([$30,a3],$1) ; bpl.w $2ae64 */
            { r->pc = 0x02AE64u; return 0; }                                              /* exits to 0x02AE64 (stack untouched) */
        }
        r->pc = a0; /* 0x02B7DC: the loop in the file of the handler, which repeats the tests above */
        return Kk_02B7B6(m, r);

    case 0x0002B81Eu:                                              /* ROM 0x02B81E */
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02B81E..0x02B826 tst.b ([$2c,a3],$1) ; bmi.b $2b834 */
            r->pc = a0; /* 0x02B834: the loop in the file of the handler, which repeats the tests above */
            return Kk_02B81E(m, r);
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02B828..0x02B830 tst.b ([$30,a3],$1) ; bpl.w $2ae64 */
            { r->pc = 0x02AE64u; return 0; }                                              /* exits to 0x02AE64 (stack untouched) */
        }
        r->pc = a0; /* 0x02B834: the loop in the file of the handler, which repeats the tests above */
        return Kk_02B81E(m, r);

    default:
        if (a0 != 0x0002B850u) return -1;                          /* the table holds these six handlers only */ /* impossible, the table holds only the handlers above */
        r->pc = a0;
        return Kk_02B850(m, r);
    }
}
