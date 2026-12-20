/* ROM 0x02E4F4: AI distance/state handler that rolls 0x02AE04 (setting A2+0x11E from 0x02E84E on miss), then dispatches to 0x02AA3C, 0x02A96A, or 0x02A770+0x02A8A2 and exits to 0x02D4D8 or yields at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x02A8A2: push frame count 1 and yield to scheduler 0x000A86. */
static void sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
}

/* ROM 0x02AA3C: store D0.w to A2+0x58, set D1=7, and yield via 0x02A8A2. */
static void sKk_02AA3C_yield(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002AA40u);                                  /* 0x02AA3C jsr $2aa22(pc) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                   /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26 moveq #$8, d1 ; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    sKk_02A8A2_yield(m, r);
}

/* ROM 0x02A96A: store D0.w to A2+0x58, set D1=7, and yield via 0x02A8A2. */
static void sKk_02A96A_yield(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                   /* 0x02A96A move.w d0, $58(a2) */
    r->d[1] = 7u;                                                  /* 0x02A96E moveq #$8, d1 ; 0x02A970 subq.w #$1, d1 */
    push_long(m, r, 0x0002A97Au);                                  /* 0x02A976 jsr $2a8a2(pc) */
    sKk_02A8A2_yield(m, r);
}

int Kk_02E4F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);

    push_long(m, r, 0x0002E4FAu);                                  /* 0x02E4F4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) == 0u) {                               /* 0x02E4FA beq.w $2e83e */
        uint16_t d0w = rd16(m, a5 + 0x13BCu);                      /* 0x02E83E move.w $13bc(a5), d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x02E842 add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x11Eu, rd16(m, (uint32_t)(0x0002E84Eu + (int32_t)(int16_t)d0w))); /* 0x02E844 move.w $2e84e(pc, d0.w), $11e(a2) */
        r->pc = 0x0002D4D8u;                                       /* 0x02E84A bra.w $2d4d8 */
        return 0;
    }

    if (d2w <= 0x0075u) {                                          /* 0x02E4FE..0x02E502 cmpi.w #$75, d2 ; bls.b $2e554 */
        if (rd16(m, a3 + 0x56u) == 0x0004u) {                      /* 0x02E554..0x02E55A cmpi.w #$4, $56(a3) ; beq.b $2e56a */
            goto L_02E56A;
        }
        goto L_02E55C;
    }

    if (d2w <= 0x00A0u) {                                          /* 0x02E504..0x02E508 cmpi.w #$a0, d2 ; bhi.b $2e514 */
        r->d[0] = set_word(r->d[0], 0x0006u);                      /* 0x02E50A move.w #$6, d0 */
        push_long(m, r, 0x0002E514u);                              /* 0x02E50E jsr $2aa3c.l */
        sKk_02AA3C_yield(m, r);
        return 0;
    }

    if (rd16(m, a3 + 0x5Cu) != 0x0005u) {                          /* 0x02E514..0x02E51A cmpi.w #$5, $5c(a3) ; bne.w $2d4d8 */
        r->pc = 0x0002D4D8u;
        return 0;
    }
    push_long(m, r, 0x0002E522u);                                  /* 0x02E51E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x02E522 bmi.b $2e53c */
        uint32_t ptr2c = rd32(m, a2 + 0x2Cu);
        if (rd16(m, ptr2c + 0x58u) == 0u) {                        /* 0x02E524..0x02E52C tst.w ([$2c, a2], $58) ; bne.b $2e53c */
            r->d[0] = set_word(r->d[0], 0x0042u);                  /* 0x02E52E move.w #$42, d0 */
            push_long(m, r, 0x0002E538u);                          /* 0x02E532 jsr $2a96a.l */
            sKk_02A96A_yield(m, r);
            return 0;
        }
    }

    {
        uint32_t ptr30 = rd32(m, a2 + 0x30u);
        if (rd16(m, ptr30 + 0x5Au) == 0u) {                        /* 0x02E53C..0x02E544 tst.w ([$30, a2], $5a) ; bne.b $2e58e */
            r->d[0] = set_word(r->d[0], 0x0047u);                  /* 0x02E546 move.w #$47, d0 */
            push_long(m, r, 0x0002E550u);                          /* 0x02E54A jsr $2a96a.l */
            sKk_02A96A_yield(m, r);
            return 0;
        }
    }

    /* 0x02E58E */
    if (rd16(m, a3 + 0x5Cu) != 0x0005u) {                          /* 0x02E58E..0x02E594 cmpi.w #$5, $5c(a3) ; bne.w $2d4d8 */
        r->pc = 0x0002D4D8u;
        return 0;
    }
    if (d2w <= 0x0075u) {                                          /* 0x02E598..0x02E59C cmpi.w #$75, d2 ; bls.b $2e56a */
        goto L_02E56A;
    }
    push_long(m, r, 0x0002E5A4u);                                  /* 0x02E59E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x58u, 0x0001u);                                  /* 0x02E5A4 move.w #$1, $58(a2) */
    push_long(m, r, 0x0002E5B0u);                                  /* 0x02E5AA jsr $2a8a2.l */
    sKk_02A8A2_yield(m, r);
    return 0;

L_02E55C:
    r->d[0] = set_word(r->d[0], 0x001Du);                          /* 0x02E55C move.w #$1d, d0 */
    push_long(m, r, 0x0002E566u);                                  /* 0x02E560 jsr $2a96a.l */
    sKk_02A96A_yield(m, r);
    return 0;

L_02E56A:
    if (rd16(m, a3 + 0x5Cu) != 0x0005u) {                          /* 0x02E56A..0x02E570 cmpi.w #$5, $5c(a3) ; bne.b $2e55c */
        goto L_02E55C;
    }
    /* 0x02E572 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0002E578u);                                  /* 0x02E572 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x02E578 clr.w $58(a2) */
    push_long(m, r, 0x0002E582u);                                  /* 0x02E57C jsr $2a8a2.l */
    sKk_02A8A2_yield(m, r);
    return 0;
}
