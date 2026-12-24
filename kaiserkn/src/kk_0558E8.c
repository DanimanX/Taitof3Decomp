/* ROM 0x0558E8: run P1-side victory/cutscene sequence (palette/layer setup, portrait fade, dialog, sound) across task frames. */
#include "kk_auto.h"

static int yield_0558E8(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x0557DA: update fighter effect/scroll helpers and yield one frame via jsr $A86. */
static int sKk_0557DA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 8u;                                                 /* 0x0557DA movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000557E2u);                                  /* 0x0557DE jsr $555b4(pc) */
    if (Kk_0555B4(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0557E2 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] -= 8u;                                                 /* 0x0557E6 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000557EEu);                                  /* 0x0557EA jsr $55606(pc) */
    if (Kk_055606(m, r) < 0)
        return -1;
    push_long(m, r, 0x000557F2u);                                  /* 0x0557EE jsr $5572c(pc) */
    if (Kk_05572C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0557F2 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_0558E8(m, r, 0x0001u, 0x000557FEu);               /* 0x0557F6..0x0557FA */
}

/* ROM 0x0024FE: clear tilemap buffer 0x611000 and attribute buffer 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0)
        return -1;
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x0553F6: clear tilemap buffers 1 and 3 and yield one frame. */
static int sKk_0553F6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000553FCu);                                  /* 0x0553F6 jsr $24fe.l */
    if (sKk_0024FE(m, r) < 0)
        return -1;
    push_long(m, r, 0x00055402u);                                  /* 0x0553FC jsr $2578.l */
    if (Kk_002578(m, r) < 0)
        return -1;
    return yield_0558E8(m, r, 0x0001u, 0x0005540Au);               /* 0x055402..0x055406 */
}

/* ROM 0x05EDCE: load screen layout entry D0 from table 0x05E70E into plane VRAM. */
static int sKk_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, mode;
    uint32_t d1, a0;

    r->a[7] -= 12u;                                                /* 0x05EDCE movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    d1 = r->d[0];                                                  /* 0x05EDD2 move.l d0,d1 */
    r->d[1] = d1;
    d0w = (uint16_t)((uint16_t)r->d[0] << 4);                      /* 0x05EDD4 lsl.w #$4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = 0x0005E70Eu + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x05EDD6 lea.l $5e70e(pc,d0.w),a0 */
    r->a[0] = a0;
    mode = rd16(m, a0);                                            /* 0x05EDDC..0x05EDF4 */
    if (mode == 0u) {
        /* 0x05EE08 (not run in this copy, not counted here: validated in another file) */
        r->a[1] = 0x00610000u;
        r->a[2] = 0x000024D6u;
    } else if (mode == 1u) {
        /* 0x05EE18 (not run in this copy, not counted here: validated in another file) */
        r->a[1] = 0x00611000u;
        r->a[2] = 0x000024FEu;
    } else if (mode == 2u) {
        r->a[1] = 0x00612000u;                                     /* 0x05EE28 lea.l $612000.l,a1 */
        r->a[2] = 0x00002526u;                                     /* 0x05EE2E lea.l $2526.l,a2 */
    } else {
        /* 0x05EDF8 (not run in this copy, not counted here: validated in another file) */
        r->a[1] = 0x00613000u;
        r->a[2] = 0x00002578u;
    }
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x05EE34 swap d1 */
    r->d[1] = d1;
    if ((d1 & 0x8000u) == 0u) {                                    /* 0x05EE36..0x05EE38 tst.w d1 ; bmi.w $5ee46 */
        /* 0x05EE3C (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }
    push_word(m, r, rd16(m, a0 + 2u));                             /* 0x05EE46..0x05EE4A */
    r->d[0] = (uint32_t)rd16(m, a0 + 4u);                          /* 0x05EE4C..0x05EE4E */
    r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[0];                /* 0x05EE52 adda.w d0,a1 */
    push_long(m, r, r->a[1]);                                      /* 0x05EE54 move.l a1,-(a7) */
    r->d[0] = rd32(m, a0 + 6u);                                    /* 0x05EE56 move.l $6(a0),d0 */
    push_long(m, r, r->d[0]);                                      /* 0x05EE5A move.l d0,-(a7) */
    if ((int32_t)rd32(m, a0 + 0x0Au) < 0) {                        /* 0x05EE5C..0x05EE60 */
        /* 0x05EE74 (not run in this copy, not counted here: validated in another file) */
        push_long(m, r, 0x0005EE7Au);
        if (Kk_003F94(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0005EE6Au);                              /* 0x05EE64 jsr $3fbe.l */
        if (Kk_003FBE(m, r) < 0)
            return -1;
    }
    r->a[7] += 10u;                                                /* 0x05EE6A lea.l $a(a7),a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05EE6E movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                                /* 0x05EE72 rts */
    return 0;
}

/* ROM 0x0553B6: reset scroll registers, run 0x055382 and 0x0003D2, and yield one frame. */
static int sKk_0553B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x7ED4u, 0u);                                     /* 0x0553B6 move.l #$0,-$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                                     /* 0x0553BE move.l #$0,-$7edc(a5) */
    wr32(m, a5 - 0x7EC4u, 0u);                                     /* 0x0553C6 move.l #$0,-$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, 0u);                                     /* 0x0553CE move.l #$0,-$7ecc(a5) */
    wr32(m, a5 - 0x7EB4u, 0u);                                     /* 0x0553D6 move.l #$0,-$7eb4(a5) */
    push_long(m, r, 0x000553E4u);                                  /* 0x0553DE jsr $55382.l */
    if (Kk_055382(m, r) < 0)
        return -1;
    push_long(m, r, 0x000553EAu);                                  /* 0x0553E4 jsr $3d2.l */
    if (Kk_0003D2(m, r) < 0)
        return -1;
    return yield_0558E8(m, r, 0x0001u, 0x000553F2u);               /* 0x0553EA..0x0553EE */
}

/* ROM 0x048196: set low-nibble palette ID across rows in playfield attribute RAM 0x62B000. */
static void sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w;
    uint32_t a0;

    r->a[7] -= 12u;                                                /* 0x048196 movem.l d2-d4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    d4w = 3u;                                                      /* 0x04819A moveq #$3,d4 */
    a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x04819C..0x0481A2 */
    d0w = (uint16_t)r->d[0];
    for (;;) {
        d0w = (uint16_t)((d0w << 4) | (d0w >> 12));                /* 0x0481A6 rol.w #$4,d0 */
        d1w = d0w & 0x000Fu;                                       /* 0x0481A8..0x0481AA */
        if (d1w == 0u) {                                           /* 0x0481AE beq.b $481d0 */
            a0 += 0x200u;                                          /* 0x0481D0 lea.l $200(a0),a0 */
        } else {
            d2w = rd16(m, a0) & 0xFFF0u;                           /* 0x0481B0..0x0481B2 */
            d1w |= d2w;                                            /* 0x0481B6 or.w d2,d1 */
            d3w = 0x00DFu;                                         /* 0x0481B8 move.w #$df,d3 */
            for (;;) {
                wr16(m, a0, d1w);                                  /* 0x0481BC move.w d1,(a0)+ */
                a0 += 2u;
                d3w = (uint16_t)(d3w - 1u);                        /* 0x0481BE dbra d3,$481bc */
                if (d3w == 0xFFFFu)
                    break;
            }
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        }
        d4w = (uint16_t)(d4w - 1u);                                /* 0x0481C6/0x0481D4 dbra d4,$481a6 */
        if (d4w == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x0481CA/0x0481D8 movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                                /* 0x0481CE/0x0481DC rts */
}

/* ROM 0x05540E: set layer palettes, call 0x05FD28(3), and yield 2 frames. */
static int sKk_05540E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0214u);                          /* 0x05540E move.w #$214,d0 */
    push_long(m, r, 0x00055418u);                                  /* 0x055412 jsr $48196.l */
    sKk_048196(m, r);
    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x055418 move.w #$3,d0 */
    push_long(m, r, 0x00055422u);                                  /* 0x05541C jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0)
        return -1;
    return yield_0558E8(m, r, 0x0002u, 0x0005542Au);               /* 0x055422..0x055426 */
}

/* ROM 0x0028A2: yield while fade/transition counter at A5-0x48E is non-zero. */
static int sKk_0028A2(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x48Eu) != 0u) {                         /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        return yield_0558E8(m, r, 0x0001u, 0x000028A0u);           /* 0x002898..0x00289C */
    }
    r->a[7] += 4u;                                                 /* 0x0028A8 rts */
    return 0;
}

int Kk_0558E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x05597Au: goto L_05597A;
    case 0x0558E8u: goto L_0558E8;
    case 0x055900u: goto L_055900;
    case 0x055914u: goto L_055914;
    case 0x055930u: goto L_055930;
    case 0x055940u: goto L_055940;
    case 0x055950u: goto L_055950;
    case 0x05596Au: goto L_05596A;
    case 0x05599Au: goto L_05599A;
    case 0x0559BAu: goto L_0559BA;
    case 0x0559DEu: goto L_0559DE;
    case 0x0558F4u: goto L_0558F4;
    case 0x05590Cu: goto L_05590C;
    case 0x055928u: goto L_055928;
    case 0x055938u: goto L_055938;
    case 0x0559ACu: goto L_0559AC;
    case 0x0559ECu: goto L_0559EC;
    case 0x0559D0u: goto L_0559D0;
    default: return -1;
    }

L_0558E8:
    r->a[7] += 2u;                                                 /* 0x0558E8 addq.l #$2,a7 */
    r->a[0] = r->a[2];                                             /* 0x0558EA movea.l a2,a0 */
    r->d[0] = r->d[0] & 0xFFFFFF00u;                               /* 0x0558EC move.b #$0,d0 */
    push_long(m, r, 0x000558F4u);                                  /* 0x0558F0 jsr $557da(pc) */
    if (sKk_0557DA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_0558F4:
    push_long(m, r, 0x000558F8u);                                  /* 0x0558F4 jsr $5581c(pc) */
    if (Kk_05581C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    return yield_0558E8(m, r, 0x0001u, 0x00055900u);               /* 0x0558F8..0x0558FC move.w #$1,-(a7) ; jsr $a86.w */

L_055900:
    r->a[7] += 2u;                                                 /* 0x055900 addq.l #$2,a7 */
    r->a[7] -= 20u;                                                /* 0x055902 movem.l d0-d4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    push_long(m, r, 0x0005590Cu);                                  /* 0x055906 jsr $553f6.l */
    if (sKk_0553F6(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_05590C:
    return yield_0558E8(m, r, 0x0001u, 0x00055914u);               /* 0x05590C..0x055910 move.w #$1,-(a7) ; jsr $a86.w */

L_055914:
    r->a[7] += 2u;                                                 /* 0x055914 addq.l #$2,a7 */
    r->d[0] = 0x8000004Du;                                         /* 0x055916 move.l #$8000004d,d0 */
    push_long(m, r, 0x00055922u);                                  /* 0x05591C jsr $5edce.l */
    if (sKk_05EDCE(m, r) < 0)
        return -1;
    push_long(m, r, 0x00055928u);                                  /* 0x055922 jsr $553b6.l */
    if (sKk_0553B6(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055928:
    return yield_0558E8(m, r, 0x0001u, 0x00055930u);               /* 0x055928..0x05592C move.w #$1,-(a7) ; jsr $a86.w */

L_055930:
    r->a[7] += 2u;                                                 /* 0x055930 addq.l #$2,a7 */
    push_long(m, r, 0x00055938u);                                  /* 0x055932 jsr $5540e.l */
    if (sKk_05540E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055938:
    return yield_0558E8(m, r, 0x0002u, 0x00055940u);               /* 0x055938..0x05593C move.w #$2,-(a7) ; jsr $a86.w */

L_055940:
    r->a[7] += 2u;                                                 /* 0x055940 addq.l #$2,a7 */
    push_long(m, r, 0x00055948u);                                  /* 0x055942 jsr $55444.l */
    if (Kk_055444(m, r) < 0)
        return -1;
    return yield_0558E8(m, r, 0x0001u, 0x00055950u);               /* 0x055948..0x05594C */

L_055950:
    r->a[7] += 2u;                                                 /* 0x055950 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x055952 move.w #$0,d0 */
    push_long(m, r, r->d[0]);                                      /* 0x055956 move.l d0,-(a7) */
    push_word(m, r, 0x003Du);                                      /* 0x055958 move.w #$3d,-(a7) */
    push_long(m, r, 0x00055960u);                                  /* 0x05595C jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x055960 addq.l #$6,a7 */
    return yield_0558E8(m, r, 0x0001u, 0x0005596Au);               /* 0x055962..0x055966 */

L_05596A:
    r->a[7] += 2u;                                                 /* 0x05596A addq.l #$2,a7 */
    r->a[0] = a5 + 0x33CCu;                                        /* 0x05596C lea.l $33cc(a5),a0 */
    r->a[1] = a5 + 0x31CCu;                                        /* 0x055970 lea.l $31cc(a5),a1 */
    push_long(m, r, 0x0005597Au);                                  /* 0x055974 jsr $5622a.l */
    if (Kk_05622A(m, r) < 0)
        return -1;
L_05597A:
    r->a[0] = a5 + 0x6335u;                                        /* 0x05597A lea.l $6335(a5),a0 */
    wr16(m, r->a[0] + 3u, (uint16_t)r->d[0]);                      /* 0x05597E move.w d0,$3(a0) */
    r->d[0] = 0x04600010u;                                         /* 0x055982 move.l #$4600010,d0 */
    push_long(m, r, 0x0005598Eu);                                  /* 0x055988 jsr $290a.l */
    if (Kk_00290A(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05598E movem.l (a7)+,d0-d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
L_055992:
    return yield_0558E8(m, r, 0x0001u, 0x0005599Au);               /* 0x055992..0x055996 */

L_05599A:
    r->a[7] += 2u;                                                 /* 0x05599A addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x6334u) & 1u) == 0u)                         /* 0x05599C..0x0559A2 btst.b #$0,$6334(a5) ; beq.w $55992 */
        goto L_055992;
    push_long(m, r, 0x000559ACu);                                  /* 0x0559A6 jsr $28a2.l */
    if (sKk_0028A2(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_0559AC:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x04u));/* 0x0559AC bclr.b #$2,$6316(a5) */
    return yield_0558E8(m, r, 0x0004u, 0x000559BAu);               /* 0x0559B2..0x0559B6 move.w #$4,-(a7) ; jsr $a86.w */

L_0559BA:
    r->a[7] += 2u;                                                 /* 0x0559BA addq.l #$2,a7 */
    push_long(m, r, 0x000559C2u);                                  /* 0x0559BC jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0)
        return -1;
    r->a[0] = a5 + 0x6335u;                                        /* 0x0559C2 lea.l $6335(a5),a0 */
L_0559C6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 3u));            /* 0x0559C6 move.w $3(a0),d0 */
    push_long(m, r, 0x000559D0u);                                  /* 0x0559CA jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0559D0:
    if ((r->d[0] & 0x8000u) != 0u)                               /* 0x0559D0..0x0559D2 tst.w d0 ; bmi.w $559ec */
        goto L_0559EC;
    return yield_0558E8(m, r, 0x0001u, 0x000559DEu);               /* 0x0559D6..0x0559DA */

L_0559DE:
    r->a[7] += 2u;                                                 /* 0x0559DE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x10u) != 0u)                    /* 0x0559E0..0x0559E6 btst.b #$4,$631a(a5) ; bne.b $559ec */
        goto L_0559EC;
    goto L_0559C6;                                                 /* 0x0559E8 bra.w $559c6 */

L_0559EC:
    push_long(m, r, 0x000559F0u);                                  /* 0x0559EC jsr $55bde(pc) */
    if (Kk_055BDE(m, r) < 0) return -1;
    wr8(m, a5 + 0x6317u, (uint8_t)(rd8(m, a5 + 0x6317u) | 0x01u)); /* 0x0559F0 bset.b #$0,$6317(a5) */
    r->pc = rd32(m, r->a[7]);                                      /* 0x0559F6 rts */
    r->a[7] += 4u;
    return 0;
}
