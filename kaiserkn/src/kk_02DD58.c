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

int Kk_02DD58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0002DC80u;                                     /* 0x02DD60 lea.l $2dc80(pc),a0 */
    uint16_t d0w, d1w, d4w;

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

    /* the handlers go on in one another; anything else (the yield 0x000A86, the main loop of the fighter) ends here */
    r->pc = a0;                                                    /* 0x02DD8A jmp (a0) */
    for (;;) {
        switch (r->pc) {
        case 0x02DD8Cu: if (Kk_02DD8C(m, r) < 0) return -1; break;
        case 0x02DDBEu: if (Kk_02DDBE(m, r) < 0) return -1; break;
        case 0x02DDF0u: if (Kk_02DDF0(m, r) < 0) return -1; break;
        case 0x02DEA6u:
        case 0x02DF0Eu: if (Kk_02DEA6(m, r) < 0) return -1; break;
        case 0x02DF26u: if (Kk_02DF26(m, r) < 0) return -1; break;
        default: return 0;
        }
    }
}
