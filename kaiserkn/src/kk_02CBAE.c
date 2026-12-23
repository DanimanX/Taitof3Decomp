/* ROM 0x02CBAE: roll PRNG byte and dispatch via difficulty/aggression table at 0x02CAD6 to AI attack/approach handlers (0x02CBE2/0x02CBFA/0x02CC12/0x02CCA6/0x02CD68/0x02CE2C), exiting to 0x02C068 on early exit. */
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

int Kk_02CBAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0002CAD6u;                                     /* 0x02CBB6 lea.l $2cad6(pc),a0 */
    uint16_t d0w, d1w, d4w;

    push_long(m, r, 0x0002CBB2u);                                  /* 0x02CBAE jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02CBB2 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x02CBBA..0x02CBC0 move.w $13be(a5),d1 ; asr.w #3,d1 ; andi.w #3,d1 */
    d4w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 4u);                  /* 0x02CBC4..0x02CBCA move.w $13bc(a5),d4 ; add.w d4,d4 ; add.w d4,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x02CBCC..0x02CBCE add.w d4,d1 ; add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x02CBD0 sub.w (a0,d1.w),d0 */
        int borrow = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x02CBD4 bcs.b $2cbdc */
            break;
        }
        a0 += 0x24u;                                               /* 0x02CBD6..0x02CBDA lea.l $24(a0),a0 ; bra.b $2cbd0 */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x02CBDC movea.l $20(a0),a0 */
    r->a[0] = a0;

    /* the handlers go on in one another; anything else (the yield 0x000A86, the main loop of the fighter) ends here */
    r->pc = a0;                                                    /* 0x02CBE0 jmp (a0) */
    for (;;) {
        switch (r->pc) {
        case 0x02CBE2u: if (Kk_02CBE2(m, r) < 0) return -1; break;
        case 0x02CBFAu: if (Kk_02CBFA(m, r) < 0) return -1; break;
        case 0x02CC12u:
        case 0x02CCA6u:
        case 0x02CCB6u: if (Kk_02CC12(m, r) < 0) return -1; break;
        case 0x02CD68u: if (Kk_02CD68(m, r) < 0) return -1; break;
        case 0x02CE2Cu:
        case 0x02CE8Cu:
        case 0x02CEBCu: if (Kk_02CE2C(m, r) < 0) return -1; break;
        default: return 0;
        }
    }
}
