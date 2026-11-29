/* ROM 0x0CB3DC: stages tileset/scroll hand-over for the stage intro based on progress thresholds. */
#include "ea_auto.h"

int Ea_0CB3DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0CB3DC tst.b $1c64(a5) ; 0x0CB3E0 bmi.b $cb3f6 */
    if ((int8_t)rd8(m, a5 + 0x1C64u) >= 0) {
        /* 0x0CB3E2 cmpi.w #$238,$1bac(a5) ; 0x0CB3E8 blt.b $cb3f6 */
        if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x0238) {
            wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x80u)); /* bset #7 */
            wr16(m, a5 + 0x1BC2u, 1u);               /* 0x0CB3F0 */
        }
    }

    /* 0x0CB3F6 btst.b #$6,$1c64(a5) ; 0x0CB3FC bne.b $cb452 */
    if ((rd8(m, a5 + 0x1C64u) & 0x40u) == 0u) {
        /* 0x0CB3FE cmpi.w #$580,$1bac(a5) ; 0x0CB404 blt.b $cb452 */
        if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x0580) {
            wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x40u)); /* bset #6 */
            wr16(m, a5 + 0x1BC2u, 1u);               /* 0x0CB40C */
            wr32(m, a5 + 0x0984u, 0x0011A244u);      /* 0x0CB412 */
            wr32(m, a5 + 0x0988u, 0x0011A4B2u);      /* 0x0CB41A */
            wr32(m, a5 + 0x098Cu, 0x0011A714u);      /* 0x0CB422 */
            wr32(m, a5 + 0x0990u, 0x0011AB56u);      /* 0x0CB42A */
            wr16(m, a5 + 0x0998u, 0xFD20u);          /* 0x0CB432 */
            wr16(m, a5 + 0x099Au, 0x00B0u);          /* 0x0CB438 */
            wr16(m, a5 + 0x099Cu, 0x00FEu);          /* 0x0CB43E */
            wr16(m, a5 + 0x099Eu, 0x01F0u);          /* 0x0CB444 */
            wr32(m, a5 + 0x0994u, 0x0011CBB6u);      /* 0x0CB44A */
        }
    }

    /* 0x0CB452 btst.b #$5,$1c64(a5) ; 0x0CB458 bne.b $cb46e */
    if ((rd8(m, a5 + 0x1C64u) & 0x20u) == 0u) {
        /* 0x0CB45A cmpi.w #$878,$1bac(a5) ; 0x0CB460 blt.b $cb46e */
        if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x0878) {
            wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x20u)); /* bset #5 */
            wr16(m, a5 + 0x1BC2u, 1u);               /* 0x0CB468 */
        }
    }

    /* 0x0CB46E btst.b #$4,$1c64(a5) ; 0x0CB474 bne.b $cb4c4 (rts) */
    if ((rd8(m, a5 + 0x1C64u) & 0x10u) == 0u) {
        /* 0x0CB476 cmpi.w #$7,$1c02(a5) ; 0x0CB47C blt.b $cb4c4 */
        if ((int16_t)rd16(m, a5 + 0x1C02u) >= 7) {
            wr8(m, a5 + 0x1C64u, (uint8_t)(rd8(m, a5 + 0x1C64u) | 0x10u)); /* bset #4 */
            wr32(m, a5 + 0x0984u, 0x0011D502u);      /* 0x0CB484 */
            wr32(m, a5 + 0x0988u, 0x0011D606u);      /* 0x0CB48C */
            wr32(m, a5 + 0x098Cu, 0x0011D72Au);      /* 0x0CB494 */
            wr32(m, a5 + 0x0990u, 0x0011DACAu);      /* 0x0CB49C */
            wr16(m, a5 + 0x0998u, 0xFE70u);          /* 0x0CB4A4 */
            wr16(m, a5 + 0x099Au, 0x00B0u);          /* 0x0CB4AA */
            wr16(m, a5 + 0x099Cu, 0x0068u);          /* 0x0CB4B0 */
            wr16(m, a5 + 0x099Eu, 0x01A8u);          /* 0x0CB4B6 */
            wr32(m, a5 + 0x0994u, 0x0011EEB6u);      /* 0x0CB4BC */
        }
    }

    r->a[7] += 4u;                                   /* 0x0CB4C4 rts */
    return 0;
}
