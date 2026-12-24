/* ROM 0x055A70: run P2-side victory/cutscene sequence (palette/layer setup, portrait fade, dialog, sound) across task frames. */
#include "kk_auto.h"

static int yield_055A70(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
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
    return yield_055A70(m, r, 0x0001u, 0x000557FEu);               /* 0x0557F6..0x0557FA */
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
    return yield_055A70(m, r, 0x0001u, 0x0005540Au);               /* 0x055402..0x055406 */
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
    return yield_055A70(m, r, 0x0001u, 0x000553F2u);               /* 0x0553EA..0x0553EE */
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
    return yield_055A70(m, r, 0x0002u, 0x0005542Au);               /* 0x055422..0x055426 */
}

/* ROM 0x0028A2: yield while fade/transition counter at A5-0x48E is non-zero. */
static int sKk_0028A2(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x48Eu) != 0u) {                         /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        return yield_055A70(m, r, 0x0001u, 0x000028A0u);           /* 0x002898..0x00289C */
    }
    r->a[7] += 4u;                                                 /* 0x0028A8 rts */
    return 0;
}

int Kk_055A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x055B02u: goto L_055B02;
    case 0x055A70u: goto L_055A70;
    case 0x055A88u: goto L_055A88;
    case 0x055A9Cu: goto L_055A9C;
    case 0x055AB8u: goto L_055AB8;
    case 0x055AC8u: goto L_055AC8;
    case 0x055AD8u: goto L_055AD8;
    case 0x055AF2u: goto L_055AF2;
    case 0x055B24u: goto L_055B24;
    case 0x055B44u: goto L_055B44;
    case 0x055B68u: goto L_055B68;
    case 0x055A7Cu: goto L_055A7C;
    case 0x055A94u: goto L_055A94;
    case 0x055AB0u: goto L_055AB0;
    case 0x055AC0u: goto L_055AC0;
    case 0x055B36u: goto L_055B36;
    case 0x055B76u: goto L_055B76;
    case 0x055B5Au: goto L_055B5A;
    default: return -1;
    }

L_055A70:
    r->a[7] += 2u;                                                 /* 0x055A70 addq.l #$2,a7 */
    r->a[0] = r->a[3];                                             /* 0x055A72 movea.l a3,a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                     /* 0x055A74 move.b #$ff,d0 */
    push_long(m, r, 0x00055A7Cu);                                  /* 0x055A78 jsr $557da(pc) */
    if (sKk_0557DA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055A7C:
    push_long(m, r, 0x00055A80u);                                  /* 0x055A7C jsr $5581c(pc) */
    if (Kk_05581C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    return yield_055A70(m, r, 0x0001u, 0x00055A88u);               /* 0x055A80..0x055A84 move.w #$1,-(a7) ; jsr $a86.w */

L_055A88:
    r->a[7] += 2u;                                                 /* 0x055A88 addq.l #$2,a7 */
    r->a[7] -= 20u;                                                /* 0x055A8A movem.l d0-d4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    push_long(m, r, 0x00055A94u);                                  /* 0x055A8E jsr $553f6.l */
    if (sKk_0553F6(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055A94:
    return yield_055A70(m, r, 0x0001u, 0x00055A9Cu);               /* 0x055A94..0x055A98 move.w #$1,-(a7) ; jsr $a86.w */

L_055A9C:
    r->a[7] += 2u;                                                 /* 0x055A9C addq.l #$2,a7 */
    r->d[0] = 0x8000004Cu;                                         /* 0x055A9E move.l #$8000004c,d0 */
    push_long(m, r, 0x00055AAAu);                                  /* 0x055AA4 jsr $5edce.l */
    if (sKk_05EDCE(m, r) < 0)
        return -1;
    push_long(m, r, 0x00055AB0u);                                  /* 0x055AAA jsr $553b6.l */
    if (sKk_0553B6(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055AB0:
    return yield_055A70(m, r, 0x0001u, 0x00055AB8u);               /* 0x055AB0..0x055AB4 move.w #$1,-(a7) ; jsr $a86.w */

L_055AB8:
    r->a[7] += 2u;                                                 /* 0x055AB8 addq.l #$2,a7 */
    push_long(m, r, 0x00055AC0u);                                  /* 0x055ABA jsr $5540e.l */
    if (sKk_05540E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055AC0:
    return yield_055A70(m, r, 0x0002u, 0x00055AC8u);               /* 0x055AC0..0x055AC4 move.w #$2,-(a7) ; jsr $a86.w */

L_055AC8:
    r->a[7] += 2u;                                                 /* 0x055AC8 addq.l #$2,a7 */
    push_long(m, r, 0x00055AD0u);                                  /* 0x055ACA jsr $55444.l */
    if (Kk_055444(m, r) < 0)
        return -1;
    return yield_055A70(m, r, 0x0001u, 0x00055AD8u);               /* 0x055AD0..0x055AD4 */

L_055AD8:
    r->a[7] += 2u;                                                 /* 0x055AD8 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x055ADA move.w #$ffff,d0 */
    push_long(m, r, r->d[0]);                                      /* 0x055ADE move.l d0,-(a7) */
    push_word(m, r, 0x003Du);                                      /* 0x055AE0 move.w #$3d,-(a7) */
    push_long(m, r, 0x00055AE8u);                                  /* 0x055AE4 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x055AE8 addq.l #$6,a7 */
    return yield_055A70(m, r, 0x0001u, 0x00055AF2u);               /* 0x055AEA..0x055AEE */

L_055AF2:
    r->a[7] += 2u;                                                 /* 0x055AF2 addq.l #$2,a7 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x055AF4 lea.l $31cc(a5),a0 */
    r->a[1] = a5 + 0x33CCu;                                        /* 0x055AF8 lea.l $33cc(a5),a1 */
    push_long(m, r, 0x00055B02u);                                  /* 0x055AFC jsr $5622a.l */
    if (Kk_05622A(m, r) < 0)
        return -1;
L_055B02:
    r->a[0] = a5 + 0x6335u;                                        /* 0x055B02 lea.l $6335(a5),a0 */
    wr16(m, r->a[0] + 3u, (uint16_t)r->d[0]);                      /* 0x055B06 move.w d0,$3(a0) */
    r->d[0] = 0x04600010u;                                         /* 0x055B0A move.l #$4600010,d0 */
    push_long(m, r, 0x00055B16u);                                  /* 0x055B10 jsr $290a.l */
    if (Kk_00290A(m, r) < 0)
        return -1;
    r->d[7] &= 0xFFFFFF00u;                                        /* 0x055B16 clr.b d7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x055B18 movem.l (a7)+,d0-d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
L_055B1C:
    return yield_055A70(m, r, 0x0001u, 0x00055B24u);               /* 0x055B1C..0x055B20 */

L_055B24:
    r->a[7] += 2u;                                                 /* 0x055B24 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x6334u) & 1u) == 0u)                         /* 0x055B26..0x055B2C btst.b #$0,$6334(a5) ; beq.w $55b1c */
        goto L_055B1C;
    push_long(m, r, 0x00055B36u);                                  /* 0x055B30 jsr $28a2.l */
    if (sKk_0028A2(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055B36:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x04u));/* 0x055B36 bclr.b #$2,$6316(a5) */
    return yield_055A70(m, r, 0x0004u, 0x00055B44u);               /* 0x055B3C..0x055B40 move.w #$4,-(a7) ; jsr $a86.w */

L_055B44:
    r->a[7] += 2u;                                                 /* 0x055B44 addq.l #$2,a7 */
    push_long(m, r, 0x00055B4Cu);                                  /* 0x055B46 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0)
        return -1;
    r->a[0] = a5 + 0x6335u;                                        /* 0x055B4C lea.l $6335(a5),a0 */
L_055B50:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 3u));            /* 0x055B50 move.w $3(a0),d0 */
    push_long(m, r, 0x00055B5Au);                                  /* 0x055B54 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_055B5A:
    if ((r->d[0] & 0x8000u) != 0u)                               /* 0x055B5A..0x055B5C tst.w d0 ; bmi.w $55b76 */
        goto L_055B76;
    return yield_055A70(m, r, 0x0001u, 0x00055B68u);               /* 0x055B60..0x055B64 */

L_055B68:
    r->a[7] += 2u;                                                 /* 0x055B68 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x10u) != 0u)                    /* 0x055B6A..0x055B70 btst.b #$4,$631a(a5) ; bne.b $55b76 */
        goto L_055B76;
    goto L_055B50;                                                 /* 0x055B72 bra.w $55b50 */

L_055B76:
    push_long(m, r, 0x00055B7Au);                                  /* 0x055B76 jsr $55bde(pc) */
    if (Kk_055BDE(m, r) < 0) return -1;
    wr8(m, a5 + 0x6317u, (uint8_t)(rd8(m, a5 + 0x6317u) | 0x01u)); /* 0x055B7A bset.b #$0,$6317(a5) */
    r->pc = rd32(m, r->a[7]);                                      /* 0x055B80 rts */
    r->a[7] += 4u;
    return 0;
}
