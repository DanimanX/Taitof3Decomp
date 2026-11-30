/* ROM 0x045754: the power-up gauges under each player in play (state 2):
 * bit 2 of the player's attachment record (A5-0x7198 + 0x20p) is set and
 * four rows of 7 pips (records from A5-0x2BD2 + 0x11Ap, 10 bytes apart) show
 * the levels A5+0x266/0x25E/0x256/0x24E + p through 0x0457AE; otherwise the
 * record's bit 2 is cleared. */
#include "bb_auto.h"

/* ROM 0x0457AE: place the gauge (A1) at the player A4 + (18, -8) and fill 7
 * pips from A3: lit (0x054B3E) below the level byte (A6+D0), dim (0x065860)
 * from it on */
static void h_0457AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a4 = r->a[4], a3 = r->a[3];
    uint16_t d1, d2 = 0u;
    int i;

    wr32(m, a1 + 6u, rd32(m, a4 + 6u));        /* 0x0457AE */
    wr32(m, a1 + 6u, rd32(m, a1 + 6u) + 0x00120000u); /* 0x0457B4 */
    wr32(m, a1 + 0x0Au, rd32(m, a4 + 0x0Au));  /* 0x0457BC */
    wr32(m, a1 + 0x0Au, rd32(m, a1 + 0x0Au) + 0xFFF80000u); /* 0x0457C2 */
    d1 = rd8(m, r->a[6] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0457CA-0x0457CC */
    for (i = 6; i >= 0; i--) {                 /* 0x0457D2 moveq #6,d3 ... dbra */
        uint16_t t = (uint16_t)(d1 - d2);      /* cmp.w d2,d1 ; beq ; bpl */

        wr32(m, a3, (t != 0u && !(t & 0x8000u)) ? 0x00054B3Eu : 0x00065860u); /* 0x0457DA / 0x0457E2 */
        a3 += 0x0Au;                           /* 0x0457E8 */
        d2++;                                  /* 0x0457EC addq.l #1,d2 */
    }
    r->d[1] = d1; r->d[2] = d2; r->d[3] = 0x0000FFFFu;
    r->a[3] = a3;
    r->a[7] += 4u;                             /* 0x0457F2 rts */
}

int Bb_045754(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t lv[4] = { 0x266u, 0x25Eu, 0x256u, 0x24Eu };
    static const uint32_t ret[4] = { 0x00045782u, 0x0004578Au, 0x00045792u, 0x0004579Au };
    uint32_t a5 = r->a[5];
    int p, k;

    r->a[0] = a5 - 0x3280u;                    /* 0x045754 */
    r->a[1] = a5 - 0x7198u;                    /* 0x045758 */
    r->a[2] = a5 - 0x2BD2u;                    /* 0x04575C */
    r->a[4] = a5 - 0x36B8u;                    /* 0x045760 */
    r->d[0] = 0u;                              /* 0x045766 moveq #0,d0 */
    for (p = 1; p >= 0; p--) {                 /* 0x045764 moveq #1,d5 ... dbra */
        uint8_t st = rd8(m, r->a[0]);

        r->d[5] = (uint32_t)p;
        r->a[0] += 1u;                         /* 0x045768 cmpi.b #2,(a0)+ */
        if (st != 2u) {
            wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) & ~0x04u)); /* 0x04576E */
        } else {
            wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) | 0x04u)); /* 0x045774 */
            r->a[3] = r->a[2];                 /* 0x045778 */
            for (k = 0; k < 4; k++) {          /* 0x04577A-0x045796 */
                r->a[6] = a5 + lv[k];
                push_long(m, r, ret[k]);       /* bsr.w 0x0457AE */
                h_0457AE(m, r);
            }
        }
        r->d[0] += 1u;                         /* 0x04579A addq.l #1,d0 */
        r->a[1] += 0x20u;                      /* 0x04579C */
        r->a[2] += 0x11Au;                     /* 0x0457A0 */
        r->a[4] += 0x80u;                      /* 0x0457A4 */
    }
    r->d[5] = 0x0000FFFFu;
    r->a[7] += 4u;                             /* 0x0457AC rts */
    return 0;
}
