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
    uint32_t a3 = r->a[3];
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

    switch (a0) {                                                  /* 0x02CBE0 jmp (a0) */
    case 0x0002CBE2u:                                              /* ROM 0x02CBE2 */
    case 0x0002CBFAu:                                              /* ROM 0x02CBFA */
    case 0x0002CCA6u:                                              /* ROM 0x02CCA6 */
    case 0x0002CD68u:                                              /* ROM 0x02CD68 */
        if ((int32_t)r->d[6] >= 0) {                               /* 0x02CBE2/0x02CBFA/0x02CCA6/0x02CD68 tst.l d6 ; bpl.w $2c068 */
            { r->pc = 0x02C068u; return 0; }                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02CBE8/0x02CC00/0x02CCAC/0x02CD6E (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;

    case 0x0002CC12u:                                              /* ROM 0x02CC12 */
        r->d[0] = 4u;                                              /* 0x02CC12 moveq #$4,d0 */
        if ((uint16_t)r->d[2] <= 0x0085u) {                        /* 0x02CC14..0x02CC18 cmpi.w #$85,d2 ; bls.b $2cc1e */
            /* 0x02CC1E (no capture reaches it yet, not counted) */
            if ((uint16_t)r->d[2] <= 0x0070u) {                    /* 0x02CC1E..0x02CC22 cmpi.w #$70,d2 ; bhi.b $2cc74 */
                r->d[0] = 6u;                                      /* 0x02CC24 moveq #$6,d0 */
            }
            return -1;                                             /* 0x02CC74 -> 0x02AA50 -> 0x000A86 */
        }
        r->d[0] = 5u;                                              /* 0x02CC1A moveq #$5,d0 */
        if ((int16_t)(uint16_t)r->d[3] > 0x0048) {                 /* 0x02CC28..0x02CC2C cmpi.w #$48,d3 ; bgt.b $2cc74 */
            /* 0x02CC74 (no capture reaches it yet, not counted) -> 0x02AA50 -> 0x000A86 */
            return -1;
        }
        if ((int32_t)rd32(m, a3 + 0x3Cu) >= 0) {                   /* 0x02CC2E..0x02CC32 tst.l $3c(a3) ; bpl.b $2cc74 */
            /* 0x02CC74 (no capture reaches it yet, not counted) -> 0x02AA50 -> 0x000A86 */
            return -1;
        }
        if ((int32_t)r->d[6] >= 0) {                               /* 0x02CC34..0x02CC36 tst.l d6 ; bpl.w $2c068 */
            { r->pc = 0x02C068u; return 0; }                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02CC3A (no capture reaches it yet, not counted) */
        return -1;

    case 0x0002CE2Cu:                                              /* ROM 0x02CE2C */
        if (rd16(m, a3 + 0x34u) == 0u) {                           /* 0x02CE2C..0x02CE30 tst.w $34(a3) ; beq.b $2ce96 */
            int16_t d3s = (int16_t)(uint16_t)r->d[3];
            if (d3s >= 0x0035 && d3s <= 0x0050) {                  /* 0x02CE96..0x02CEA0 cmpi.w #$35,d3 ; blt ; cmpi.w #$50,d3 ; bgt */
                /* 0x02CEA2 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x000A86 */
                return -1;
            }
            if ((int32_t)r->d[6] >= 0) {                           /* 0x02CEB0..0x02CEB2 tst.l d6 ; bpl.w $2c068 */
                { r->pc = 0x02C068u; return 0; }                                          /* exits to 0x02C068 (stack untouched) */
            }
            /* 0x02CEB6 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
            return -1;
        }
        if ((int32_t)r->d[6] >= 0) {                               /* 0x02CE32..0x02CE34 tst.l d6 ; bpl.w $2ce64 */
            if ((uint16_t)r->d[2] > 0x0044u) {                     /* 0x02CE64..0x02CE68 cmpi.w #$44,d2 ; bhi.w $2c068 */
                { r->pc = 0x02C068u; return 0; }                                          /* exits to 0x02C068 (stack untouched) */
            }
            /* 0x02CE6C (no capture reaches it yet, not counted) -> 0x02A902 -> 0x000A86 */
            return -1;
        }
        /* 0x02CE38 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 */
        return -1;

    default:
        return -1;
    }
}
