/* ROM 0x02F1E8: roll PRNG byte and dispatch via difficulty/aggression table at 0x02F0A4 to projectile-defense handlers (0x02F21C..0x02F4E0), exiting to 0x02E88C when no projectile is active. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x02ADD8: compute projectile speed-based range in D0.w from active A3+0x2C or A3+0x30 slot, else 0x7FFF. */
static void helper_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0 = rd32(m, a3 + 0x2Cu);                             /* 0x02ADD8 movea.l $2c(a3),a0 */

    if (rd8(m, a0 + 1u) == 0u) {                                   /* 0x02ADDC..0x02ADE0 tst.b $1(a0) ; bne.b $2adf2 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ADE2 movea.l $30(a3),a0 */
        if (rd8(m, a0 + 1u) == 0u) {                               /* 0x02ADE6..0x02ADEA tst.b $1(a0) ; bne.b $2adf2 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02ADEC move.w #$7fff,d0 */
            r->a[7] += 4u;                                         /* 0x02ADF0 rts */
            return;
        }
    }

    r->a[0] = a0;
    {
        int32_t d0l = (int32_t)rd32(m, a0 + 0x34u);                /* 0x02ADF2 move.l $34(a0),d0 */
        uint32_t u0;
        uint16_t d0w;

        if (d0l < 0) {                                             /* 0x02ADF6 bpl.b $2adfa */
            d0l = -d0l;                                            /* 0x02ADF8 neg.l d0 */
        }
        u0 = (uint32_t)d0l << 4;                                   /* 0x02ADFA lsl.l #$4,d0 */
        u0 = (u0 >> 16) | (u0 << 16);                              /* 0x02ADFC swap d0 */
        d0w = (uint16_t)((u0 & 0xFFFFu) + 0x10u);                  /* 0x02ADFE addi.w #$10,d0 */
        r->d[0] = (u0 & 0xFFFF0000u) | d0w;
    }
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
}

int Kk_02F1E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint32_t a0 = 0x0002F0A4u;                                     /* 0x02F1F0 lea.l $2f0a4(pc),a0 */
    uint16_t d0w, d1w, d4w, d5w;

    push_long(m, r, 0x0002F1ECu);                                  /* 0x02F1E8 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02F1EC andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x02F1F4..0x02F1FA move.w $13be(a5),d1 ; asr.w #3,d1 ; andi.w #3,d1 */
    d4w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 4u);                  /* 0x02F1FE..0x02F204 move.w $13bc(a5),d4 ; add.w d4,d4 ; add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x02F206..0x02F208 add.w d4,d1 ; add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02F20A sub.w (a0,d1.w),d0 */
        int borrow = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x02F20E bcs.b $2f216 */
            break;
        }
        a0 += 0x24u;                                               /* 0x02F210..0x02F214 lea.l $24(a0),a0 ; bra.b $2f20a */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x02F216 movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x02F21A jmp (a0) */
    case 0x0002F21Cu:                                              /* ROM 0x02F21C */
    case 0x0002F24Eu:                                              /* ROM 0x02F24E */
        if ((int16_t)rd16(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {      /* 0x02F21C/0x02F24E tst.w ([$2c,a3],$1) ; bmi */
            /* 0x02F232/0x02F264 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int16_t)rd16(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {     /* 0x02F226/0x02F258 tst.w ([$30,a3],$1) ; bpl.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        return -1;

    case 0x0002F384u:                                              /* ROM 0x02F384 */
        push_long(m, r, 0x0002F38Au);                              /* 0x02F384 jsr $2acb4.l */
        if (Kk_02ACB4(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x0080 ||                /* 0x02F38A..0x02F38E cmpi.w #$80,d0 ; ble.w $2f280 */
            (uint16_t)r->d[2] < 0x00A8u) {                         /* 0x02F392..0x02F396 cmpi.w #$a8,d2 ; bcs.w $2f280 */
            goto handler_02F280;
        }
        /* 0x02F39A (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02AA22 -> 0x02A8A2 -> 0x000A86 */
        return -1;

    case 0x0002F280u:                                              /* ROM 0x02F280 */
    case 0x0002F318u:                                              /* ROM 0x02F318 */
    case 0x0002F466u:                                              /* ROM 0x02F466 */
    handler_02F280:
        push_long(m, r, (a0 == 0x0002F384u ? 0x0002F280u : a0) + 6u); /* 0x02F280/0x02F318/0x02F466 jsr $2add8.l */
        helper_02ADD8(m, r);
        d4w = (uint16_t)r->d[0];                                   /* move.w d0,d4 */
        d5w = (uint16_t)(d4w - 4u);                                /* move.w d4,d5 ; subq.w #4,d5 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* tst.b ([$2c,a3],$1) ; bmi */
            /* 0x02F2A2/0x02F33A/0x02F488 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* tst.b ([$30,a3],$1) ; bpl.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        return -1;

    case 0x0002F3B8u:                                              /* ROM 0x02F3B8 */
        push_long(m, r, 0x0002F3BEu);                              /* 0x02F3B8 jsr $2add8.l */
        helper_02ADD8(m, r);
        d4w = (uint16_t)((uint16_t)r->d[0] + 0x20u);               /* 0x02F3BE..0x02F3C0 move.w d0,d4 ; addi.w #$20,d4 */
        d5w = (uint16_t)(d4w - 4u);                                /* 0x02F3C4..0x02F3C6 move.w d4,d5 ; subq.w #4,d5 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02F3C8..0x02F3D0 tst.b ([$2c,a3],$1) ; bmi */
            /* 0x02F3DE (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02F3D2..0x02F3DA tst.b ([$30,a3],$1) ; bpl.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        return -1;

    case 0x0002F4E0u:                                              /* ROM 0x02F4E0 */
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02F4E0..0x02F4E8 tst.b ([$2c,a3],$1) ; bmi */
            /* 0x02F4F6 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02F4EA..0x02F4F2 tst.b ([$30,a3],$1) ; bpl.w $2e88c */
            return 0;                                              /* exits to 0x02E88C (stack untouched) */
        }
        return -1;

    default:
        /* 0x02F512 (no capture reaches it yet, not counted) -> 0x02AA22 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }
}
