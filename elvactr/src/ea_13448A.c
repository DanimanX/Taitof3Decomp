/* ROM 0x13448A: reset the three character/line layers before the test screen is
 * drawn: clear 0x2000 bytes at 0x612000, 0x614000 and 0x616000 (one layer
 * each), the row tables after each layer (0x62A200/0x62A400/0x62A600, 0x100
 * words of 0), the line RAM at 0x628400/0x628600 (0x100 words of 0x80) and
 * 0x624400/0x624600 (0x100 words of 0) through the three helpers at 0x006CA2,
 * 0x006CDE and 0x006D3A, and finally clear the eight word slots at
 * A5-0x7F12..A5-0x7EF6.
 *
 * Verified bit-exact against a within-frame segment capture 0x13448A..0x1344BC:
 * the routine suspends three times (TRAP #5 at 0x1344BC, 0x1344BE, 0x1344C0)
 * before the tile-map clear at 0x1344C2, and only the part before the first
 * suspension is inside one frame, so that is what the capture and this
 * translation cover.
 *
 *   13448A  jsr 0x6CA2 / jsr 0x6CDE / jsr 0x6D3A
 *   13449C  clr.w A5-0x7F12, -0x7F0E, -0x7F0A, -0x7F06, -0x7F02, -0x7EFE,
 *                  -0x7EFA, -0x7EF6
 *   1344BC  trap #5 (suspension, not translated)
 */
#include "ea_auto.h"

/* 0x006CA2: clear layer A (0x612000, 0x800 longs), its row table 0x62A200
 * (0x100 words) and four line pointers; every register is preserved
 * (movem.l saves D0 D1 A0 A1). */
static void s_006ca2(const f3mem_t *m)
{
    const uint32_t a5 = F3_A5;
    uint32_t a0, d0;

    /* 0x006CAC move.w #$7FF,D0w ; 0x006CEE move.l D1,(A0)+ / dbf D0w
     * (D1 = 0 from moveq #0 at 0x006CB0): 0x800 longs of 0 */
    for (d0 = 0x7FFu + 1u, a0 = 0x612000u; d0 != 0u; d0--) {
        wr32(m, a0, 0x0u);
        a0 += 4u;
    }
    /* 0x006CBE move.w #$FF,D0w ; 0x006CC2 move.w D1w,(A0)+ / dbf: 0x100 words */
    for (d0 = 0xFFu + 1u, a0 = 0x62A200u; d0 != 0u; d0--) {
        wr16(m, a0, 0x0000u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F0Au, 0x0000u);            /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, 0x0000u);            /* 0x006CCC */
    wr16(m, a5 - 0x7EE2u, 0x0000u);            /* 0x006CD0 */
    wr16(m, a5 - 0x7EDEu, 0x0000u);            /* 0x006CD4 */
}

/* 0x006CDE: clear layer B (0x614000, 0x800 longs), its row table 0x62A400
 * (0x100 words), the line RAM 0x628400 (0x100 words of 0x80) and 0x624400
 * (0x100 words of 0), then four line pointers; registers preserved
 * (movem.l saves D0 D1 D2 A0 A1). */
static void s_006cde(const f3mem_t *m)
{
    const uint32_t a5 = F3_A5;
    uint32_t a0, a1, d0;

    for (d0 = 0x7FFu + 1u, a0 = 0x614000u; d0 != 0u; d0--) {  /* 0x006CEE */
        wr32(m, a0, 0x0u);
        a0 += 4u;
    }
    for (d0 = 0xFFu + 1u, a0 = 0x62A400u; d0 != 0u; d0--) {   /* 0x006CFE */
        wr16(m, a0, 0x0000u);
        a0 += 2u;
    }
    /* 0x006D10 move.w #$FF,D0w ; 0x006D14 #$80,D1w ; 0x006D18 #$0,D2w ;
     * 0x006D1C move.w D1w,(A0)+ / move.w D2w,(A1)+ / dbf */
    for (d0 = 0xFFu + 1u, a0 = 0x628400u, a1 = 0x624400u; d0 != 0u; d0--) {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0x0000u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7F02u, 0x0000u);            /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, 0x0000u);            /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, 0x0000u);            /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, 0x0000u);            /* 0x006D30 */
}

/* 0x006D3A: clear layer C (0x616000, 0x800 longs), its row table 0x62A600
 * (0x100 words), 0x628600 (0x100 words of 0x80) and 0x624600 (0x100 words of
 * 0), then four line pointers; registers preserved. */
static void s_006d3a(const f3mem_t *m)
{
    const uint32_t a5 = F3_A5;
    uint32_t a0, a1, d0;

    for (d0 = 0x7FFu + 1u, a0 = 0x616000u; d0 != 0u; d0--) {  /* 0x006D4A */
        wr32(m, a0, 0x0u);
        a0 += 4u;
    }
    for (d0 = 0xFFu + 1u, a0 = 0x62A600u; d0 != 0u; d0--) {   /* 0x006D5A */
        wr16(m, a0, 0x0000u);
        a0 += 2u;
    }
    /* 0x006D6C move.w #$FF,D0w ; 0x006D70 #$80,D1w ; 0x006D74 #$0,D2w */
    for (d0 = 0xFFu + 1u, a0 = 0x628600u, a1 = 0x624600u; d0 != 0u; d0--) { /* 0x006D78 */
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0x0000u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7EFAu, 0x0000u);            /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, 0x0000u);            /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, 0x0000u);            /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, 0x0000u);            /* 0x006D8C */
}

int Ea_13448A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    push_long(m, r, 0x00134490u);              /* 0x13448A jsr 0x006CA2 */
    s_006ca2(m);
    push_long(m, r, 0x00134496u);              /* 0x134490 jsr 0x006CDE */
    s_006cde(m);
    push_long(m, r, 0x0013449Cu);              /* 0x134496 jsr 0x006D3A */
    s_006d3a(m);

    /* 0x13449C..0x1344B8: clr.w on the eight word slots */
    wr16(m, a5 - 0x7F12u, 0x0000u);
    wr16(m, a5 - 0x7F0Eu, 0x0000u);
    wr16(m, a5 - 0x7F0Au, 0x0000u);
    wr16(m, a5 - 0x7F06u, 0x0000u);
    wr16(m, a5 - 0x7F02u, 0x0000u);
    wr16(m, a5 - 0x7EFEu, 0x0000u);
    wr16(m, a5 - 0x7EFAu, 0x0000u);
    wr16(m, a5 - 0x7EF6u, 0x0000u);

    r->a[7] = sp;                              /* 0x1344BC trap #5: suspends here */
    return 0;
}
