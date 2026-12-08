/* ROM 0x0ABAF4: build four 8.16 scale factors in D0-D3 from the two video-mix
 * bytes at 0x4000D0/0x4000D2 (the low-bit half goes through D1/D3, mode chosen
 * by the byte at 0x4022AF), used for the rotated/flipped sprite matrices. */
#include "gl_auto.h"

int Gl_0ABAF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b0, b2;

    r->d[0] = 0u;                               /* 0x0ABAF4 moveq #$0,d0 */
    r->d[2] = 0u;                               /* 0x0ABAF6 moveq #$0,d2 */

    if (rd8(m, a5 - 0x5D51u) == 0u) {           /* 0x0ABAF8 tst.b -$5d51(a5); $71/$AF/$AB branch 0x0ABB00..0x0ABB34 (no capture reaches it yet, not counted) */
        b0 = rd8(m, 0x4000D0u);
        r->d[1] = 0xFEu;                        /* 0x0ABB00 move.l #$fe,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(0xFEu & b0); /* 0x0ABB06 and.b */
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 0x71; /* 0x0ABB0C muls.w */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0; /* 0x0ABB10 move.b $4000d0.l,d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 0xAF; /* 0x0ABB16 */
        b2 = rd8(m, 0x4000D2u);
        r->d[3] = 0xFEu;                        /* 0x0ABB1A move.l #$fe,d3 */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(0xFEu & b2); /* 0x0ABB20 */
        r->d[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 0x71; /* 0x0ABB26 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b2; /* 0x0ABB2A move.b $4000d2.l,d2 */
        r->d[2] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 0xAB; /* 0x0ABB30 */
        /* 0x0ABB34 jmp $abb6e */
    } else {
        b0 = rd8(m, 0x4000D0u);                 /* 0x0ABB3A move.l #$fe,d1 */
        r->d[1] = 0xFEu;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(0xFEu & b0); /* 0x0ABB40 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * (int16_t)0xFF8F; /* 0x0ABB46 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0; /* 0x0ABB4A */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * (int16_t)0xFF51; /* 0x0ABB50 */
        b2 = rd8(m, 0x4000D2u);                 /* 0x0ABB54 move.l #$fe,d3 */
        r->d[3] = 0xFEu;
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(0xFEu & b2); /* 0x0ABB5A */
        r->d[3] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * (int16_t)0xFF8F; /* 0x0ABB60 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b2; /* 0x0ABB64 */
        r->d[2] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * (int16_t)0xFF55; /* 0x0ABB6A */
    }

    r->d[0] <<= 8;                              /* 0x0ABB6E lsl.l #$8,d0 */
    r->d[1] <<= 8;                              /* 0x0ABB70 lsl.l #$8,d1 */
    r->d[2] <<= 8;                              /* 0x0ABB72 lsl.l #$8,d2 */
    r->d[3] <<= 8;                              /* 0x0ABB74 lsl.l #$8,d3 */
    r->a[7] += 4u;                              /* 0x0ABB76 rts */
    return 0;
}
