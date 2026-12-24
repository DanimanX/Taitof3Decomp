/* ROM 0x048246: queue a DMA fill of the 0xE0 zoom words of layer D4>>16 (line RAM pointer table 0x048236) with D4.w. */
#include "kk_auto.h"

int Kk_048246(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = r->d[4];                                              /* 0x048246 move.l d4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x048248 swap d0 */
    r->a[1] = rd32(m, 0x00048236u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x04824A movea.l $48236(pc, d0.w*4), a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x04824E adda.w -$7ef8(a5), a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                 /* 0x048252 move.w d4, d1 */
    if ((uint16_t)r->d[0] == 0x0001u) {                             /* 0x048254..0x048258 cmpi.w #$1, d0 ; beq.b $4826a */
        r->d[0] = 0x000100DFu;                                      /* 0x04826A move.l #$100df, d0 */
        return Kk_002D10(m, r);                                     /* 0x048270 jmp $2d10.w */
    }
    if ((uint16_t)r->d[0] == 0x0003u) {                             /* 0x04825A..0x04825E cmpi.w #$3, d0 ; beq.b $48274 */
        r->d[0] = 0x000100DFu;                                      /* 0x048274 move.l #$100df, d0 */
        return Kk_002D1E(m, r);                                     /* 0x04827A jmp $2d1e.w */
    }
    r->d[0] = 0x000100DFu;                                          /* 0x048260 move.l #$100df, d0 */
    return Kk_002CCE(m, r);                                        /* 0x048266 jmp $2cce.w */
}
