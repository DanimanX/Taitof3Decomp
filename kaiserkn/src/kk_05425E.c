/* ROM 0x05425E: test active/edge flags on A0 bits 4-6 and A1 bits 0-2; set bit 7 of A5+0x6317 if any bit is set in byte 0 and clear in byte 1. */
#include "kk_auto.h"

int Kk_05425E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int hit = 0;

    r->a[7] = sp - 32u;                                            /* 0x05425E movem.l d0-d2/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

    d0w = 2u;                                                      /* 0x054262 move.w #$2,d0 */
    d1w = 4u;                                                      /* 0x054266 move.w #$4,d1 */
    do {
        uint8_t mask = (uint8_t)(1u << (d1w & 7u));
        if ((rd8(m, a0) & mask) != 0u && (rd8(m, a0 + 1u) & mask) == 0u) { /* 0x05426A..0x054272 */
            hit = 1;
            break;
        }
        d1w = (uint16_t)(d1w + 1u);                                /* 0x054274 addq.w #$1,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x054276 dbra d0,$5426a */
    } while (d0w != 0xFFFFu);

    if (!hit) {
        d0w = 2u;                                                  /* 0x05427A move.w #$2,d0 */
        d1w = 0u;                                                  /* 0x05427E move.w #$0,d1 */
        do {
            uint8_t mask = (uint8_t)(1u << (d1w & 7u));
            if ((rd8(m, a1) & mask) != 0u && (rd8(m, a1 + 1u) & mask) == 0u) { /* 0x054282..0x05428A */
                hit = 1;
                break;
            }
            d1w = (uint16_t)(d1w + 1u);                            /* 0x05428C addq.w #$1,d1 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x05428E dbra d0,$54282 */
        } while (d0w != 0xFFFFu);
    }

    if (hit) {
        wr8(m, a5 + 0x6317u, rd8(m, a5 + 0x6317u) | 0x80u);        /* 0x054296 bset.b #$7,$6317(a5) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05429C movem.l (a7)+,d0-d2/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                             /* 0x0542A0 rts */
    return 0;
}
