/* ROM 0x0B4EBE: step object A0 position (+0x0C, +0x0E) by signed-magnitude 16.16 fixed-point velocity (+0x20, +0x24) with fractional accumulators (+0x28, +0x2C). */
#include "pb_auto.h"

int Pb_0B4EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B4EBE btst.b #$7, $20(a0) ; 0x0B4EC4 bne.w $b4eec */
        /* 0x0B4EC8..0x0B4EEA (no capture reaches it yet, not counted) */
        d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;     /* 0x0B4EC8..0x0B4ECC (no capture reaches it yet, not counted) */
        d1 = rd32(m, a0 + 0x28u) + d0;              /* 0x0B4ED2..0x0B4ED6 (no capture reaches it yet, not counted) */
        d0 = d1 & 0xFFFFu;                          /* 0x0B4ED8..0x0B4EDA (no capture reaches it yet, not counted) */
        wr32(m, a0 + 0x28u, d0);                    /* 0x0B4EE0 (no capture reaches it yet, not counted) */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0B4EE4 (no capture reaches it yet, not counted) */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (uint16_t)d1)); /* 0x0B4EE6..0x0B4EEA (no capture reaches it yet, not counted) */
    } else {
        d0 = rd32(m, a0 + 0x20u);                   /* 0x0B4EEC move.l $20(a0), d0 */
        d0 &= 0x7FFFFFFFu;                          /* 0x0B4EF0 andi.l #$7fffffff, d0 */
        d1 = rd32(m, a0 + 0x28u);                   /* 0x0B4EF6 move.l $28(a0), d1 */
        d0 += d1;                                   /* 0x0B4EFA add.l d1, d0 */
        d1 = d0;                                    /* 0x0B4EFC move.l d0, d1 */
        d0 &= 0xFFFFu;                              /* 0x0B4EFE andi.l #$ffff, d0 */
        wr32(m, a0 + 0x28u, d0);                    /* 0x0B4F04 move.l d0, $28(a0) */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0B4F08 swap d1 */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) - (uint16_t)d1)); /* 0x0B4F0A sub.w d1, $c(a0) */
    }

    if ((rd8(m, a0 + 0x24u) & 0x80u) == 0u) {       /* 0x0B4F0E btst.b #$7, $24(a0) ; 0x0B4F14 bne.w $b4f3c */
        /* 0x0B4F18..0x0B4F3A (no capture reaches it yet, not counted) */
        d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;     /* 0x0B4F18..0x0B4F1C (no capture reaches it yet, not counted) */
        d1 = rd32(m, a0 + 0x2Cu) + d0;              /* 0x0B4F22..0x0B4F26 (no capture reaches it yet, not counted) */
        d0 = d1 & 0xFFFFu;                          /* 0x0B4F28..0x0B4F2A (no capture reaches it yet, not counted) */
        wr32(m, a0 + 0x2Cu, d0);                    /* 0x0B4F30 (no capture reaches it yet, not counted) */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0B4F34 (no capture reaches it yet, not counted) */
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)d1)); /* 0x0B4F36..0x0B4F3A (no capture reaches it yet, not counted) */
    } else {
        d0 = rd32(m, a0 + 0x24u);                   /* 0x0B4F3C move.l $24(a0), d0 */
        d0 &= 0x7FFFFFFFu;                          /* 0x0B4F40 andi.l #$7fffffff, d0 */
        d1 = rd32(m, a0 + 0x2Cu);                   /* 0x0B4F46 move.l $2c(a0), d1 */
        d0 += d1;                                   /* 0x0B4F4A add.l d1, d0 */
        d1 = d0;                                    /* 0x0B4F4C move.l d0, d1 */
        d0 &= 0xFFFFu;                              /* 0x0B4F4E andi.l #$ffff, d0 */
        wr32(m, a0 + 0x2Cu, d0);                    /* 0x0B4F54 move.l d0, $2c(a0) */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0B4F58 swap d1 */
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) - (uint16_t)d1)); /* 0x0B4F5A sub.w d1, $e(a0) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0B4F5E rts */
    return 0;
}
