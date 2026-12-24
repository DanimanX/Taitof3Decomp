/* ROM 0x0481EE: shared routine (was private in 15 files) */
#include "kk_auto.h"

/* ROM 0x0481EE: compute scaled scroll coordinates in D2 and D3 from D4 and A5-0x7EFA. */
int Kk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[4] >> 16) | (r->d[4] << 16);               /* 0x0481EE..0x0481F0 move.l d4,d0 ; swap d0 */
    uint16_t d0w = (uint16_t)d0;
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d1w;
    int32_t prod;

    if (rd16(m, a5 - 0x7EFAu) != 0u) {                             /* 0x0481F2..0x0481F6 tst.w -$7efa(a5) ; beq.b $4821a */
        d3w = (uint16_t)(-(int16_t)d3w + 0x00E0);                  /* 0x0481F8..0x0481FA neg.w d3 ; addi.w #$e0,d3 */
        d3w = (uint16_t)(d3w + d3w);                               /* 0x0481FE add.w d3,d3 */
        d1w = (uint16_t)(((uint8_t)((uint8_t)r->d[4] - 0x80u)) << 8); /* 0x048200..0x048206 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w); /* 0x048208 muls.w d1,d3 */
        d2w = (uint16_t)(d2w - rd16(m, 0x000481DEu + (int32_t)(int16_t)d0w * 2)); /* 0x04820A sub.w $481de(pc,d0.w*2),d2 */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x04820E neg.w d2 */
        d0w = (uint16_t)(r->d[4] & 0xFF00u);                       /* 0x048210..0x048212 move.w d4,d0 ; clr.b d0 */
        r->d[0] = (d0 & 0xFFFF0000u) | d0w;
        prod = (int32_t)((uint32_t)d0w * (uint32_t)d2w);           /* 0x048214 mulu.w d0,d2 */
        r->d[2] = (uint32_t)(-prod);                               /* 0x048216 neg.l d2 */
        r->a[7] += 4u;                                             /* 0x048218 rts */
        return 0;
    }

    d3w = (uint16_t)(-(int16_t)d3w - 1);                           /* 0x04821A..0x04821C neg.w d3 ; subq.w #$1,d3 */
    d3w = (uint16_t)(d3w + d3w);                                   /* 0x04821E add.w d3,d3 */
    d1w = (uint16_t)(((uint8_t)((uint8_t)r->d[4] - 0x80u)) << 8);  /* 0x048220..0x048226 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w); /* 0x048228 muls.w d1,d3 */
    d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (int32_t)(int16_t)d0w * 2)); /* 0x04822A add.w $481e6(pc,d0.w*2),d2 */
    d0w = (uint16_t)(r->d[4] & 0xFF00u);                           /* 0x04822E..0x048230 move.w d4,d0 ; clr.b d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[2] = (uint32_t)d0w * (uint32_t)d2w;                       /* 0x048232 mulu.w d0,d2 */
    r->a[7] += 4u;                                                 /* 0x048234 rts */
    return 0;
}
