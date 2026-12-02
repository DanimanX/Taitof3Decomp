/* ROM 0x042C46: initialize a player-shot bubble slot (A6, index D7) from shooter A0. */
#include "bb_auto.h"

int Bb_042C46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w, d1w, quot, rem;
    uint32_t d1, d2;

    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x40u);                           /* 0x042C46 bset #6,$1(a6) */
    wr32(m, a6 + 0x38u, 0x044DC4u);                                      /* 0x042C4C move.l #$44dc4,$38(a6) */
    wr32(m, a6 + 0x30u, a0);                                             /* 0x042C54 move.l a0,$30(a6) */
    wr8(m, a6 + 0x2Bu, 0u);                                              /* 0x042C58 move.b #0,$2b(a6) */
    d0w = rd16(m, a0 + 0x6Eu);                                           /* 0x042C5E move.w $6e(a0),d0 */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x042DFEu + (int32_t)(int16_t)d0w));       /* 0x042C62 */
    d0w = rd16(m, a0 + 0x7Au);                                           /* 0x042C6C move.w $7a(a0),d0 */
    d1 = rd8(m, a5 + 0x25Eu + (int32_t)(int16_t)d0w);                    /* 0x042C70-0x042C72 */
    d2 = rd8(m, a5 + 0x256u + (int32_t)(int16_t)d0w);                    /* 0x042C78-0x042C7A */
    d1 = rd16(m, 0x01A0ECu + (int32_t)(int16_t)d1 * 2);                  /* 0x042C80 */
    d2 = rd32(m, 0x01A0CCu + (int32_t)(int16_t)d2 * 4);                  /* 0x042C88 */
    r->d[0] = d2;                                                        /* 0x042C90 move.l d2,d0 */
    d1 <<= 8;                                                            /* 0x042C92 lsl.l #8,d1 */
    d2 >>= 8;                                                            /* 0x042C94 lsr.l #8,d2 */
    quot = (uint16_t)(d1 / (uint16_t)d2);                                /* 0x042C96 divu.w d2,d1 */
    rem = (uint16_t)(d1 % (uint16_t)d2);
    d1 = ((uint32_t)rem << 16) | quot;
    wr8(m, a5 + 0x402u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x042C98 */
    wr8(m, a5 + 0x403u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x042C9E */
    wr8(m, a6 + 0x29u, 0xF3u);                                           /* 0x042CA4 */
    d1 = rd8(m, a6 + 0x14u);                                             /* 0x042CAA-0x042CAC */
    if ((uint8_t)d1 != 3u) {                                             /* 0x042CB0-0x042CB4 */
        /* 0x042CB6 (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(((uint16_t)d1 << 2) + rd16(m, a0 + 0x6Eu));
        d1 = (d1 & 0xFFFF0000u) | d1w;
        r->d[0] = rd32(m, 0x04231Eu + (int32_t)(int16_t)d1w * 8);
        d2 = rd32(m, 0x042322u + (int32_t)(int16_t)d1w * 8);
        wr8(m, a5 + 0x402u + (uint32_t)d7_off, rd8(m, 0x042C66u + (int32_t)(int16_t)d1w));
        wr8(m, a5 + 0x403u + (uint32_t)d7_off, rd8(m, a5 + 0x402u + (uint32_t)d7_off));
    }
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                                       /* 0x042CDC rts */
    return 0;
}
