/* ROM 0x00C9A6: debug display task: every frame positions, sizes, actions, status, damage and distance of both fighters. */
#include "kk_auto.h"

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

/* 0x0022F8: print the low byte of D0 as 3 decimal digits before A0 */
static int sub_0022F8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                                        /* 0x0022F8 movem.l d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    r->d[4] = r->d[0];                                               /* 0x0022FC move.l d0, d4 */
    r->d[4] &= 0xFFu;                                                /* 0x0022FE andi.l #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x20u);                              /* 0x002304 move.w #$20, d5 */
    r->pc = 0x00232Cu; return Kk_00232C(m, r);                       /* 0x002308 bra.b $232c */
}

int Kk_00C9A6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00CCBAu: goto L_00CCBA;
    default: break;
    }
    r->a[2] = r->a[5] + 0x31CCu;                                     /* 0x00C9A6 lea.l $31cc(a5), a2 */
    r->a[3] = r->a[5] + 0x33CCu;                                     /* 0x00C9AA lea.l $33cc(a5), a3 */
L_00C9AE:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x00C9AE move.w #$8300, d6 */
    r->a[0] = 0x61C1CCu;                                             /* 0x00C9B2 lea.l $61c1cc.l, a0 */
    print_text(m, r, 0x00C9BCu);                              /* DATA 0x00C9BC-0x00C9C3: inline text "XPOS P1" read by 0x0022B2 */ /* 0x00C9B8 jsr $22b2.w */
    r->a[0] = 0x61C1BCu;                                             /* 0x00C9C4 lea.l $61c1bc.l, a0 */
    r->d[0] = rd32(m, r->a[2] + 4u);                                 /* 0x00C9CA move.l $4(a2), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00C9CE swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00C9D4u);                           /* 0x00C9D0 jsr $2370.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00C9D4 swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00C9DAu);                           /* 0x00C9D6 jsr $2370.w */
    r->a[0] = 0x61C1A6u;                                             /* 0x00C9DA lea.l $61c1a6.l, a0 */
    print_text(m, r, 0x00C9E4u);                              /* DATA 0x00C9E4-0x00C9EB: inline text "XPOS P2" read by 0x0022B2 */ /* 0x00C9E0 jsr $22b2.w */
    r->a[0] = 0x61C196u;                                             /* 0x00C9EC lea.l $61c196.l, a0 */
    r->d[0] = rd32(m, r->a[3] + 4u);                                 /* 0x00C9F2 move.l $4(a3), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00C9F6 swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00C9FCu);                           /* 0x00C9F8 jsr $2370.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00C9FC swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA02u);                           /* 0x00C9FE jsr $2370.w */
    r->a[0] = 0x61C14Cu;                                             /* 0x00CA02 lea.l $61c14c.l, a0 */
    print_text(m, r, 0x00CA0Cu);                              /* DATA 0x00CA0C-0x00CA13: inline text "YPOS P1" read by 0x0022B2 */ /* 0x00CA08 jsr $22b2.w */
    r->a[0] = 0x61C13Cu;                                             /* 0x00CA14 lea.l $61c13c.l, a0 */
    r->d[0] = rd32(m, r->a[2] + 8u);                                 /* 0x00CA1A move.l $8(a2), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CA1E swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA24u);                           /* 0x00CA20 jsr $2370.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CA24 swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA2Au);                           /* 0x00CA26 jsr $2370.w */
    r->a[0] = 0x61C126u;                                             /* 0x00CA2A lea.l $61c126.l, a0 */
    print_text(m, r, 0x00CA34u);                              /* DATA 0x00CA34-0x00CA3B: inline text "YPOS P2" read by 0x0022B2 */ /* 0x00CA30 jsr $22b2.w */
    r->a[0] = 0x61C116u;                                             /* 0x00CA3C lea.l $61c116.l, a0 */
    r->d[0] = rd32(m, r->a[3] + 8u);                                 /* 0x00CA42 move.l $8(a3), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CA46 swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA4Cu);                           /* 0x00CA48 jsr $2370.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CA4C swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA52u);                           /* 0x00CA4E jsr $2370.w */
    r->a[0] = 0x61C2CCu;                                             /* 0x00CA52 lea.l $61c2cc.l, a0 */
    print_text(m, r, 0x00CA5Cu);                              /* DATA 0x00CA5C-0x00CA63: inline text "XSIZ P1" read by 0x0022B2 */ /* 0x00CA58 jsr $22b2.w */
    r->a[0] = 0x61C2BCu;                                             /* 0x00CA64 lea.l $61c2bc.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Cu));           /* 0x00CA6A move.w $1c(a2), d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA72u);                           /* 0x00CA6E jsr $2370.w */
    r->a[0] = 0x61C2A6u;                                             /* 0x00CA72 lea.l $61c2a6.l, a0 */
    print_text(m, r, 0x00CA7Cu);                              /* DATA 0x00CA7C-0x00CA83: inline text "XSIZ P2" read by 0x0022B2 */ /* 0x00CA78 jsr $22b2.w */
    r->a[0] = 0x61C296u;                                             /* 0x00CA84 lea.l $61c296.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x1Cu));           /* 0x00CA8A move.w $1c(a3), d0 */
    CALL(Kk_002370, 0x002370u, 0x00CA92u);                           /* 0x00CA8E jsr $2370.w */
    r->a[0] = 0x61C24Cu;                                             /* 0x00CA92 lea.l $61c24c.l, a0 */
    print_text(m, r, 0x00CA9Cu);                              /* DATA 0x00CA9C-0x00CAA3: inline text "YSIZ P1" read by 0x0022B2 */ /* 0x00CA98 jsr $22b2.w */
    r->a[0] = 0x61C23Cu;                                             /* 0x00CAA4 lea.l $61c23c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Eu));           /* 0x00CAAA move.w $1e(a2), d0 */
    CALL(Kk_002370, 0x002370u, 0x00CAB2u);                           /* 0x00CAAE jsr $2370.w */
    r->a[0] = 0x61C226u;                                             /* 0x00CAB2 lea.l $61c226.l, a0 */
    print_text(m, r, 0x00CABCu);                              /* DATA 0x00CABC-0x00CAC3: inline text "YSIZ P2" read by 0x0022B2 */ /* 0x00CAB8 jsr $22b2.w */
    r->a[0] = 0x61C216u;                                             /* 0x00CAC4 lea.l $61c216.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x1Eu));           /* 0x00CACA move.w $1e(a3), d0 */
    CALL(Kk_002370, 0x002370u, 0x00CAD2u);                           /* 0x00CACE jsr $2370.w */
    r->a[0] = 0x61C44Cu;                                             /* 0x00CAD2 lea.l $61c44c.l, a0 */
    print_text(m, r, 0x00CADCu);                              /* DATA 0x00CADC-0x00CAE3: inline text "ACT1 P1" read by 0x0022B2 */ /* 0x00CAD8 jsr $22b2.w */
    r->a[0] = 0x61C43Cu;                                             /* 0x00CAE4 lea.l $61c43c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x58u));           /* 0x00CAEA move.w $58(a2), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CAF2u);                           /* 0x00CAEE jsr $22f8.w */
    r->a[0] = 0x61C426u;                                             /* 0x00CAF2 lea.l $61c426.l, a0 */
    print_text(m, r, 0x00CAFCu);                              /* DATA 0x00CAFC-0x00CB03: inline text "ACT1 P2" read by 0x0022B2 */ /* 0x00CAF8 jsr $22b2.w */
    r->a[0] = 0x61C416u;                                             /* 0x00CB04 lea.l $61c416.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x58u));           /* 0x00CB0A move.w $58(a3), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CB12u);                           /* 0x00CB0E jsr $22f8.w */
    r->a[0] = 0x61C3CCu;                                             /* 0x00CB12 lea.l $61c3cc.l, a0 */
    print_text(m, r, 0x00CB1Cu);                              /* DATA 0x00CB1C-0x00CB23: inline text "ACT2 P1" read by 0x0022B2 */ /* 0x00CB18 jsr $22b2.w */
    r->a[0] = 0x61C3BCu;                                             /* 0x00CB24 lea.l $61c3bc.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x5Au));           /* 0x00CB2A move.w $5a(a2), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CB32u);                           /* 0x00CB2E jsr $22f8.w */
    r->a[0] = 0x61C3A6u;                                             /* 0x00CB32 lea.l $61c3a6.l, a0 */
    print_text(m, r, 0x00CB3Cu);                              /* DATA 0x00CB3C-0x00CB43: inline text "ACT2 P2" read by 0x0022B2 */ /* 0x00CB38 jsr $22b2.w */
    r->a[0] = 0x61C396u;                                             /* 0x00CB44 lea.l $61c396.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x5Au));           /* 0x00CB4A move.w $5a(a3), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CB52u);                           /* 0x00CB4E jsr $22f8.w */
    r->a[0] = 0x61C34Cu;                                             /* 0x00CB52 lea.l $61c34c.l, a0 */
    print_text(m, r, 0x00CB5Cu);                              /* DATA 0x00CB5C-0x00CB63: inline text "ACT3 P1" read by 0x0022B2 */ /* 0x00CB58 jsr $22b2.w */
    r->a[0] = 0x61C33Cu;                                             /* 0x00CB64 lea.l $61c33c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x5Cu));           /* 0x00CB6A move.w $5c(a2), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CB72u);                           /* 0x00CB6E jsr $22f8.w */
    r->a[0] = 0x61C326u;                                             /* 0x00CB72 lea.l $61c326.l, a0 */
    print_text(m, r, 0x00CB7Cu);                              /* DATA 0x00CB7C-0x00CB83: inline text "ACT3 P2" read by 0x0022B2 */ /* 0x00CB78 jsr $22b2.w */
    r->a[0] = 0x61C316u;                                             /* 0x00CB84 lea.l $61c316.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x5Cu));           /* 0x00CB8A move.w $5c(a3), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CB92u);                           /* 0x00CB8E jsr $22f8.w */
    r->a[0] = 0x61C4CCu;                                             /* 0x00CB92 lea.l $61c4cc.l, a0 */
    print_text(m, r, 0x00CB9Cu);                              /* DATA 0x00CB9C-0x00CBA3: inline text "STUS P1" read by 0x0022B2 */ /* 0x00CB98 jsr $22b2.w */
    r->a[0] = 0x61C4BCu;                                             /* 0x00CBA4 lea.l $61c4bc.l, a0 */
    r->d[0] = rd32(m, r->a[2]);                                      /* 0x00CBAA move.l $0(a2), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CBAE swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CBB4u);                           /* 0x00CBB0 jsr $2370.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CBB4 swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CBBAu);                           /* 0x00CBB6 jsr $2370.w */
    r->a[0] = 0x61C4A6u;                                             /* 0x00CBBA lea.l $61c4a6.l, a0 */
    print_text(m, r, 0x00CBC4u);                              /* DATA 0x00CBC4-0x00CBCB: inline text "STUS P2" read by 0x0022B2 */ /* 0x00CBC0 jsr $22b2.w */
    r->a[0] = 0x61C496u;                                             /* 0x00CBCC lea.l $61c496.l, a0 */
    r->d[0] = rd32(m, r->a[3]);                                      /* 0x00CBD2 move.l $0(a3), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CBD6 swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CBDCu);                           /* 0x00CBD8 jsr $2370.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00CBDC swap d0 */
    CALL(Kk_002370, 0x002370u, 0x00CBE2u);                           /* 0x00CBDE jsr $2370.w */
    r->a[0] = 0x61C54Cu;                                             /* 0x00CBE2 lea.l $61c54c.l, a0 */
    print_text(m, r, 0x00CBECu);                              /* DATA 0x00CBEC-0x00CBF3: inline text "DEF  P1" read by 0x0022B2 */ /* 0x00CBE8 jsr $22b2.w */
    r->a[0] = 0x61C53Cu;                                             /* 0x00CBF4 lea.l $61c53c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x11Eu));          /* 0x00CBFA move.w $11e(a2), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CC02u);                           /* 0x00CBFE jsr $22f8.w */
    r->a[0] = 0x61C526u;                                             /* 0x00CC02 lea.l $61c526.l, a0 */
    print_text(m, r, 0x00CC0Cu);                              /* DATA 0x00CC0C-0x00CC13: inline text "DEF  P2" read by 0x0022B2 */ /* 0x00CC08 jsr $22b2.w */
    r->a[0] = 0x61C516u;                                             /* 0x00CC14 lea.l $61c516.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x11Eu));          /* 0x00CC1A move.w $11e(a3), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CC22u);                           /* 0x00CC1E jsr $22f8.w */
    r->a[0] = 0x61C54Cu;                                             /* 0x00CC22 lea.l $61c54c.l, a0 */
    print_text(m, r, 0x00CC2Cu);                              /* DATA 0x00CC2C-0x00CC33: inline text "DAM  P1" read by 0x0022B2 */ /* 0x00CC28 jsr $22b2.w */
    r->a[0] = 0x61C53Cu;                                             /* 0x00CC34 lea.l $61c53c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Au));           /* 0x00CC3A move.w $1a(a2), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CC42u);                           /* 0x00CC3E jsr $22f8.w */
    r->a[0] = 0x61C526u;                                             /* 0x00CC42 lea.l $61c526.l, a0 */
    print_text(m, r, 0x00CC4Cu);                              /* DATA 0x00CC4C-0x00CC53: inline text "DAM  P2" read by 0x0022B2 */ /* 0x00CC48 jsr $22b2.w */
    r->a[0] = 0x61C516u;                                             /* 0x00CC54 lea.l $61c516.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x1Au));           /* 0x00CC5A move.w $1a(a3), d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00CC62u);                           /* 0x00CC5E jsr $22f8.w */
    r->a[0] = 0x61CC32u;                                             /* 0x00CC62 lea.l $61cc32.l, a0 */
    print_text(m, r, 0x00CC6Cu);                              /* DATA 0x00CC6C-0x00CC73: inline text "X-DIST " read by 0x0022B2 */ /* 0x00CC68 jsr $22b2.w */
    r->a[0] = 0x61CC24u;                                             /* 0x00CC74 lea.l $61cc24.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x00CC7A move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[3] + 4u))); /* 0x00CC7E sub.w $4(a3), d0 */
    if ((int16_t)r->d[0] >= 0) goto L_00CC86;                        /* 0x00CC82 bpl.b $cc86 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00CC84 neg.w d0 */
L_00CC86:
    CALL(Kk_002370, 0x002370u, 0x00CC8Au);                           /* 0x00CC86 jsr $2370.w */
    r->a[0] = 0x61CBB2u;                                             /* 0x00CC8A lea.l $61cbb2.l, a0 */
    print_text(m, r, 0x00CC94u);                              /* DATA 0x00CC94-0x00CC9B: inline text "Y-DIST " read by 0x0022B2 */ /* 0x00CC90 jsr $22b2.w */
    r->a[0] = 0x61CBA4u;                                             /* 0x00CC9C lea.l $61cba4.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));              /* 0x00CCA2 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[3] + 8u))); /* 0x00CCA6 sub.w $8(a3), d0 */
    if ((int16_t)r->d[0] >= 0) goto L_00CCAE;                        /* 0x00CCAA bpl.b $ccae */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00CCAC neg.w d0 */
L_00CCAE:
    CALL(Kk_002370, 0x002370u, 0x00CCB2u);                           /* 0x00CCAE jsr $2370.w */
    push_word(m, r, 1u);                                             /* 0x00CCB2 move.w #$1, -(a7) */
    push_long(m, r, 0x00CCBAu);                                      /* 0x00CCB6 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00CCBA:
    r->a[7] += 2u;                                                   /* 0x00CCBA addq.l #$2, a7 */
    goto L_00C9AE;                                                   /* 0x00CCBC bra.w $c9ae */
}
