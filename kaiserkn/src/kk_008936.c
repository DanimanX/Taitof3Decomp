/* ROM 0x008936: test menu: switch test for one or two players; the secret joystick sequence at 0x008C90 opens the four player one (0x008CA8).
 * DATA 0x008C90-0x008CA7: sequence compared at 0x0089D6 */
#include "kk_auto.h"
int Kk_008CA8(const f3mem_t *m, f3regs_t *r);
int Kk_0091A2(const f3mem_t *m, f3regs_t *r);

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

int Kk_008936(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0089A2u: goto L_0089A2;          /* part */
    case 0x008C8Au: goto L_008C8A;
    default: break;
    }
    CALL(Kk_002640, 0x002640u, 0x00893Cu);                           /* 0x008936 jsr $2640.l */
    CALL(Kk_000306, 0x000306u, 0x008942u);                           /* 0x00893C jsr $306.l */
    wr8(m, r->a[5] - 0x7EF5u, 0u);                                   /* 0x008942 clr.b -$7ef5(a5) */
    r->d[6] = set_word(r->d[6], 0x8F00u);                            /* 0x008946 move.w #$8f00, d6 */
    r->a[0] = 0x61CEB6u;                                             /* 0x00894A lea.l $61ceb6.l, a0 */
    print_text(m, r, 0x008954u);                              /* DATA 0x008954-0x00895F: inline text "SWITCH TEST" read by 0x0022B2 */ /* 0x008950 jsr $22b2.w */
    r->a[0] = 0x61CB3Cu;                                             /* 0x008960 lea.l $61cb3c.l, a0 */
    print_text(m, r, 0x00896Au);                              /* DATA 0x00896A-0x00897B: inline text "1P-CONT   2P-CONT" read by 0x0022B2 */ /* 0x008966 jsr $22b2.w */
    r->a[0] = 0x61C2C2u;                                             /* 0x00897C lea.l $61c2c2.l, a0 */
    print_text(m, r, 0x008986u);                              /* DATA 0x008986-0x0089A1: inline text "PUSH TEST SW RETURN TO MENU" read by 0x0022B2 */ /* 0x008982 jsr $22b2.w */
L_0089A2:
    r->a[2] = 0x008C90u;                                             /* 0x0089A2 lea.l $8c90(pc), a2 */
    r->d[5] = 0u;                                                    /* 0x0089A6 moveq #$0, d5 */
    wr16(m, r->a[7], 0xEFFFu);                                       /* 0x0089A8 move.w #$efff, (a7) */
L_0089AC:
    if ((uint16_t)r->d[5] != 0u) goto L_0089E4;                      /* 0x0089AC tst.w d5 ; 0x0089AE bne.b $89e4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x138Cu));         /* 0x0089B0 move.w $138c(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & rd16(m, r->a[5] + 0x1392u))); /* 0x0089B4 and.w $1392(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & rd16(m, r->a[5] + 0x1394u))); /* 0x0089B8 and.w $1394(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)~r->d[0]);                 /* 0x0089BC not.w d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_0089E2;                      /* 0x0089BE bne.b $89e2 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] + 0x138Au));         /* 0x0089C0 move.w $138a(a5), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] << 8));           /* 0x0089C4 asl.w #$8, d7 */
    r->d[7] = set_byte(r->d[7], (uint8_t)(r->d[7] | rd8(m, 0x4A0002u))); /* 0x0089C6 or.b $4a0002.l, d7 */
    r->d[7] = set_byte(r->d[7], (uint8_t)(r->d[7] | 0xF0u));         /* 0x0089CC ori.b #$f0, d7 */
    if ((uint16_t)r->d[7] == rd16(m, r->a[7])) goto L_0089E4;        /* 0x0089D0 cmp.w (a7), d7 ; 0x0089D2 beq.b $89e4 */
    wr16(m, r->a[7], (uint16_t)r->d[7]);                             /* 0x0089D4 move.w d7, (a7) */
    r->a[2] += 2u;                                                   /* 0x0089D6 cmp.w (a2)+, d7 */
    if ((uint16_t)r->d[7] != rd16(m, r->a[2] - 2u)) goto L_0089E2;   /* 0x0089D8 bne.b $89e2 */
    if (rd16(m, r->a[2]) == 0u) { r->pc = 0x008CA8u; return Kk_008CA8(m, r); } /* 0x0089DA tst.w (a2) ; 0x0089DC beq.w $8ca8 */
    goto L_0089E4;                                                   /* 0x0089E0 bra.b $89e4 */
L_0089E2:
    r->d[5] = 0xFFFFFFFFu;                                           /* 0x0089E2 moveq #$ff, d5 */
L_0089E4:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, 0x4A0001u)));       /* 0x0089E4 move.b $4a0001.l, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xF0u));         /* 0x0089EA andi.b #$f0, d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, 0x4A0002u)));       /* 0x0089EE move.b $4a0002.l, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xFu));          /* 0x0089F4 andi.b #$f, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] | r->d[0]));       /* 0x0089F8 or.b d0, d1 */
    r->a[0] = 0x61CD40u;                                             /* 0x0089FA lea.l $61cd40.l, a0 */
    print_text(m, r, 0x008A04u);                              /* DATA 0x008A04-0x008A0B: inline text "COIN A" read by 0x0022B2 */ /* 0x008A00 jsr $22b2.w */
    r->sr = (r->d[1] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008A0C btst.b #$4, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008A14u);                           /* 0x008A10 bsr.w $91a2.l */
    r->a[0] = 0x61CD28u;                                             /* 0x008A14 lea.l $61cd28.l, a0 */
    print_text(m, r, 0x008A1Eu);                              /* DATA 0x008A1E-0x008A25: inline text "COIN B" read by 0x0022B2 */ /* 0x008A1A jsr $22b2.w */
    r->sr = (r->d[1] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008A26 btst.b #$5, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008A2Eu);                           /* 0x008A2A bsr.w $91a2.l */
    r->a[0] = 0x61CC46u;                                             /* 0x008A2E lea.l $61cc46.l, a0 */
    print_text(m, r, 0x008A38u);                              /* DATA 0x008A38-0x008A41: inline text "  SERVICE" read by 0x0022B2 */ /* 0x008A34 jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008A42 btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008A4Au);                           /* 0x008A46 bsr.w $91a2.l */
    r->a[0] = 0x61CC24u;                                             /* 0x008A4A lea.l $61cc24.l, a0 */
    print_text(m, r, 0x008A54u);                              /* DATA 0x008A54-0x008A59: inline text "TILT" read by 0x0022B2 */ /* 0x008A50 jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008A5A btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008A62u);                           /* 0x008A5E bsr.w $91a2.l */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x138Au));         /* 0x008A62 move.w $138a(a5), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] + 0x138Cu));         /* 0x008A66 move.w $138c(a5), d2 */
    r->a[0] = 0x61CA3Cu;                                             /* 0x008A6A lea.l $61ca3c.l, a0 */
    print_text(m, r, 0x008A74u);                              /* DATA 0x008A74-0x008A79: inline text "SLCT" read by 0x0022B2 */ /* 0x008A70 jsr $22b2.w */
    r->sr = (r->d[1] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008A7A btst.b #$7, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008A82u);                           /* 0x008A7E bsr.w $91a2.l */
    r->a[0] = 0x61CA28u;                                             /* 0x008A82 lea.l $61ca28.l, a0 */
    print_text(m, r, 0x008A8Cu);                              /* DATA 0x008A8C-0x008A91: inline text "SLCT" read by 0x0022B2 */ /* 0x008A88 jsr $22b2.w */
    r->sr = (r->d[2] & 0x80u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008A92 btst.b #$7, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008A9Au);                           /* 0x008A96 bsr.w $91a2.l */
    r->a[0] = 0x61C93Cu;                                             /* 0x008A9A lea.l $61c93c.l, a0 */
    print_text(m, r, 0x008AA4u);                              /* DATA 0x008AA4-0x008AA9: inline text "SW 1" read by 0x0022B2 */ /* 0x008AA0 jsr $22b2.w */
    r->sr = (r->d[1] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008AAA btst.b #$4, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008AB2u);                           /* 0x008AAE bsr.w $91a2.l */
    r->a[0] = 0x61C8BCu;                                             /* 0x008AB2 lea.l $61c8bc.l, a0 */
    print_text(m, r, 0x008ABCu);                              /* DATA 0x008ABC-0x008AC1: inline text "   2" read by 0x0022B2 */ /* 0x008AB8 jsr $22b2.w */
    r->sr = (r->d[1] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008AC2 btst.b #$5, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008ACAu);                           /* 0x008AC6 bsr.w $91a2.l */
    r->a[0] = 0x61C83Cu;                                             /* 0x008ACA lea.l $61c83c.l, a0 */
    print_text(m, r, 0x008AD4u);                              /* DATA 0x008AD4-0x008AD9: inline text "   3" read by 0x0022B2 */ /* 0x008AD0 jsr $22b2.w */
    r->sr = (r->d[1] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008ADA btst.b #$6, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008AE2u);                           /* 0x008ADE bsr.w $91a2.l */
    r->a[0] = 0x61C5BCu;                                             /* 0x008AE2 lea.l $61c5bc.l, a0 */
    print_text(m, r, 0x008AECu);                              /* DATA 0x008AEC-0x008AF1: inline text "LH U" read by 0x0022B2 */ /* 0x008AE8 jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008AF2 btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008AFAu);                           /* 0x008AF6 bsr.w $91a2.l */
    r->a[0] = 0x61C53Cu;                                             /* 0x008AFA lea.l $61c53c.l, a0 */
    print_text(m, r, 0x008B04u);                              /* DATA 0x008B04-0x008B09: inline text "   D" read by 0x0022B2 */ /* 0x008B00 jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008B0A btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008B12u);                           /* 0x008B0E bsr.w $91a2.l */
    r->a[0] = 0x61C4BCu;                                             /* 0x008B12 lea.l $61c4bc.l, a0 */
    print_text(m, r, 0x008B1Cu);                              /* DATA 0x008B1C-0x008B21: inline text "   L" read by 0x0022B2 */ /* 0x008B18 jsr $22b2.w */
    r->sr = (r->d[1] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008B22 btst.b #$2, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008B2Au);                           /* 0x008B26 bsr.w $91a2.l */
    r->a[0] = 0x61C43Cu;                                             /* 0x008B2A lea.l $61c43c.l, a0 */
    print_text(m, r, 0x008B34u);                              /* DATA 0x008B34-0x008B39: inline text "   R" read by 0x0022B2 */ /* 0x008B30 jsr $22b2.w */
    r->sr = (r->d[1] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008B3A btst.b #$3, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008B42u);                           /* 0x008B3E bsr.w $91a2.l */
    r->a[0] = 0x61C928u;                                             /* 0x008B42 lea.l $61c928.l, a0 */
    print_text(m, r, 0x008B4Cu);                              /* DATA 0x008B4C-0x008B51: inline text "SW 1" read by 0x0022B2 */ /* 0x008B48 jsr $22b2.w */
    r->sr = (r->d[2] & 0x10u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008B52 btst.b #$4, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008B5Au);                           /* 0x008B56 bsr.w $91a2.l */
    r->a[0] = 0x61C8A8u;                                             /* 0x008B5A lea.l $61c8a8.l, a0 */
    print_text(m, r, 0x008B64u);                              /* DATA 0x008B64-0x008B69: inline text "   2" read by 0x0022B2 */ /* 0x008B60 jsr $22b2.w */
    r->sr = (r->d[2] & 0x20u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008B6A btst.b #$5, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008B72u);                           /* 0x008B6E bsr.w $91a2.l */
    r->a[0] = 0x61C828u;                                             /* 0x008B72 lea.l $61c828.l, a0 */
    print_text(m, r, 0x008B7Cu);                              /* DATA 0x008B7C-0x008B81: inline text "   3" read by 0x0022B2 */ /* 0x008B78 jsr $22b2.w */
    r->sr = (r->d[2] & 0x40u) == 0u ? r->sr | 4u : r->sr & ~4u;      /* 0x008B82 btst.b #$6, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008B8Au);                           /* 0x008B86 bsr.w $91a2.l */
    r->a[0] = 0x61C5A8u;                                             /* 0x008B8A lea.l $61c5a8.l, a0 */
    print_text(m, r, 0x008B94u);                              /* DATA 0x008B94-0x008B99: inline text "LH U" read by 0x0022B2 */ /* 0x008B90 jsr $22b2.w */
    r->sr = (r->d[2] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008B9A btst.b #$0, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008BA2u);                           /* 0x008B9E bsr.w $91a2.l */
    r->a[0] = 0x61C528u;                                             /* 0x008BA2 lea.l $61c528.l, a0 */
    print_text(m, r, 0x008BACu);                              /* DATA 0x008BAC-0x008BB1: inline text "   D" read by 0x0022B2 */ /* 0x008BA8 jsr $22b2.w */
    r->sr = (r->d[2] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008BB2 btst.b #$1, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008BBAu);                           /* 0x008BB6 bsr.w $91a2.l */
    r->a[0] = 0x61C4A8u;                                             /* 0x008BBA lea.l $61c4a8.l, a0 */
    print_text(m, r, 0x008BC4u);                              /* DATA 0x008BC4-0x008BC9: inline text "   L" read by 0x0022B2 */ /* 0x008BC0 jsr $22b2.w */
    r->sr = (r->d[2] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008BCA btst.b #$2, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008BD2u);                           /* 0x008BCE bsr.w $91a2.l */
    r->a[0] = 0x61C428u;                                             /* 0x008BD2 lea.l $61c428.l, a0 */
    print_text(m, r, 0x008BDCu);                              /* DATA 0x008BDC-0x008BE1: inline text "   R" read by 0x0022B2 */ /* 0x008BD8 jsr $22b2.w */
    r->sr = (r->d[2] & 8u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008BE2 btst.b #$3, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008BEAu);                           /* 0x008BE6 bsr.w $91a2.l */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[5] + 0x138Eu))); /* 0x008BEA move.b $138e(a5), d1 */
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[5] + 0x1390u))); /* 0x008BEE move.b $1390(a5), d2 */
    r->a[0] = 0x61C7BCu;                                             /* 0x008BF2 lea.l $61c7bc.l, a0 */
    print_text(m, r, 0x008BFCu);                              /* DATA 0x008BFC-0x008C01: inline text "   4" read by 0x0022B2 */ /* 0x008BF8 jsr $22b2.w */
    r->sr = (r->d[1] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008C02 btst.b #$0, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008C0Au);                           /* 0x008C06 bsr.w $91a2.l */
    r->a[0] = 0x61C73Cu;                                             /* 0x008C0A lea.l $61c73c.l, a0 */
    print_text(m, r, 0x008C14u);                              /* DATA 0x008C14-0x008C19: inline text "   5" read by 0x0022B2 */ /* 0x008C10 jsr $22b2.w */
    r->sr = (r->d[1] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008C1A btst.b #$1, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008C22u);                           /* 0x008C1E bsr.w $91a2.l */
    r->a[0] = 0x61C6BCu;                                             /* 0x008C22 lea.l $61c6bc.l, a0 */
    print_text(m, r, 0x008C2Cu);                              /* DATA 0x008C2C-0x008C31: inline text "   6" read by 0x0022B2 */ /* 0x008C28 jsr $22b2.w */
    r->sr = (r->d[1] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008C32 btst.b #$2, d1 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008C3Au);                           /* 0x008C36 bsr.w $91a2.l */
    r->a[0] = 0x61C7A8u;                                             /* 0x008C3A lea.l $61c7a8.l, a0 */
    print_text(m, r, 0x008C44u);                              /* DATA 0x008C44-0x008C49: inline text "   4" read by 0x0022B2 */ /* 0x008C40 jsr $22b2.w */
    r->sr = (r->d[2] & 1u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008C4A btst.b #$0, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008C52u);                           /* 0x008C4E bsr.w $91a2.l */
    r->a[0] = 0x61C728u;                                             /* 0x008C52 lea.l $61c728.l, a0 */
    print_text(m, r, 0x008C5Cu);                              /* DATA 0x008C5C-0x008C61: inline text "   5" read by 0x0022B2 */ /* 0x008C58 jsr $22b2.w */
    r->sr = (r->d[2] & 2u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008C62 btst.b #$1, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008C6Au);                           /* 0x008C66 bsr.w $91a2.l */
    r->a[0] = 0x61C6A8u;                                             /* 0x008C6A lea.l $61c6a8.l, a0 */
    print_text(m, r, 0x008C74u);                              /* DATA 0x008C74-0x008C79: inline text "   6" read by 0x0022B2 */ /* 0x008C70 jsr $22b2.w */
    r->sr = (r->d[2] & 4u) == 0u ? r->sr | 4u : r->sr & ~4u;         /* 0x008C7A btst.b #$2, d2 */
    CALL(Kk_0091A2, 0x0091A2u, 0x008C82u);                           /* 0x008C7E bsr.w $91a2.l */
    push_word(m, r, 1u);                                             /* 0x008C82 move.w #$1, -(a7) */
    push_long(m, r, 0x008C8Au);                                      /* 0x008C86 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_008C8A:
    r->a[7] += 2u;                                                   /* 0x008C8A addq.l #$2, a7 */
    goto L_0089AC;                                                   /* 0x008C8C bra.w $89ac */
}
