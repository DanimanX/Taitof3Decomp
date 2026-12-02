/* ROM 0x042DB6: initialize a special item-bubble slot (A6, index D7) and register it in A5+0x35C. */
#include "bb_auto.h"

int Bb_042DB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w;
    uint32_t idx;

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);                           /* 0x042DB6 bset #6,$2(a6) */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);                           /* 0x042DBC bset #5,$1(a6) */
    wr32(m, a6 + 0x38u, 0x044DF6u);                                      /* 0x042DC2 */
    wr8(m, a6 + 0x2Bu, 1u);                                              /* 0x042DCA */
    d0w = rd16(m, sp + 0x42u);                                           /* 0x042DD0 */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x042DFEu + (int32_t)(int16_t)d0w));       /* 0x042DD4 */
    wr16(m, a5 + 0x402u + (uint32_t)d7_off, rd16(m, a5 + 0x1CCu));       /* 0x042DDA */
    d0w = rd16(m, sp + 0x44u);                                           /* 0x042DE2 */
    wr8(m, a6 + 0x29u, (uint8_t)d0w);                                    /* 0x042DE6 */
    idx = rd16(m, a5 + 0x36Cu) & 3u;                                     /* 0x042DEA bfextu $36c(a5){14:2},d0 */
    wr16(m, a5 + 0x36Cu, (uint16_t)(rd16(m, a5 + 0x36Cu) + 1u));         /* 0x042DF0 */
    wr32(m, a5 + 0x35Cu + idx * 4u, a6);                                 /* 0x042DF4 */
    r->d[0] = idx;
    r->d[2] = 0u;                                                        /* 0x042DFA moveq #0,d2 */
    r->a[7] += 4u;                                                       /* 0x042DFC rts */
    return 0;
}
