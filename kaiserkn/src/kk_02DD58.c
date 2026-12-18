/* ROM 0x02DD58: roll PRNG byte and dispatch via difficulty/aggression table at 0x02DC80 to projectile-defense handlers (0x02DD8C/0x02DDBE/0x02DDF0/0x02DEA6), exiting to 0x02D4D8 when no projectile is active. */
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

int Kk_02DD58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint32_t a0 = 0x0002DC80u;                                     /* 0x02DD60 lea.l $2dc80(pc),a0 */
    uint16_t d0w, d1w, d4w, d5w;

    push_long(m, r, 0x0002DD5Cu);                                  /* 0x02DD58 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02DD5C andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x02DD64..0x02DD6A move.w $13be(a5),d1 ; asr.w #3,d1 ; andi.w #3,d1 */
    d4w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 4u);                  /* 0x02DD6E..0x02DD74 move.w $13bc(a5),d4 ; add.w d4,d4 ; add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x02DD76..0x02DD78 add.w d4,d1 ; add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02DD7A sub.w (a0,d1.w),d0 */
        int borrow = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x02DD7E bcs.b $2dd86 */
            break;
        }
        a0 += 0x24u;                                               /* 0x02DD80..0x02DD84 lea.l $24(a0),a0 ; bra.b $2dd7a */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x02DD86 movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x02DD8A jmp (a0) */
    case 0x0002DD8Cu:                                              /* ROM 0x02DD8C */
    case 0x0002DDBEu:                                              /* ROM 0x02DDBE */
        if ((int16_t)rd16(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {      /* 0x02DD8C/0x02DDBE tst.w ([$2c,a3],$1) ; bmi */
            /* 0x02DDA2/0x02DDD4 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
            return -1;
        }
        if ((int16_t)rd16(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {     /* 0x02DD96/0x02DDC8 tst.w ([$30,a3],$1) ; bpl.w $2d4d8 */
            return 0;                                              /* exits to 0x02D4D8 (stack untouched) */
        }
        return -1;

    case 0x0002DDF0u:                                              /* ROM 0x02DDF0 */
        push_long(m, r, 0x0002DDF6u);                              /* 0x02DDF0 jsr $2add8.l */
        helper_02ADD8(m, r);
        d4w = (uint16_t)r->d[0];                                   /* 0x02DDF6 move.w d0,d4 */
        d5w = (uint16_t)(d4w - 4u);                                /* 0x02DDF8..0x02DDFA move.w d4,d5 ; subq.w #4,d5 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02DDFC..0x02DE04 tst.b ([$2c,a3],$1) ; bmi.b $2de12 */
            /* 0x02DE12 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02DE06..0x02DE0E tst.b ([$30,a3],$1) ; bpl.w $2d4d8 */
            return 0;                                              /* exits to 0x02D4D8 (stack untouched) */
        }
        return -1;

    case 0x0002DEA6u:                                              /* ROM 0x02DEA6 */
        push_long(m, r, 0x0002DEACu);                              /* 0x02DEA6 jsr $2add8.l */
        helper_02ADD8(m, r);
        d4w = (uint16_t)((uint16_t)r->d[0] + 0x10u);               /* 0x02DEAC..0x02DEAE move.w d0,d4 ; addi.w #$10,d4 */
        d5w = (uint16_t)(d4w - 4u);                                /* 0x02DEB2..0x02DEB4 move.w d4,d5 ; subq.w #4,d5 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {        /* 0x02DEB6..0x02DEBE tst.b ([$2c,a3],$1) ; bmi.b $2decc */
            /* 0x02DECC (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {       /* 0x02DEC0..0x02DEC8 tst.b ([$30,a3],$1) ; bpl.w $2d4d8 */
            return 0;                                              /* exits to 0x02D4D8 (stack untouched) */
        }
        return -1;

    default:
        /* 0x02DF26 / 0x02DF0E (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }
}
