/* ROM 0x00AFBC: round-result bonus tally task: shows each bonus line, waiting a fixed delay between them.
 * ROM 0x00B06A: Ghidra's separate entry for the displacement word of the tst.w $60(a3) at 0x00B068 (the post-tally test of the shared tail) inside this routine (covered by this translation). */
#include "kk_auto.h"

/* ROM 0x00B222: fourth bonus line; adds nothing until its own 3-frame wait (it yields at 0xB24C,
 * so the segment ends inside this callee). */
static int Kk_00AFBC_B222(const f3mem_t *m, f3regs_t *r)
{
    unsigned i;

    if (r->pc == 0x00B250u) goto L_B250;
    r->a[1] = 0x00B20Eu;                                    /* 0x00B222 */
    r->a[0] = r->a[5] + 0x3104u;                            /* 0x00B226 */
    for (i = 0; i < 10u; i++) {                             /* 0x00B22A..0x00B22E */
        wr16(m, r->a[0], rd16(m, r->a[1]));
        r->a[0] += 2u;
        r->a[1] += 2u;
    }
    r->d[1] = 0x0000FFFFu;                                  /* 0x00B22A moveq #$9,d1, then dbra */
    r->d[0] = r->d[7];                                      /* 0x00B232 */
    push_long(m, r, 0x00B238u);                             /* 0x00B234 */
    if (Kk_00B496(m, r)) return -1; /* passes on the failure of a callee */
    push_long(m, r, 0x00413104u);                           /* 0x00B238 */
    push_word(m, r, 0x005Eu);                               /* 0x00B23E */
    push_long(m, r, 0x00B246u);                             /* 0x00B242 */
    if (Kk_000C3E(m, r)) return -1; /* passes on the failure of a callee */
    r->a[7] += 6u;                                          /* 0x00B246 */
    push_word(m, r, 3u);                                    /* 0x00B248 */
    push_long(m, r, 0x00B250u);                             /* 0x00B24C jsr $a86 */
    r->pc = 0x000A86u;
    return 0;
L_B250:
    r->a[7] += 2u;                                          /* 0x00B250 addq.l #2,a7 */
    wr32(m, r->a[2] + 0xE0u, rd32(m, r->a[2] + 0xE0u) + r->d[7]); /* 0x00B252 add.l d7,$e0(a2): the score */
    if (rd32(m, r->a[2] + 0xE0u) > 99999999u)               /* 0x00B256 cmpi.l #$5f5e0ff,$e0(a2) ; 0x00B25E bls.b $b268 */
        wr32(m, r->a[2] + 0xE0u, 99999999u);                /* 0x00B260 move.l #$5f5e0ff,$e0(a2) */
    r->pc = rd32(m, r->a[7]);                               /* 0x00B268 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00AFBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t wait;

    if (r->pc == 0x00B250u) {                               /* 0x00B222 goes on after its wait and returns */
        if (Kk_00AFBC_B222(m, r)) return -1; /* passes on the failure of a callee */
        if (r->pc != 0x00B024u && r->pc != 0x00B05Eu) return 0;
    }
    switch (r->pc) {
    case 0x00AFDCu: goto L_AFDC;
    case 0x00AFE8u: goto L_AFE8;
    case 0x00AFFCu: goto L_AFFC;
    case 0x00B010u: goto L_B010;
    case 0x00B01Eu: goto L_B01E;
    case 0x00B024u: goto L_B024;
    case 0x00B02Cu: goto L_B02C;
    case 0x00B030u: goto L_B030;
    case 0x00B03Cu: goto L_B03C;
    case 0x00B04Au: goto L_B04A;
    case 0x00B058u: goto L_B058;
    case 0x00B05Eu: goto L_B05E;
    case 0x00B066u: goto L_B066;
    case 0x00B06Eu: goto L_B06E;
    case 0x00B078u: goto L_B078;
    case 0x00B086u: goto L_B086;
    case 0x00B090u: goto L_B090;
    case 0x00B0B6u: goto L_B0B6;
    case 0x00B0BEu: goto L_B0BE;
    case 0x00AFBCu: break;
    default: return -1;
    }

    wr32(m, a5 - 0x7EE4u, 0u);                              /* 0x00AFBC */
    wr32(m, a5 - 0x7EECu, 0u);                              /* 0x00AFC0 */
    r->a[2] = rd32(m, a5 + 0x13B4u);                        /* 0x00AFC4 */
    r->a[3] = rd32(m, a5 + 0x13B8u);                        /* 0x00AFC8 */
    r->d[7] = 0u;                                           /* 0x00AFCC */
    if (!(rd8(m, a5 + 0x3146u) & 0x80u)) goto L_B030;       /* 0x00AFCE..0x00AFD2 */
    if (rd16(m, a5 + 0x13A4u) != 2u) goto L_B030;           /* 0x00AFD4..0x00AFDA */

L_AFDC:
    push_long(m, r, 0x00AFE0u);                             /* 0x00AFDC */
    if (Kk_00B0DC(m, r)) return -1; /* passes on the failure of a callee */
    wait = 0x00AFE8u; push_word(m, r, 0x000Cu); goto yield; /* 0x00AFE0..0x00AFE4 */
L_AFE8:
    r->a[7] += 2u;                                          /* 0x00AFE8 */
    push_long(m, r, 0x00AFEEu);                             /* 0x00AFEA */
    if (Kk_00B140(m, r)) return -1; /* passes on the failure of a callee */
    wr16(m, a5 + 0x30C6u, 0x0090u);                         /* 0x00AFEE */
    wait = 0x00AFFCu; push_word(m, r, 0x000Cu); goto yield; /* 0x00AFF4..0x00AFF8 */
L_AFFC:
    r->a[7] += 2u;                                          /* 0x00AFFC */
    push_long(m, r, 0x00B002u);                             /* 0x00AFFE */
    if (Kk_00B1AC(m, r)) return -1; /* passes on the failure of a callee */
    wr16(m, a5 + 0x30E6u, 0x0078u);                         /* 0x00B002 */
    wait = 0x00B010u; push_word(m, r, 0x000Cu); goto yield; /* 0x00B008..0x00B00C */
L_B010:
    r->a[7] += 2u;                                          /* 0x00B010 */
    push_long(m, r, 0x00B016u);                             /* 0x00B012 */
    if (Kk_00B1FC(m, r)) return -1; /* passes on the failure of a callee */
    wait = 0x00B01Eu; push_word(m, r, 0x000Cu); goto yield; /* 0x00B016..0x00B01A */
L_B01E:
    r->a[7] += 2u;                                          /* 0x00B01E */
    push_long(m, r, 0x00B024u);                             /* 0x00B020 */
    return Kk_00AFBC_B222(m, r);
L_B024:                                                     /* 0x00B222 returned */
    wait = 0x00B02Cu; push_word(m, r, 0x000Cu); goto yield; /* 0x00B024..0x00B028 */
L_B02C:
    r->a[7] += 2u;                                          /* 0x00B02C */
    goto L_B068;                                            /* 0x00B02E */

L_B030:
    push_long(m, r, 0x00B034u);                             /* 0x00B030 */
    if (Kk_00B140(m, r)) return -1; /* passes on the failure of a callee */
    wait = 0x00B03Cu; push_word(m, r, 0x000Fu); goto yield; /* 0x00B034..0x00B038 */
L_B03C:
    r->a[7] += 2u;                                          /* 0x00B03C */
    push_long(m, r, 0x00B042u);                             /* 0x00B03E */
    if (Kk_00B1AC(m, r)) return -1; /* passes on the failure of a callee */
    wait = 0x00B04Au; push_word(m, r, 0x000Fu); goto yield; /* 0x00B042..0x00B046 */
L_B04A:
    r->a[7] += 2u;                                          /* 0x00B04A */
    push_long(m, r, 0x00B050u);                             /* 0x00B04C */
    if (Kk_00B1FC(m, r)) return -1; /* passes on the failure of a callee */
    wait = 0x00B058u; push_word(m, r, 0x000Fu); goto yield; /* 0x00B050..0x00B054 */
L_B058:
    r->a[7] += 2u;                                          /* 0x00B058 */
    push_long(m, r, 0x00B05Eu);                             /* 0x00B05A */
    return Kk_00AFBC_B222(m, r);
L_B05E:                                                     /* 0x00B222 returned */
    wait = 0x00B066u; push_word(m, r, 0x000Fu); goto yield; /* 0x00B05E..0x00B062 */
L_B066:
    r->a[7] += 2u;                                          /* 0x00B066 */

L_B068:
    if (rd16(m, r->a[3] + 0x60u) & 0x8000u) {               /* 0x00B068..0x00B06C */
L_B06E:
        if (rd16(m, 0x1FFFFEu) == 1u) {                     /* 0x00B06E..0x00B076 (region 1 only) */
L_B078:
            if (rd8(m, a5 + 0x3146u) & 0x80u) goto L_B090;  /* 0x00B078..0x00B07C */
        }
    }
    wait = 0x00B086u; push_word(m, r, 0x003Cu); goto yield; /* 0x00B07E..0x00B082 */
L_B086:
    r->a[7] += 2u;                                          /* 0x00B086 */
    wr8(m, a5 + 0x3146u, 0u);                               /* 0x00B088 */
    push_long(m, r, 0x00B090u);                             /* 0x00B08C: jsr $cfe ends the task */
    r->pc = 0x000CFEu;
    return 0;

L_B090:
    push_long(m, r, 0x00B094u);                             /* 0x00B090 */
    if (Kk_00B26A(m, r)) return -1; /* passes on the failure of a callee */
    r->a[0] = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x00B094..0x00B09A */
    r->d[0] = set_word(r->d[0], (uint16_t)((rd16(m, r->a[0]) & 0x3FFFu) | 0x4000u)); /* 0x00B09E..0x00B0A4 */
    for (r->d[1] = set_word(r->d[1], 0x00DFu);              /* 0x00B0A8 */
         (uint16_t)r->d[1] != 0xFFFFu;
         r->d[1] = set_word(r->d[1], r->d[1] - 1u)) {       /* 0x00B0AE */
        wr16(m, r->a[0], (uint16_t)r->d[0]);                /* 0x00B0AC */
        r->a[0] += 2u;
    }
    push_long(m, r, 0x00B0B6u);                             /* 0x00B0B2: yields inside 0x00B2F4 */
    r->pc = 0x00B2F4u;
    return Kk_00B2F4(m, r);
L_B0B6:
    wait = 0x00B0BEu; push_word(m, r, 0x003Cu); goto yield; /* 0x00B0B6..0x00B0BA */
L_B0BE:
    r->a[7] += 2u;                                          /* 0x00B0BE */
    wr8(m, a5 + 0x3146u, 0u);                               /* 0x00B0C0 */
    push_long(m, r, 0x00B0C8u);                             /* 0x00B0C4: jsr $cfe ends the task */
    r->pc = 0x000CFEu;
    return 0;

yield:
    push_long(m, r, wait);                                  /* jsr $a86 */
    r->pc = 0x000A86u;
    return 0;
}
