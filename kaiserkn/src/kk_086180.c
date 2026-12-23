/* ROM 0x086180, 0x0862C8, 0x0863F0: first call of the objects of the scene table at 0x08390C (line scroll and zoom of the ground):
 * size -4(A2), next handler -0xC(A2) and the line tables. 0x0861E4: scroll towards A5+0x615E. 0x086342, 0x08639A: heads of the
 * handlers 0x086356 / 0x0863AE. 0x086748: D1 = D0 (high byte) * 0xB3, unless A5-0x7EFA.
 * Every jsr ends the run: return address pushed, r->pc = callee; the
 * code goes on at that return address. */
#include "kk_auto.h"

int Kk_086180(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0861E4u: goto L_0861E4;
    case 0x0862C8u: goto L_0862C8;
    case 0x086342u: goto L_086342;
    case 0x08639Au: goto L_08639A;
    case 0x0863F0u: goto L_0863F0;
    case 0x08640Au: goto L_08640A;
    case 0x086436u: goto L_086436;
    case 0x086748u: goto L_086748;
    case 0x086326u: goto L_086326;
    default: goto L_086180;
    }
L_086180:
    wr16(m, a2 - 0x04u, 0x0006u);                                      /* 0x086180 move.w #$6, -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x861E4u);                                     /* 0x086186 move.l #$861e4, -$c(a2) */
    wr32(m, a2, rd32(m, r->a[5] + 0x615Eu));                           /* 0x08618E move.l $615e(a5), (a2) */
    wr32(m, r->a[5] - 0x7EB4u, 0x2000000u);                            /* 0x086192 move.l #$2000000, -$7eb4(a5) */
    wr16(m, a2 + 0x04u, rd16(m, r->a[5] - 0x7EBCu));                   /* 0x08619A move.w -$7ebc(a5), $4(a2) */
    r->a[0] = 0x628600u;                                               /* 0x0861A0 movea.l #$628600, a0 */
    r->a[1] = 0x62A600u;                                               /* 0x0861A6 movea.l #$62a600, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7EF8u));           /* 0x0861AC move.w -$7ef8(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0060u)); /* 0x0861B0 addi.w #$60, d0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x0861B4 adda.w d0, a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x0861B6 adda.w d0, a1 */
    r->pc = 0x0861B8u;
    return 0;
L_0861E4:
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) == 0u) goto L_0861EE;      /* 0x0861E4 btst.b #$0, $13a9(a5) ; 0x0861EA beq.b $861ee */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0861EC rts */
    r->a[7] += 4u;
    return 0;
L_0861EE:
    r->d[0] = rd32(m, r->a[5] - 0x7EB4u);                              /* 0x0861EE move.l -$7eb4(a5), d0 */
    r->d[0] += 0x1000u;                                                /* 0x0861F2 addi.l #$1000, d0 */
    r->d[1] = rd32(m, r->a[5] + 0x615Eu);                              /* 0x0861F8 move.l $615e(a5), d1 */
    r->d[2] = r->d[1];                                                 /* 0x0861FC move.l d1, d2 */
    r->d[1] -= rd32(m, a2);                                            /* 0x0861FE sub.l (a2), d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);                       /* 0x086200 asr.l #$2, d1 */
    r->d[0] += r->d[1];                                                /* 0x086202 add.l d1, d0 */
    wr32(m, a2, r->d[2]);                                              /* 0x086204 move.l d2, (a2) */
    wr32(m, r->a[5] - 0x7EB4u, r->d[0]);                               /* 0x086206 move.l d0, -$7eb4(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x08620A move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[5] + 0x6168u))); /* 0x08620E add.w $6168(a5), d0 */
    wr16(m, r->a[5] - 0x7EBCu, (uint16_t)r->d[0]);                     /* 0x086212 move.w d0, -$7ebc(a5) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x086216 rts */
    r->a[7] += 4u;
    return 0;
L_0862C8:
    wr16(m, a2 - 0x04u, 0x026Au);                                      /* 0x0862C8 move.w #$26a, -$4(a2) */
    wr16(m, a2, 0u);                                                   /* 0x0862CE clr.w (a2) */
    r->a[3] = 0x628200u;                                               /* 0x0862D0 lea.l $628200.l, a3 */
    r->a[0] = 0x628600u;                                               /* 0x0862D6 lea.l $628600.l, a0 */
    r->a[4] = 0x62A200u;                                               /* 0x0862DC lea.l $62a200.l, a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7EF8u));           /* 0x0862E2 move.w -$7ef8(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0090u)); /* 0x0862E6 addi.w #$90, d0 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x0862EA adda.w d0, a3 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x0862EC adda.w d0, a0 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x0862EE adda.w d0, a4 */
    wr32(m, a2 + 0x02u, r->a[4]);                                      /* 0x0862F0 move.l a4, $2(a2) */
    wr32(m, a2 + 0x06u, r->a[0]);                                      /* 0x0862F4 move.l a0, $6(a2) */
    if (rd8(m, r->a[5] - 0x7EFAu) == 0u) goto L_086308;                /* 0x0862F8 tst.b -$7efa(a5) ; 0x0862FC beq.b $86308 */
    wr32(m, a2 - 0x0Cu, 0x86342u);                                     /* 0x0862FE move.l #$86342, -$c(a2) */
    goto L_086310;                                                     /* 0x086306 bra.b $86310 */
L_086308:
    wr32(m, a2 - 0x0Cu, 0x8639Au);                                     /* 0x086308 move.l #$8639a, -$c(a2) */
L_086310:
    r->a[0] = 0x086230u;                                               /* 0x086310 lea.l $86230.l, a0 ; DATA 0x086230-0x0862C7: 152 bytes, line heights */
    r->a[1] = a2 + 0x0Au;                                              /* 0x086316 lea.l $a(a2), a1 */
    r->d[7] = set_word(r->d[7], 0x0097u);                              /* 0x08631A move.w #$97, d7 */
L_08631E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x08631E move.w (a0), d0 */
    push_long(m, r, 0x086326u);                                        /* 0x086320 jsr $86748.l */
    r->pc = 0x086748u;
    return 0;
L_086326:
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 8)); /* 0x086326 asr.w #$8, d0 */
    wr8(m, r->a[3], (uint8_t)r->d[0]);                                 /* 0x086328 move.b d0, (a3) */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x0002u;                    /* 0x08632A adda.w #$2, a3 */
    r->d[1] = (uint32_t)(r->d[1] << 6);                                /* 0x08632E lsl.l #$6, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                       /* 0x086330 swap d1 */
    wr16(m, r->a[1], (uint16_t)r->d[1]); r->a[1] += 2u;                /* 0x086332 move.w d1, (a1)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] ^ 0x003Fu)); /* 0x086334 eori.w #$3f, d1 */
    wr16(m, r->a[4], (uint16_t)r->d[1]); r->a[4] += 2u;                /* 0x086338 move.w d1, (a4)+ */
    r->a[0] += 0x0001u;                                                /* 0x08633A addq.w #$1, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x08633C dbra d7, $8631e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_08631E;
    r->pc = rd32(m, r->a[7]);                                          /* 0x086340 rts */
    r->a[7] += 4u;
    return 0;
L_086342:
    r->a[3] = a2 + 0x0Au;                                              /* 0x086342 lea.l $a(a2), a3 */
    r->a[4] = rd32(m, a2 + 0x02u);                                     /* 0x086346 movea.l $2(a2), a4 */
    r->a[1] = rd32(m, a2 + 0x06u);                                     /* 0x08634A movea.l $6(a2), a1 */
    r->d[4] = set_word(r->d[4], 0x0097u);                              /* 0x08634E move.w #$97, d4 */
    r->d[5] = set_word(r->d[5], 0x1000u);                              /* 0x086352 move.w #$1000, d5 */
    r->pc = 0x086356u;
    return 0;
L_08639A:
    r->a[3] = a2 + 0x0Au;                                              /* 0x08639A lea.l $a(a2), a3 */
    r->a[4] = rd32(m, a2 + 0x02u);                                     /* 0x08639E movea.l $2(a2), a4 */
    r->a[1] = rd32(m, a2 + 0x06u);                                     /* 0x0863A2 movea.l $6(a2), a1 */
    r->d[4] = set_word(r->d[4], 0x0097u);                              /* 0x0863A6 move.w #$97, d4 */
    r->d[5] = set_word(r->d[5], 0x1000u);                              /* 0x0863AA move.w #$1000, d5 */
    r->pc = 0x0863AEu;
    return 0;
L_0863F0:
    wr16(m, a2 - 0x04u, 0x000Eu);                                      /* 0x0863F0 move.w #$e, -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x8640Au);                                     /* 0x0863F6 move.l #$8640a, -$c(a2) */
    r->a[0] = 0x08668Eu;                                               /* 0x0863FE lea.l $8668e.l, a0 */
    wr16(m, a2, rd16(m, r->a[0])); r->a[0] += 2u;                      /* 0x086404 move.w (a0)+, (a2) */
    wr32(m, a2 + 0x02u, r->a[0]);                                      /* 0x086406 move.l a0, $2(a2) */
L_08640A:
    if (rd8(m, r->a[5] + 0x45B5u) == 0u) goto L_086412;                /* 0x08640A tst.b $45b5(a5) ; 0x08640E beq.b $86412 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x086410 rts */
    r->a[7] += 4u;
    return 0;
L_086412:
    r->a[0] = 0x627400u;                                               /* 0x086412 lea.l $627400.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x086418 adda.w -$7ef8(a5), a0 */
    r->d[7] = set_word(r->d[7], 0x006Fu);                              /* 0x08641C move.w #$6f, d7 */
    r->d[6] = 0xA000A000u;                                             /* 0x086420 move.l #$a000a000, d6 */
L_086426:
    wr32(m, r->a[0], (uint32_t)(rd32(m, r->a[0]) | r->d[6])); r->a[0] += 4u; /* 0x086426 or.l d6, (a0)+ */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x086428 dbra d7, $86426 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_086426;
    wr32(m, a2 - 0x0Cu, 0x86436u);                                     /* 0x08642C move.l #$86436, -$c(a2) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x086434 rts */
    r->a[7] += 4u;
    return 0;
L_086436:
    r->a[0] = 0x611780u;                                               /* 0x086436 lea.l $611780.l, a0 */
    r->d[0] = 0x2000000u;                                              /* 0x08643C move.l #$2000000, d0 */
    r->d[7] = 0xCu;                                                    /* 0x086442 moveq #$c, d7 */
L_086444:
    r->a[1] = r->a[0];                                                 /* 0x086444 movea.l a0, a1 */
    r->a[0] -= 0x80u;                                                  /* 0x086446 suba.w #$80, a0 */
    r->d[6] = 0x15u;                                                   /* 0x08644A moveq #$15, d6 */
L_08644C:
    wr32(m, r->a[1], (uint32_t)(rd32(m, r->a[1]) | r->d[0])); r->a[1] += 4u; /* 0x08644C or.l d0, (a1)+ */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x08644E dbra d6, $8644c */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_08644C;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x086452 dbra d7, $86444 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_086444;
    wr32(m, a2 - 0x0Cu, 0x86460u);                                     /* 0x086456 move.l #$86460, -$c(a2) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x08645E rts */
    r->a[7] += 4u;
    return 0;
L_086748:
    if (rd16(m, r->a[5] - 0x7EFAu) != 0u) goto L_086758;               /* 0x086748 tst.w -$7efa(a5) ; 0x08674C bne.b $86758 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x08674E move.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0u;                            /* 0x086750 clr.b d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * 0x00B3u;                   /* 0x086752 mulu.w #$b3, d1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x086756 rts */
    r->a[7] += 4u;
    return 0;
L_086758:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x086758 move.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0u;                            /* 0x08675A clr.b d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * 0x00B3u;                   /* 0x08675C mulu.w #$b3, d1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x086760 rts */
    r->a[7] += 4u;
    return 0;
}
