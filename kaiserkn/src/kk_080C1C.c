/* ROM 0x080C1C: task segment; builds the stage background/scroll handler list at A5+0x6DE6 from table 0x080BE4[A5+0x45AC], initializes each entry, then runs all entries once per frame. */
#include "kk_auto.h"

/* ROM 0x047B3C: ground scroll with the scaler 0x047D2C: buffers and tables of this variant, then the part it shares with 0x047B66 */
static int sKk_047B3C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint16_t d0w;

    r->a[6] = 0x00047D2Cu;                                         /* 0x047B3C movea.l #$47d2c, a6 */
    wr32(m, a2 + 0x10u, 0x00408134u);                              /* 0x047B42 move.l #$408134, $10(a2) */
    wr32(m, a2 + 0x00u, 0x00414E14u);                              /* 0x047B4A move.l #$414e14, (a2) */
    wr32(m, a2 + 0x04u, 0x00415254u);                              /* 0x047B50 move.l #$415254, $4(a2) */
    r->a[0] = 0x00628400u;                                         /* 0x047B58 lea.l $628400.l, a0 */
    r->a[1] = 0x0062A400u;                                         /* 0x047B5E lea.l $62a400.l, a1 ; 0x047B64 bra.b $47b8e */
    d0w = rd16(m, r->a[5] - 0x7EF8u);                              /* 0x047B8E move.w -$7ef8(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] += (uint32_t)(int32_t)(int16_t)d0w;                    /* 0x047B92 adda.w d0, a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)d0w;                    /* 0x047B94 adda.w d0, a1 */
    wr32(m, a2 + 0x08u, r->a[0]);                                  /* 0x047B96 move.l a0, $8(a2) */
    wr32(m, a2 + 0x0Cu, r->a[1]);                                  /* 0x047B9A move.l a1, $c(a2) */
    wr16(m, a2 - 0x04u, 0x001Eu);                                  /* 0x047B9E move.w #$1e, -$4(a2) */
    r->pc = 0x047BA4u;
    return Kk_047BA4(m, r);                                        /* goes on at 0x047BA4 */
}

/* ROM 0x04837E: add the barrier A2 to the list A5+0x6178 and bring the stage limits A5+0x6156 / 0x6158 near to it */
static int sKk_04837E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6188u, (uint16_t)(rd16(m, a5 + 0x6188u) + 0x0001u)); /* 0x04837E addq.w #$1, $6188(a5) */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6188u));                /* 0x048382 move.w $6188(a5), d2 */
    wr32(m, a5 + 0x6178u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, r->a[2]); /* 0x048386 move.l a2, $6178(a5, d2.w * 4) */
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04838C movea.l -$8(a2), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x048390 move.w (a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x2u));              /* 0x048392 move.w $2(a4), d1 */
    if ((uint16_t)r->d[0] > rd16(m, a5 + 0x615Eu)) goto L_0483AC;      /* 0x048396..0x04839A cmp.w $615e(a5), d0 ; bhi.b $483ac */
    wr16(m, a5 + 0x618Au, (uint16_t)r->d[2]);                          /* 0x04839C move.w d2, $618a(a5) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x0483A0 addq.w #$1, d2 */
    wr16(m, a5 + 0x618Cu, (uint16_t)r->d[2]);                          /* 0x0483A2 move.w d2, $618c(a5) */
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[0]);                          /* 0x0483A6 move.w d0, $6156(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483AA rts  */
    return 0;
L_0483AC:
    if ((uint16_t)r->d[1] > rd16(m, a5 + 0x6158u)) goto L_0483B6;      /* 0x0483AC..0x0483B0 cmp.w $6158(a5), d1 ; bhi.b $483b6 */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[1]);                          /* 0x0483B2 move.w d1, $6158(a5) */
L_0483B6:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483B6 rts  */
    return 0;
}

/* ROM 0x04ED46: frame handler of the bird after 0x04ED3E */
static int sKk_04ED46(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (rd8(m, r->a[5] + 0x5EA2u) != 0u) {                         /* 0x04ED46..0x04ED4A tst.b $5ea2(a5) ; bne.w $4ee4a */
        wr16(m, a2, 0u);                                           /* 0x04EE4A clr.w (a2) */
        wr16(m, a2 + 2u, 3u);                                      /* 0x04EE4C move.w #$3, $2(a2) */
        wr32(m, a2 + 8u, 0x00660000u);                             /* 0x04EE52 move.l #$660000, $8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);                          /* 0x04EE5A move.l #$4ee62, -$c(a2) */
        r->pc = 0x04EE62u;
        return Kk_04EE62(m, r);
    }
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) != 0u) return Kk_04F0A0(m, r); /* 0x04ED4E..0x04ED54 btst.b #$0, $13a9(a5) ; bne.w $4f0a0 */
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));                     /* 0x04ED58 subq.w #$1, (a2) */
    if ((int16_t)rd16(m, a2) < 0) { r->pc = 0x04ED9Au; return Kk_04ED9A(m, r); } /* 0x04ED5A bmi.w $4ed9a */
    r->d[0] = (uint32_t)((int32_t)(rd32(m, a2 + 0xCu) - rd32(m, a2 + 4u)) >> 5); /* 0x04ED5E..0x04ED66 */
    r->d[1] = rd32(m, a2 + 0x10u);                                 /* 0x04ED68 move.l $10(a2), d1 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - r->d[1]) >> 4);       /* 0x04ED6C..0x04ED6E sub.l d1, d0 ; asr.l #$4, d0 */
    r->d[1] += r->d[0];                                            /* 0x04ED70 add.l d0, d1 */
    wr32(m, a2 + 0x10u, r->d[1]);                                  /* 0x04ED72 move.l d1, $10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);                  /* 0x04ED76 add.l d1, $4(a2) */
    r->d[0] = (uint32_t)((int32_t)(rd32(m, a2 + 0x14u) - rd32(m, a2 + 8u)) >> 4); /* 0x04ED7A..0x04ED82 */
    r->d[1] = rd32(m, a2 + 0x18u);                                 /* 0x04ED84 move.l $18(a2), d1 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - r->d[1]) >> 4);       /* 0x04ED88..0x04ED8A sub.l d1, d0 ; asr.l #$4, d0 */
    r->d[1] += r->d[0];                                            /* 0x04ED8C add.l d0, d1 */
    wr32(m, a2 + 0x18u, r->d[1]);                                  /* 0x04ED8E move.l d1, $18(a2) */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + r->d[1]);                  /* 0x04ED92 add.l d1, $8(a2) */
    return Kk_04F0A0(m, r);                                       /* 0x04ED96 bra.w $4f0a0 */
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and its line scroll (0x62A000) */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    r->pc = 0x00001FC6u;                                           /* 0x0024F8 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* The handler of a list entry, -$c(A2): the first one comes from the stage table, later ones from the handler itself (move.l #x, -$c(a2)). */
static int handler(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    r->pc = target;
    switch (target) {
    case 0x047AE0u: r->a[7] += 4u; return 0;                       /* ROM 0x047AE0: rts */
    case 0x047B3Cu: return sKk_047B3C(m, r);
    case 0x047CA0u: return Kk_047CA0(m, r);
    case 0x047D60u: return Kk_047D60(m, r);
    case 0x047DDAu: return Kk_047DDA(m, r);
    case 0x047DE0u: return Kk_047DE0(m, r);
    case 0x047DE6u: return Kk_047DE6(m, r);
    case 0x047E42u: return Kk_047E42(m, r);
    case 0x0485BCu: return Kk_0485BC(m, r);
    case 0x0485CEu: return Kk_0485CE(m, r);
    case 0x0485F0u: return Kk_0485F0(m, r);
    case 0x04DCAAu: return Kk_04DCAA(m, r);
    case 0x04DD5Eu: return Kk_04DD5E(m, r);
    case 0x04DED8u: return Kk_04DED8(m, r);
    case 0x04DF3Eu: return Kk_04DF3E(m, r);
    case 0x04E332u: return Kk_04E332(m, r);
    case 0x04E3EEu: return Kk_04E3EE(m, r);
    case 0x04EA4Eu: return Kk_04EA4E(m, r);
    case 0x04EAA2u: return Kk_04EAA2(m, r);
    case 0x04EAE6u: return Kk_04EAE6(m, r);
    /* handlers with a file of their own */
    case 0x047AE2u: return Kk_047AE2(m, r);
    case 0x047B66u: return Kk_047B66(m, r);
    case 0x047E66u: return Kk_047E66(m, r);
    case 0x0486D8u: return Kk_0486D8(m, r);
    case 0x04870Au: return Kk_04870A(m, r);
    case 0x048728u: return Kk_048728(m, r);
    case 0x0487B6u: return Kk_0487B6(m, r);
    case 0x04880Au: return Kk_04880A(m, r);
    case 0x04882Cu: return Kk_04882C(m, r);
    case 0x04D8C4u: return Kk_04D8C4(m, r);
    case 0x04D8ECu: return Kk_04D8EC(m, r);
    case 0x04D906u: return Kk_04D906(m, r);
    case 0x04D966u: return Kk_04D966(m, r);
    case 0x04DA0Cu: return Kk_04DA0C(m, r);
    case 0x04DA2Cu: return Kk_04DA2C(m, r);
    case 0x04DA76u: return Kk_04DA76(m, r);
    case 0x04DCE2u: return Kk_04DCE2(m, r);
    case 0x04DCFEu: return Kk_04DCFE(m, r);
    case 0x04DD16u: return Kk_04DD16(m, r);
    case 0x04DD3Au: return Kk_04DD3A(m, r);
    case 0x04DD8Au: return Kk_04DD8A(m, r);
    case 0x04DDE0u: return Kk_04DDE0(m, r);
    case 0x04DE96u: return Kk_04DE96(m, r);
    case 0x04DF16u: return Kk_04DF16(m, r);
    case 0x04E33Eu: return Kk_04E33E(m, r);
    case 0x04E34Au: return Kk_04E34A(m, r);
    case 0x04E3AAu: return Kk_04E3AA(m, r);
    case 0x04E44Au: return Kk_04E44A(m, r);
    case 0x04E456u: return Kk_04E456(m, r);
    case 0x04E476u: return Kk_04E476(m, r);
    case 0x04E4A0u: return Kk_04E4A0(m, r);
    case 0x04E4D2u: return Kk_04E4D2(m, r);
    case 0x04E612u: return Kk_04E612(m, r);
    case 0x04E6E8u: return Kk_04E6E8(m, r);
    case 0x04E6FEu: return Kk_04E6FE(m, r);
    case 0x04E80Eu: return Kk_04E80E(m, r);
    case 0x04E8EEu: return Kk_04E8EE(m, r);
    case 0x04EB26u: return Kk_04EB26(m, r);
    case 0x04EB4Cu: return Kk_04EB4C(m, r);
    case 0x04EB6Eu: return Kk_04EB6E(m, r);
    case 0x04EB98u: return Kk_04EB98(m, r);
    case 0x04EBD0u: return Kk_04EBD0(m, r);
    case 0x04ECBEu: return Kk_04ECBE(m, r);
    case 0x04EDCEu: return Kk_04EDCE(m, r);
    case 0x04EE2Eu: return Kk_04EE2E(m, r);
    case 0x04EE62u: return Kk_04EE62(m, r);
    case 0x04EEDAu: return Kk_04EEDA(m, r);
    case 0x04EF4Cu: return Kk_04EF4C(m, r);
    case 0x04EFC2u: return Kk_04EFC2(m, r);
    case 0x04F040u: return Kk_04F040(m, r);
    case 0x04F13Eu: return Kk_04F13E(m, r);
    case 0x04F162u: return Kk_04F162(m, r);
    case 0x04F262u: return Kk_04F262(m, r);
    case 0x04F2A4u: return Kk_04F2A4(m, r);
    case 0x04F2D4u: return Kk_04F2D4(m, r);
    case 0x084704u: return Kk_084704(m, r);
    case 0x084912u: return Kk_084912(m, r);
    case 0x085BBCu: return Kk_085BBC(m, r);
    case 0x085F4Cu: return Kk_085F4C(m, r);
    case 0x086180u: return Kk_086180(m, r);
    case 0x086460u: return Kk_086460(m, r);
    /* second and later handlers: other entries of the same files */
    case 0x0488A2u: return Kk_04882C(m, r);
    case 0x0488C4u: return Kk_04882C(m, r);
    case 0x048A32u: return Kk_04882C(m, r);
    case 0x04D926u: return Kk_04D906(m, r);
    case 0x04D9A0u: return Kk_04D966(m, r);
    case 0x04DFA6u: return Kk_04DF6A(m, r);
    case 0x04E026u: return Kk_04DF6A(m, r);
    case 0x04E07Eu: return Kk_04DF6A(m, r);
    case 0x04E118u: return Kk_04E0C8(m, r);
    case 0x04E180u: return Kk_04E0C8(m, r);
    case 0x04E27Cu: return Kk_04E0C8(m, r);
    case 0x04E428u: return Kk_04E3EE(m, r);
    case 0x085014u: return Kk_084704(m, r);
    case 0x085030u: return Kk_084704(m, r);
    case 0x085168u: return Kk_084704(m, r);
    case 0x08518Au: return Kk_084704(m, r);
    case 0x0851FAu: return Kk_084704(m, r);
    case 0x085216u: return Kk_084704(m, r);
    case 0x0852B4u: return Kk_08521E(m, r);
    case 0x08530Cu: return Kk_08521E(m, r);
    case 0x08534Eu: return Kk_084704(m, r);
    case 0x085380u: return Kk_084704(m, r);
    case 0x0853A2u: return Kk_084704(m, r);
    case 0x085A7Eu: return Kk_084704(m, r);
    case 0x085AD8u: return Kk_085AA4(m, r);
    case 0x085F9Au: return Kk_085F4C(m, r);
    case 0x0861E4u: return Kk_086180(m, r);
    case 0x0862C8u: return Kk_086180(m, r);
    case 0x086342u: return Kk_086180(m, r);
    case 0x08639Au: return Kk_086180(m, r);
    case 0x0863F0u: return Kk_086180(m, r);
    case 0x08640Au: return Kk_086180(m, r);
    case 0x086436u: return Kk_086180(m, r);
    case 0x0864ACu: return Kk_086460(m, r);
    case 0x0864E4u: return Kk_086460(m, r);
    case 0x086524u: return Kk_086460(m, r);
    case 0x0865D2u: return Kk_086460(m, r);
    case 0x0865F6u: return Kk_086460(m, r);
    case 0x047ECEu: return Kk_047E42(m, r);
    case 0x04ED46u: return sKk_04ED46(m, r);
    case 0x085BE0u: return Kk_085BCA(m, r);
    case 0x084794u: return Kk_084732(m, r);
    case 0x0847FEu: return Kk_084732(m, r);
    case 0x084868u: return Kk_084732(m, r);
    case 0x08489Cu: return Kk_084732(m, r);
    case 0x08490Eu: return Kk_084732(m, r);
    case 0x085246u: return Kk_08521E(m, r);
    case 0x085B3Au: return Kk_085AA4(m, r);
    case 0x08661Eu: return Kk_086604(m, r);
    default:
        return -1;                  /* none left: every handler of the 28 stage tables and all 89 values that a move.l #x, -$c(a2) of the ROM stores are above */
    }
}

/* Where a handler that is split into segments goes on. This is C glue, not ROM code: only the addresses that a routine below can really
 * hand back stand here: a branch or jsr where the routine returns with r->pc = the target, the return address of such a jsr, a handler in
 * $e(a2) or $10(a2), or a step of the object scripts in 0x080D1A-0x0846F4 (jmp (a1) at 0x04DCA2). Everything else is a direct C call. */
static int segment(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000B98u: return Kk_000B98(m, r);
    case 0x000BEAu: return Kk_000BEA(m, r);
    case 0x000C4Cu: return Kk_000C4C(m, r);
    case 0x000CD2u: return Kk_000CD2(m, r);
    case 0x0024D6u: return sKk_0024D6(m, r);
    case 0x0027FAu: return Kk_0027FA(m, r);
    case 0x0028AAu: return Kk_0028AA(m, r);
    case 0x002CC2u: return Kk_002CC2(m, r);
    case 0x003E3Cu: return Kk_003E3C(m, r);
    case 0x02A060u: return Kk_02A060(m, r);
    case 0x02A182u: return Kk_02A182(m, r);
    case 0x047D46u: return Kk_047D46(m, r);
    case 0x047D60u: return Kk_047D60(m, r);
    case 0x04837Eu: return sKk_04837E(m, r);
    case 0x048A3Au: return Kk_04882C(m, r);
    case 0x04DAB2u: return Kk_04DAB2(m, r);
    case 0x04DBA4u: return Kk_04DCAA(m, r);
    case 0x04DCD8u: return Kk_04DCD8(m, r);
    case 0x04DCF0u: return Kk_04DCF0(m, r);
    case 0x04DD08u: return Kk_04DD08(m, r);
    case 0x04DD2Cu: return Kk_04DD2C(m, r);
    case 0x04DD50u: return Kk_04DD5E(m, r);
    case 0x04DD7Cu: return Kk_04DD7C(m, r);
    case 0x04DDB0u: return Kk_04DDB0(m, r);
    case 0x04DDD2u: return Kk_04DDD2(m, r);
    case 0x04DE6Au: return Kk_04DE6A(m, r);
    case 0x04DE88u: return Kk_04DE88(m, r);
    case 0x04DEACu: return Kk_04DEAC(m, r);
    case 0x04DECAu: return Kk_04DCAA(m, r);
    case 0x04DF04u: return Kk_04DF04(m, r);
    case 0x04DF2Cu: return Kk_04DF2C(m, r);
    case 0x04E042u: return Kk_04DF6A(m, r);
    case 0x04E0DCu: return Kk_04E0C8(m, r);
    case 0x04E0E6u: return Kk_04E0C8(m, r);
    case 0x04E25Eu: return Kk_04E0C8(m, r);
    case 0x04E39Au: return Kk_04E3EE(m, r);
    case 0x04E3BAu: return Kk_04E3BA(m, r);
    case 0x04E3DEu: return Kk_04E3EE(m, r);
    case 0x04F268u: return Kk_04F268(m, r);
    case 0x05C6D8u: return Kk_05C6D8(m, r);
    case 0x05FD28u: return Kk_05FD28(m, r);
    case 0x084728u: return Kk_084704(m, r);
    case 0x084732u: return Kk_084732(m, r);
    case 0x08473Au: return Kk_084732(m, r);
    case 0x0847E2u: return Kk_084732(m, r);
    case 0x0847ECu: return Kk_084732(m, r);
    case 0x084802u: return Kk_084732(m, r);
    case 0x084846u: return Kk_084732(m, r);
    case 0x084854u: return Kk_084732(m, r);
    case 0x08488Cu: return Kk_084732(m, r);
    case 0x08488Eu: return Kk_084732(m, r);
    case 0x0848ACu: return Kk_084732(m, r);
    case 0x0848BCu: return Kk_084732(m, r);
    case 0x0848ECu: return Kk_084732(m, r);
    case 0x084912u: return Kk_084912(m, r);
    case 0x084916u: return Kk_084912(m, r);
    case 0x08491Au: return Kk_084912(m, r);
    case 0x084920u: return Kk_084920(m, r);
    case 0x084948u: return Kk_084920(m, r);
    case 0x08494Au: return Kk_084920(m, r);
    case 0x08496Au: return Kk_084920(m, r);
    case 0x084992u: return Kk_084920(m, r);
    case 0x0849ACu: return Kk_084920(m, r);
    case 0x0849C6u: return Kk_084920(m, r);
    case 0x0849E0u: return Kk_084920(m, r);
    case 0x0849FAu: return Kk_084920(m, r);
    case 0x084A00u: return Kk_084704(m, r);
    case 0x084A0Cu: return Kk_084A0A(m, r);
    case 0x084A12u: return Kk_084A0A(m, r);
    case 0x084A24u: return Kk_084A0A(m, r);
    case 0x084A36u: return Kk_084A0A(m, r);
    case 0x084A48u: return Kk_084A0A(m, r);
    case 0x084A5Au: return Kk_084A0A(m, r);
    case 0x084A6Cu: return Kk_084A0A(m, r);
    case 0x084A7Eu: return Kk_084A0A(m, r);
    case 0x084A90u: return Kk_084A0A(m, r);
    case 0x084AA2u: return Kk_084A0A(m, r);
    case 0x084BA4u: return Kk_084BA4(m, r);
    case 0x084BC6u: return Kk_084BA4(m, r);
    case 0x084BECu: return Kk_084BEC(m, r);
    case 0x084BF2u: return Kk_084BEC(m, r);
    case 0x084C24u: return Kk_084BEC(m, r);
    case 0x084C70u: return Kk_084BEC(m, r);
    case 0x084C78u: return Kk_084BEC(m, r);
    case 0x084C86u: return Kk_084BEC(m, r);
    case 0x084C98u: return Kk_084C98(m, r);
    case 0x084CBCu: return Kk_084C98(m, r);
    case 0x084CE6u: return Kk_084C98(m, r);
    case 0x084D3Eu: return Kk_084BEC(m, r);
    case 0x084D6Au: return Kk_084BEC(m, r);
    case 0x084D8Cu: return Kk_084BEC(m, r);
    case 0x084DBEu: return Kk_084BEC(m, r);
    case 0x084E2Au: return Kk_084E2A(m, r);
    case 0x08505Eu: return Kk_08505E(m, r);
    case 0x08506Eu: return Kk_08505E(m, r);
    case 0x085092u: return Kk_08505E(m, r);
    case 0x0850CCu: return Kk_08505E(m, r);
    case 0x0851E8u: return Kk_0851E8(m, r);
    case 0x0851F8u: return Kk_0851E8(m, r);
    case 0x08521Eu: return Kk_08521E(m, r);
    case 0x085244u: return Kk_08521E(m, r);
    case 0x085282u: return Kk_08521E(m, r);
    case 0x085290u: return Kk_08521E(m, r);
    case 0x08530Cu: return Kk_08521E(m, r);
    case 0x085386u: return Kk_084704(m, r);
    case 0x0853FAu: return Kk_0853FA(m, r);
    case 0x08540Eu: return Kk_0853FA(m, r);
    case 0x085418u: return Kk_0853FA(m, r);
    case 0x08541Au: return Kk_084704(m, r);
    case 0x08542Au: return Kk_084704(m, r);
    case 0x08544Eu: return Kk_08544E(m, r);
    case 0x085470u: return Kk_08544E(m, r);
    case 0x085578u: return Kk_085578(m, r);
    case 0x0855B2u: return Kk_085578(m, r);
    case 0x085AA6u: return Kk_085AA4(m, r);
    case 0x085ABCu: return Kk_085AA4(m, r);
    case 0x085AD6u: return Kk_085AA4(m, r);
    case 0x085AF2u: return Kk_085AA4(m, r);
    case 0x085B14u: return Kk_085AA4(m, r);
    case 0x085B2Eu: return Kk_085AA4(m, r);
    case 0x085BE6u: return Kk_085BE6(m, r);
    case 0x085C22u: return Kk_085BE6(m, r);
    case 0x0861B8u: return Kk_0861B8(m, r);
    case 0x0861CAu: return Kk_0861B8(m, r);
    case 0x086326u: return Kk_086180(m, r);
    case 0x086356u: return Kk_086354(m, r);
    case 0x086364u: return Kk_086354(m, r);
    case 0x0863AEu: return Kk_0863AC(m, r);
    case 0x0863BCu: return Kk_0863AC(m, r);
    case 0x0864DAu: return Kk_086460(m, r);
    case 0x086506u: return Kk_086460(m, r);
    case 0x086522u: return Kk_086460(m, r);
    case 0x08653Au: return Kk_086460(m, r);
    case 0x0865C8u: return Kk_086460(m, r);
    case 0x086604u: return Kk_086604(m, r);
    case 0x086620u: return Kk_086620(m, r);
    case 0x086638u: return Kk_086620(m, r);
    case 0x08663Au: return Kk_086620(m, r);
    case 0x08664Cu: return Kk_086620(m, r);
    case 0x086748u: return Kk_086180(m, r);
    case 0x096D0Au: return Kk_096D0A(m, r);
    default: return -1;             /* not one of them: refuse */
    }
}

/* jsr ([$fff4, a2]): its return address is already pushed. Runs the handler up to its rts, across segments. */
static int kk_080C1C_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    const uint32_t end = r->a[7] + 4u;
    uint32_t sp = r->a[7], top = rd32(m, sp);

    if (handler(m, r, target) < 0) return -1;
    while (r->a[7] != end) {
        if (r->pc == 0x000A86u) return 0;      /* a handler yields (0x084C98 through 0x05C6D8); its rts comes back to 0x080C60 or 0x080C9A */
        if (r->a[7] == sp + 4u) r->pc = top;   /* an rts of a routine that does not set the pc itself */
        sp = r->a[7];
        top = rd32(m, sp);
        if (segment(m, r) < 0) return -1;
    }
    return 0;
}

int Kk_080C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint32_t d0, d7;
    uint16_t d0w, d7w;
    int rc;

    switch (r->pc) {
    case 0x080C1Cu:
        goto L_080C1C;
    case 0x080C60u:
        goto L_080C60;                                             /* rts of a handler that yielded */
    case 0x080C7Cu:
        goto L_080C7C;
    case 0x080C9Au:
        goto L_080C9A;                                             /* rts of a handler that yielded */
    default:
        return -1;
    }

L_080C1C:
    a0 = a5 + 0x6DE6u;                                             /* 0x080C1C lea.l $6de6(a5), a0 */
    d0w = 0x03FFu;                                                 /* 0x080C20 move.w #$3ff, d0 */
    r->d[1] = set_word(r->d[1], 0xAAAAu);                          /* 0x080C24 move.w #$aaaa, d1 */
    for (;;) {
        wr16(m, a0, 0xAAAAu);                                      /* 0x080C28 move.w d1, (a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x080C2A dbra d0, $80c28 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[0] = a0;
    a2 = a5 + 0x6DE6u;                                             /* 0x080C2E lea.l $6de6(a5), a2 */
    d0w = rd16(m, a5 + 0x45ACu);                                   /* 0x080C32..0x080C34 moveq #$0, d0 ; move.w $45ac(a5), d0 */
    r->d[0] = (uint32_t)d0w;
    a1 = 0x00080BE4u + (uint32_t)((int32_t)(int16_t)d0w * 2);      /* 0x080C38 lea.l $80be4(pc, d0.w*2), a1 */
    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, a1);                 /* 0x080C3C adda.w (a1), a1 */
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[7] = 0xFFFFFFFFu;                                         /* 0x080C3E moveq #$ff, d7 */

    for (;;) {
        a2 = r->a[2] + 0x0Cu;                                      /* 0x080C40 lea.l $c(a2), a2 */
        r->a[2] = a2;
        wr32(m, a2 - 0x0Cu, rd32(m, r->a[1]));                     /* 0x080C44 move.l (a1), -$c(a2) */
        wr32(m, a2 - 0x08u, rd32(m, r->a[1] + 4u));                /* 0x080C48 move.l $4(a1), -$8(a2) */
        wr16(m, a2 - 0x04u, 0u);                                   /* 0x080C4E clr.w -$4(a2) */
        wr16(m, a2 - 0x02u, 0u);                                   /* 0x080C52 clr.w -$2(a2) */
        r->a[7] -= 8u;                                             /* 0x080C56 movem.l d7/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[7]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        push_long(m, r, 0x00080C60u);                              /* 0x080C5A jsr ([$fff4, a2]) */
        rc = kk_080C1C_dispatch(m, r, rd32(m, a2 - 0x0Cu));
        if (rc < 0) {
            return rc;
        }
        if (r->pc == 0x000A86u) return 0;
L_080C60:
        r->d[7] = rd32(m, r->a[7] + 0u);                           /* 0x080C60 movem.l (a7)+, d7/a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));     /* 0x080C64 addq.w #$1, d7 */
        a2 = r->a[2];
        r->a[2] = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2 - 0x04u); /* 0x080C66 adda.w -$4(a2), a2 */
        r->a[1] += 8u;                                             /* 0x080C6A lea.l $8(a1), a1 */
        if ((int16_t)rd16(m, r->a[1]) < 0) {                       /* 0x080C6E..0x080C70 tst.w (a1) ; bpl.b $80c40 */
            break;
        }
    }
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                   /* 0x080C72 swap d7 */

L_080C74:
    push_word(m, r, 1u);                                           /* 0x080C74 move.w #$1, -(a7) */
    push_long(m, r, 0x00080C7Cu);                                  /* 0x080C78 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_080C7C:
    r->a[7] += 2u;                                                 /* 0x080C7C addq.l #$2, a7 */
    r->a[2] = a5 + 0x6DE6u;                                        /* 0x080C7E lea.l $6de6(a5), a2 */
    d7 = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x080C82 swap d7 */
    d0 = set_word(r->d[0], (uint16_t)d7);                          /* 0x080C84 move.w d7, d0 */
    d7 = (d7 >> 16) | (d7 << 16);                                  /* 0x080C86 swap d7 */
    d7 = set_word(d7, (uint16_t)d0);                               /* 0x080C88 move.w d0, d7 */
    r->d[0] = d0;
    r->d[7] = d7;

    for (;;) {
        a2 = r->a[2] + 0x0Cu;                                      /* 0x080C8A lea.l $c(a2), a2 */
        r->a[2] = a2;
        push_long(m, r, 0x00080C92u);                              /* 0x080C8E jsr $80ca6(pc) */
        Kk_080CA6(m, r);
        push_long(m, r, r->d[7]);                                  /* 0x080C92 move.l d7, -(a7) */
        push_long(m, r, 0x00080C9Au);                              /* 0x080C94 jsr ([$fff4, a2]) */
        rc = kk_080C1C_dispatch(m, r, rd32(m, a2 - 0x0Cu));
        if (rc < 0) {
            return rc;
        }
        if (r->pc == 0x000A86u) return 0;
L_080C9A:
        r->d[7] = rd32(m, r->a[7]);                                /* 0x080C9A move.l (a7)+, d7 */
        r->a[7] += 4u;
        a2 = r->a[2];
        r->a[2] = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2 - 0x04u); /* 0x080C9C adda.w -$4(a2), a2 */
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x080CA0 dbra d7, $80c8a */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    goto L_080C74;                                                 /* 0x080CA4 bra.b $80c74 */
}
