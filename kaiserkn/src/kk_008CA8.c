/* ROM 0x008CA8: test menu: switch test of the F3 system: coins, services, tilt and the switches of four players; never ends. */
#include "kk_auto.h"
int Kk_0091A2(const f3mem_t *m, f3regs_t *r);
int Kk_0091D4(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_008CA8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00919Cu: goto L_00919C;
    default: break;
    }
    CALL(Kk_002640, 0x002640u, 0x008CACu);                           /* 0x008CA8 jsr $2640.w */
    CALL(Kk_000306, 0x000306u, 0x008CB0u);                           /* 0x008CAC jsr $306.w */
    wr8(m, r->a[5] - 0x7EF5u, 0u);                                   /* 0x008CB0 clr.b -$7ef5(a5) */
    r->d[6] = set_word(r->d[6], 0x8F00u);                            /* 0x008CB4 move.w #$8f00, d6 */
    r->a[0] = 0x61CECEu;                                             /* 0x008CB8 lea.l $61cece.l, a0 */
    print_text(m, r, 0x008CC2u);                              /* DATA 0x008CC2-0x008CE5: inline text "TAITO F3 PACKAGE SYSTEM SWITCH TEST" read by 0x0022B2 */ /* 0x008CBE jsr $22b2.w */
    r->a[0] = 0x61C9D0u;                                             /* 0x008CE6 lea.l $61c9d0.l, a0 */
    print_text(m, r, 0x008CF0u);                              /* DATA 0x008CF0-0x008D15: inline text "1P-CONT   2P-CONT   3P-CONT   4P-CONT" read by 0x0022B2 */ /* 0x008CEC jsr $22b2.w */
    r->a[0] = 0x61C142u;                                             /* 0x008D16 lea.l $61c142.l, a0 */
    print_text(m, r, 0x008D20u);                              /* DATA 0x008D20-0x008D3B: inline text "PUSH TEST SW TO RETURN MENU" read by 0x0022B2 */ /* 0x008D1C jsr $22b2.w */
L_008D3C:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, 0x4A0001u)));       /* 0x008D3C move.b $4a0001.l, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xF0u));         /* 0x008D42 andi.b #$f0, d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x4A0002u)));       /* 0x008D46 move.b $4a0002.l, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xFu));          /* 0x008D4C andi.b #$f, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] | r->d[0]));       /* 0x008D50 or.b d0, d1 */
    r->a[0] = 0x61CD40u;                                             /* 0x008D52 lea.l $61cd40.l, a0 */
    print_text(m, r, 0x008D5Cu);                              /* DATA 0x008D5C-0x008D63: inline text "COIN-A" read by 0x0022B2 */ /* 0x008D58 jsr $22b2.w */
    r->sr = (r->d[1] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008D64 btst.b #$4, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008D6Cu);                           /* 0x008D68 bsr.w $91a2.l */
    r->a[0] = 0x61CD28u;                                             /* 0x008D6C lea.l $61cd28.l, a0 */
    print_text(m, r, 0x008D76u);                              /* DATA 0x008D76-0x008D7D: inline text "COIN-B" read by 0x0022B2 */ /* 0x008D72 jsr $22b2.w */
    r->sr = (r->d[1] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008D7E btst.b #$5, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008D86u);                           /* 0x008D82 bsr.w $91a2.l */
    r->a[0] = 0x61CCC0u;                                             /* 0x008D86 lea.l $61ccc0.l, a0 */
    print_text(m, r, 0x008D90u);                              /* DATA 0x008D90-0x008D97: inline text "COIN-C" read by 0x0022B2 */ /* 0x008D8C jsr $22b2.w */
    r->sr = (r->d[1] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008D98 btst.b #$6, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008DA0u);                           /* 0x008D9C bsr.w $91a2.l */
    r->a[0] = 0x61CCA8u;                                             /* 0x008DA0 lea.l $61cca8.l, a0 */
    print_text(m, r, 0x008DAAu);                              /* DATA 0x008DAA-0x008DB1: inline text "COIN-D" read by 0x0022B2 */ /* 0x008DA6 jsr $22b2.w */
    r->sr = (r->d[1] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008DB2 btst.b #$7, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008DBAu);                           /* 0x008DB6 bsr.w $91a2.l */
    r->a[0] = 0x61CBC6u;                                             /* 0x008DBA lea.l $61cbc6.l, a0 */
    print_text(m, r, 0x008DC4u);                              /* DATA 0x008DC4-0x008DCD: inline text "SERVICE 1" read by 0x0022B2 */ /* 0x008DC0 jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008DCE btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008DD6u);                           /* 0x008DD2 bsr.w $91a2.l */
    r->a[0] = 0x61CB46u;                                             /* 0x008DD6 lea.l $61cb46.l, a0 */
    print_text(m, r, 0x008DE0u);                              /* DATA 0x008DE0-0x008DE9: inline text "SERVICE 3" read by 0x0022B2 */ /* 0x008DDC jsr $22b2.w */
    r->sr = (r->d[1] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008DEA btst.b #$2, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008DF2u);                           /* 0x008DEE bsr.w $91a2.l */
    r->a[0] = 0x61CB28u;                                             /* 0x008DF2 lea.l $61cb28.l, a0 */
    print_text(m, r, 0x008DFCu);                              /* DATA 0x008DFC-0x008E05: inline text "SERVICE 4" read by 0x0022B2 */ /* 0x008DF8 jsr $22b2.w */
    r->sr = (r->d[1] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008E06 btst.b #$3, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008E0Eu);                           /* 0x008E0A bsr.w $91a2.l */
    r->a[0] = 0x61CB9Eu;                                             /* 0x008E0E lea.l $61cb9e.l, a0 */
    print_text(m, r, 0x008E18u);                              /* DATA 0x008E18-0x008E1D: inline text "TILT" read by 0x0022B2 */ /* 0x008E14 jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008E1E btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008E26u);                           /* 0x008E22 bsr.w $91a2.l */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x138Au));         /* 0x008E26 move.w $138a(a5), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] + 0x138Cu));         /* 0x008E2A move.w $138c(a5), d2 */
    r->a[0] = 0x61C8D0u;                                             /* 0x008E2E lea.l $61c8d0.l, a0 */
    r->a[2] = 0x4A0004u;                                             /* 0x008E34 lea.l $4a0004.l, a2 */
    r->d[3] = 0u;                                                    /* 0x008E3A moveq #$0, d3 */
    print_text(m, r, 0x008E40u);                              /* DATA 0x008E40-0x008E45: inline text "SLCT" read by 0x0022B2 */ /* 0x008E3C jsr $22b2.w */
    r->sr = (r->d[1] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008E46 btst.b #$7, d1 */
    CALL(Kk_0091D4, 0x0091D4u, 0x008E4Eu);                           /* 0x008E4A bsr.w $91d4.l */
    r->a[0] = 0x61C8BCu;                                             /* 0x008E4E lea.l $61c8bc.l, a0 */
    r->a[2] = 0x4A0004u;                                             /* 0x008E54 lea.l $4a0004.l, a2 */
    r->d[3] = 1u;                                                    /* 0x008E5A moveq #$1, d3 */
    print_text(m, r, 0x008E60u);                              /* DATA 0x008E60-0x008E65: inline text "SLCT" read by 0x0022B2 */ /* 0x008E5C jsr $22b2.w */
    r->sr = (r->d[2] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008E66 btst.b #$7, d2 */
    CALL(Kk_0091D4, 0x0091D4u, 0x008E6Eu);                           /* 0x008E6A bsr.w $91d4.l */
    r->a[0] = 0x61C7D0u;                                             /* 0x008E6E lea.l $61c7d0.l, a0 */
    print_text(m, r, 0x008E78u);                              /* DATA 0x008E78-0x008E7D: inline text "SW 1" read by 0x0022B2 */ /* 0x008E74 jsr $22b2.w */
    r->sr = (r->d[1] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008E7E btst.b #$4, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008E86u);                           /* 0x008E82 bsr.w $91a2.l */
    r->a[0] = 0x61C750u;                                             /* 0x008E86 lea.l $61c750.l, a0 */
    print_text(m, r, 0x008E90u);                              /* DATA 0x008E90-0x008E95: inline text "   2" read by 0x0022B2 */ /* 0x008E8C jsr $22b2.w */
    r->sr = (r->d[1] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008E96 btst.b #$5, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008E9Eu);                           /* 0x008E9A bsr.w $91a2.l */
    r->a[0] = 0x61C6D0u;                                             /* 0x008E9E lea.l $61c6d0.l, a0 */
    print_text(m, r, 0x008EA8u);                              /* DATA 0x008EA8-0x008EAD: inline text "   3" read by 0x0022B2 */ /* 0x008EA4 jsr $22b2.w */
    r->sr = (r->d[1] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008EAE btst.b #$6, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008EB6u);                           /* 0x008EB2 bsr.w $91a2.l */
    r->a[0] = 0x61C5D0u;                                             /* 0x008EB6 lea.l $61c5d0.l, a0 */
    print_text(m, r, 0x008EC0u);                              /* DATA 0x008EC0-0x008EC5: inline text "LH U" read by 0x0022B2 */ /* 0x008EBC jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008EC6 btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008ECEu);                           /* 0x008ECA bsr.w $91a2.l */
    r->a[0] = 0x61C550u;                                             /* 0x008ECE lea.l $61c550.l, a0 */
    print_text(m, r, 0x008ED8u);                              /* DATA 0x008ED8-0x008EDD: inline text "   D" read by 0x0022B2 */ /* 0x008ED4 jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008EDE btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008EE6u);                           /* 0x008EE2 bsr.w $91a2.l */
    r->a[0] = 0x61C4D0u;                                             /* 0x008EE6 lea.l $61c4d0.l, a0 */
    print_text(m, r, 0x008EF0u);                              /* DATA 0x008EF0-0x008EF5: inline text "   L" read by 0x0022B2 */ /* 0x008EEC jsr $22b2.w */
    r->sr = (r->d[1] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008EF6 btst.b #$2, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008EFEu);                           /* 0x008EFA bsr.w $91a2.l */
    r->a[0] = 0x61C450u;                                             /* 0x008EFE lea.l $61c450.l, a0 */
    print_text(m, r, 0x008F08u);                              /* DATA 0x008F08-0x008F0D: inline text "   R" read by 0x0022B2 */ /* 0x008F04 jsr $22b2.w */
    r->sr = (r->d[1] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008F0E btst.b #$3, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008F16u);                           /* 0x008F12 bsr.w $91a2.l */
    r->a[0] = 0x61C7BCu;                                             /* 0x008F16 lea.l $61c7bc.l, a0 */
    print_text(m, r, 0x008F20u);                              /* DATA 0x008F20-0x008F25: inline text "SW 1" read by 0x0022B2 */ /* 0x008F1C jsr $22b2.w */
    r->sr = (r->d[2] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008F26 btst.b #$4, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008F2Eu);                           /* 0x008F2A bsr.w $91a2.l */
    r->a[0] = 0x61C73Cu;                                             /* 0x008F2E lea.l $61c73c.l, a0 */
    print_text(m, r, 0x008F38u);                              /* DATA 0x008F38-0x008F3D: inline text "   2" read by 0x0022B2 */ /* 0x008F34 jsr $22b2.w */
    r->sr = (r->d[2] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008F3E btst.b #$5, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008F46u);                           /* 0x008F42 bsr.w $91a2.l */
    r->a[0] = 0x61C6BCu;                                             /* 0x008F46 lea.l $61c6bc.l, a0 */
    print_text(m, r, 0x008F50u);                              /* DATA 0x008F50-0x008F55: inline text "   3" read by 0x0022B2 */ /* 0x008F4C jsr $22b2.w */
    r->sr = (r->d[2] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008F56 btst.b #$6, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008F5Eu);                           /* 0x008F5A bsr.w $91a2.l */
    r->a[0] = 0x61C5BCu;                                             /* 0x008F5E lea.l $61c5bc.l, a0 */
    print_text(m, r, 0x008F68u);                              /* DATA 0x008F68-0x008F6D: inline text "LH U" read by 0x0022B2 */ /* 0x008F64 jsr $22b2.w */
    r->sr = (r->d[2] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008F6E btst.b #$0, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008F76u);                           /* 0x008F72 bsr.w $91a2.l */
    r->a[0] = 0x61C53Cu;                                             /* 0x008F76 lea.l $61c53c.l, a0 */
    print_text(m, r, 0x008F80u);                              /* DATA 0x008F80-0x008F85: inline text "   D" read by 0x0022B2 */ /* 0x008F7C jsr $22b2.w */
    r->sr = (r->d[2] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008F86 btst.b #$1, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008F8Eu);                           /* 0x008F8A bsr.w $91a2.l */
    r->a[0] = 0x61C4BCu;                                             /* 0x008F8E lea.l $61c4bc.l, a0 */
    print_text(m, r, 0x008F98u);                              /* DATA 0x008F98-0x008F9D: inline text "   L" read by 0x0022B2 */ /* 0x008F94 jsr $22b2.w */
    r->sr = (r->d[2] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008F9E btst.b #$2, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008FA6u);                           /* 0x008FA2 bsr.w $91a2.l */
    r->a[0] = 0x61C43Cu;                                             /* 0x008FA6 lea.l $61c43c.l, a0 */
    print_text(m, r, 0x008FB0u);                              /* DATA 0x008FB0-0x008FB5: inline text "   R" read by 0x0022B2 */ /* 0x008FAC jsr $22b2.w */
    r->sr = (r->d[2] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008FB6 btst.b #$3, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008FBEu);                           /* 0x008FBA bsr.w $91a2.l */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x1392u));         /* 0x008FBE move.w $1392(a5), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] + 0x1394u));         /* 0x008FC2 move.w $1394(a5), d2 */
    r->a[0] = 0x61C8A8u;                                             /* 0x008FC6 lea.l $61c8a8.l, a0 */
    r->a[2] = 0x4A0014u;                                             /* 0x008FCC lea.l $4a0014.l, a2 */
    r->d[3] = 0u;                                                    /* 0x008FD2 moveq #$0, d3 */
    print_text(m, r, 0x008FD8u);                              /* DATA 0x008FD8-0x008FDD: inline text "SLCT" read by 0x0022B2 */ /* 0x008FD4 jsr $22b2.w */
    r->sr = (r->d[1] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008FDE btst.b #$7, d1 */
    CALL(Kk_0091D4, 0x0091D4u, 0x008FE6u);                           /* 0x008FE2 bsr.w $91d4.l */
    r->a[0] = 0x61C894u;                                             /* 0x008FE6 lea.l $61c894.l, a0 */
    r->a[2] = 0x4A0014u;                                             /* 0x008FEC lea.l $4a0014.l, a2 */
    r->d[3] = 1u;                                                    /* 0x008FF2 moveq #$1, d3 */
    print_text(m, r, 0x008FF8u);                              /* DATA 0x008FF8-0x008FFD: inline text "SLCT" read by 0x0022B2 */ /* 0x008FF4 jsr $22b2.w */
    r->sr = (r->d[2] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008FFE btst.b #$7, d2 */
    CALL(Kk_0091D4, 0x0091D4u, 0x009006u);                           /* 0x009002 bsr.w $91d4.l */
    r->a[0] = 0x61C7A8u;                                             /* 0x009006 lea.l $61c7a8.l, a0 */
    print_text(m, r, 0x009010u);                              /* DATA 0x009010-0x009015: inline text "SW 1" read by 0x0022B2 */ /* 0x00900C jsr $22b2.w */
    r->sr = (r->d[1] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x009016 btst.b #$4, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x00901Eu);                           /* 0x00901A bsr.w $91a2.l */
    r->a[0] = 0x61C728u;                                             /* 0x00901E lea.l $61c728.l, a0 */
    print_text(m, r, 0x009028u);                              /* DATA 0x009028-0x00902D: inline text "   2" read by 0x0022B2 */ /* 0x009024 jsr $22b2.w */
    r->sr = (r->d[1] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x00902E btst.b #$5, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009036u);                           /* 0x009032 bsr.w $91a2.l */
    r->a[0] = 0x61C6A8u;                                             /* 0x009036 lea.l $61c6a8.l, a0 */
    print_text(m, r, 0x009040u);                              /* DATA 0x009040-0x009045: inline text "   3" read by 0x0022B2 */ /* 0x00903C jsr $22b2.w */
    r->sr = (r->d[1] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x009046 btst.b #$6, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x00904Eu);                           /* 0x00904A bsr.w $91a2.l */
    r->a[0] = 0x61C5A8u;                                             /* 0x00904E lea.l $61c5a8.l, a0 */
    print_text(m, r, 0x009058u);                              /* DATA 0x009058-0x00905D: inline text "LH U" read by 0x0022B2 */ /* 0x009054 jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x00905E btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009066u);                           /* 0x009062 bsr.w $91a2.l */
    r->a[0] = 0x61C528u;                                             /* 0x009066 lea.l $61c528.l, a0 */
    print_text(m, r, 0x009070u);                              /* DATA 0x009070-0x009075: inline text "   D" read by 0x0022B2 */ /* 0x00906C jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x009076 btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x00907Eu);                           /* 0x00907A bsr.w $91a2.l */
    r->a[0] = 0x61C4A8u;                                             /* 0x00907E lea.l $61c4a8.l, a0 */
    print_text(m, r, 0x009088u);                              /* DATA 0x009088-0x00908D: inline text "   L" read by 0x0022B2 */ /* 0x009084 jsr $22b2.w */
    r->sr = (r->d[1] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x00908E btst.b #$2, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009096u);                           /* 0x009092 bsr.w $91a2.l */
    r->a[0] = 0x61C428u;                                             /* 0x009096 lea.l $61c428.l, a0 */
    print_text(m, r, 0x0090A0u);                              /* DATA 0x0090A0-0x0090A5: inline text "   R" read by 0x0022B2 */ /* 0x00909C jsr $22b2.w */
    r->sr = (r->d[1] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x0090A6 btst.b #$3, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x0090AEu);                           /* 0x0090AA bsr.w $91a2.l */
    r->a[0] = 0x61C794u;                                             /* 0x0090AE lea.l $61c794.l, a0 */
    print_text(m, r, 0x0090B8u);                              /* DATA 0x0090B8-0x0090BD: inline text "SW 1" read by 0x0022B2 */ /* 0x0090B4 jsr $22b2.w */
    r->sr = (r->d[2] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x0090BE btst.b #$4, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x0090C6u);                           /* 0x0090C2 bsr.w $91a2.l */
    r->a[0] = 0x61C714u;                                             /* 0x0090C6 lea.l $61c714.l, a0 */
    print_text(m, r, 0x0090D0u);                              /* DATA 0x0090D0-0x0090D5: inline text "   2" read by 0x0022B2 */ /* 0x0090CC jsr $22b2.w */
    r->sr = (r->d[2] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x0090D6 btst.b #$5, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x0090DEu);                           /* 0x0090DA bsr.w $91a2.l */
    r->a[0] = 0x61C694u;                                             /* 0x0090DE lea.l $61c694.l, a0 */
    print_text(m, r, 0x0090E8u);                              /* DATA 0x0090E8-0x0090ED: inline text "   3" read by 0x0022B2 */ /* 0x0090E4 jsr $22b2.w */
    r->sr = (r->d[2] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x0090EE btst.b #$6, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x0090F6u);                           /* 0x0090F2 bsr.w $91a2.l */
    r->a[0] = 0x61C594u;                                             /* 0x0090F6 lea.l $61c594.l, a0 */
    print_text(m, r, 0x009100u);                              /* DATA 0x009100-0x009105: inline text "LH U" read by 0x0022B2 */ /* 0x0090FC jsr $22b2.w */
    r->sr = (r->d[2] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x009106 btst.b #$0, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x00910Eu);                           /* 0x00910A bsr.w $91a2.l */
    r->a[0] = 0x61C514u;                                             /* 0x00910E lea.l $61c514.l, a0 */
    print_text(m, r, 0x009118u);                              /* DATA 0x009118-0x00911D: inline text "   D" read by 0x0022B2 */ /* 0x009114 jsr $22b2.w */
    r->sr = (r->d[2] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x00911E btst.b #$1, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009126u);                           /* 0x009122 bsr.w $91a2.l */
    r->a[0] = 0x61C494u;                                             /* 0x009126 lea.l $61c494.l, a0 */
    print_text(m, r, 0x009130u);                              /* DATA 0x009130-0x009135: inline text "   L" read by 0x0022B2 */ /* 0x00912C jsr $22b2.w */
    r->sr = (r->d[2] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x009136 btst.b #$2, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x00913Eu);                           /* 0x00913A bsr.w $91a2.l */
    r->a[0] = 0x61C414u;                                             /* 0x00913E lea.l $61c414.l, a0 */
    print_text(m, r, 0x009148u);                              /* DATA 0x009148-0x00914D: inline text "   R" read by 0x0022B2 */ /* 0x009144 jsr $22b2.w */
    r->sr = (r->d[2] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x00914E btst.b #$3, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009156u);                           /* 0x009152 bsr.w $91a2.l */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, 0x4A0000u)));       /* 0x009156 move.b $4a0000.l, d1 */
    r->a[0] = 0x61C2C4u;                                             /* 0x00915C lea.l $61c2c4.l, a0 */
    print_text(m, r, 0x009166u);                              /* DATA 0x009166-0x00916F: inline text "SWITCH A" read by 0x0022B2 */ /* 0x009162 jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x009170 btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009178u);                           /* 0x009174 bsr.w $91a2.l */
    r->a[0] = 0x61C2A8u;                                             /* 0x009178 lea.l $61c2a8.l, a0 */
    print_text(m, r, 0x009182u);                              /* DATA 0x009182-0x00918B: inline text "SWITCH B" read by 0x0022B2 */ /* 0x00917E jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x00918C btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x009194u);                           /* 0x009190 bsr.w $91a2.l */
    push_word(m, r, 1u);                                             /* 0x009194 move.w #$1, -(a7) */
    push_long(m, r, 0x00919Cu);                                      /* 0x009198 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00919C:
    r->a[7] += 2u;                                                   /* 0x00919C addq.l #$2, a7 */
    goto L_008D3C;                                                   /* 0x00919E bra.w $8d3c */
}
