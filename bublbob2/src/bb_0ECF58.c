/* ROM 0x0ECF58: per-frame input/player-join handler. Latches the pads
 * (0xED628), checks the five per-player credit counters, runs the key-repeat
 * delay helpers on the four player records at A5-0x7DBE/BA/B6/B2, then either
 * applies the player-join mask at A5-0x7E68 to the two pad images
 * (A5-0x7D8A/0x7D89) or arms those bits from the credit counters according to
 * the game mode at A5-0x7DC0. Branches that would hand over to the Line-A
 * sound/exit dispatcher (0xED516, 0xED52C) are not translated.
 * The inline models sED406/sED4F0/sED204/sED248 do not pop the return address
 * their bsr pushed; the caller pops it after each call (their rts). */
#include "bb_auto.h"

/* 0x0ED628: latch the pads (see bb_0ED628.c). */
static void sED628(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0, d2, d3;

    d3 = rd8(m, a5 - 0x7DC4u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    d0 = rd8(m, 0x4A0001u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    d2 = rd8(m, 0x4A0002u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d0 = (uint8_t)(d0 & 0xF0u);
    d2 = (uint8_t)(d2 & 0x0Fu);
    d0 = (uint8_t)(d0 | d2);
    wr8(m, a5 - 0x7DC4u, d0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    wr8(m, a5 - 0x7DC3u, d3);
    wr8(m, 0x4A0004u, rd8(m, a5 - 0x7D8Au));
    wr8(m, 0x4A0014u, rd8(m, a5 - 0x7D89u));
    d0 = (uint8_t)~d0;
    d2 = d3;
    d3 = (uint8_t)(d3 & d0);
    wr8(m, a5 - 0x7DC2u, d3);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    d0 = (uint8_t)~d0;
    d2 = (uint8_t)~d2;
    d2 = (uint8_t)(d2 & d0);
    wr8(m, a5 - 0x7DC1u, d2);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
}

/* 0x0ED4F0: advance the key-repeat delay at (A0)+2; bit D1 of byte (A4) is
 * set while the delay is short and cleared in the middle band; at the end the
 * counter byte and the repeat count (A0)+1 are reset. */
static void sED4F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a4 = r->a[4];
    uint8_t d1 = (uint8_t)r->d[1], c;

    c = (uint8_t)(rd8(m, a0 + 2u) + 1u);       /* 0x0ED4F0 addq.b #$1,$2(a0) */
    wr8(m, a0 + 2u, c);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;     /* 0x0ED4F4 move.b $2(a0),d0 */
    c = (uint8_t)(c - 8u);                     /* 0x0ED4F8 subi.b #$8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;
    if ((int8_t)c < 0) {
        wr8(m, a4, (uint8_t)(rd8(m, a4) | (1u << (d1 & 7u))));  /* 0x0ED4FE bset.b d1,(a4) */
        return;                                /* 0x0ED500 bra 0x0ED514 */
    }
    c = (uint8_t)(c - 8u);                     /* 0x0ED502 subi.b #$8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | c;
    if ((int8_t)c < 0) {
        wr8(m, a4, (uint8_t)(rd8(m, a4) & ~(1u << (d1 & 7u)))); /* 0x0ED508 bclr.b d1,(a4) */
        return;
    }
    wr8(m, a0 + 2u, 0u);                       /* 0x0ED50C clr.b $2(a0) */
    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u)); /* 0x0ED510 subq.b #$1,$1(a0) */
}

/* 0x0ED204: set/clear bit D0 of byte (A2) from the delay word at A5-0x7DE0. */
static void sED204(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];
    uint8_t bit = (uint8_t)(r->d[0] & 7u);

    if (rd8(m, a5 - 0x7D8Cu) == 0u && rd16(m, a5 - 0x7DE0u) < 9u) {
        wr8(m, a2, (uint8_t)(rd8(m, a2) | (1u << bit)));  /* 0x0ED216 bset.b d0,(a2) */
    } else {
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~(1u << bit))); /* 0x0ED212 bclr.b d0,(a2) */
    }
}

/* 0x0ED248: set/clear bits 0-1 of byte (A2) from the delay word. */
static void sED248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];

    if (rd8(m, a5 - 0x7D8Cu) == 0u && rd16(m, a5 - 0x7DE0u) < 9u) {
        wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x03u));  /* 0x0ED260 bset.b #0/#1 */
    } else {
        wr8(m, a2, (uint8_t)(rd8(m, a2) & 0xFCu));  /* 0x0ED256 bclr.b #0/#1 */
    }
}

/* 0x0F4E76 / 0x0F4E8C: queue two bytes for the sound CPU (0x0F4F8A). */
static void sF4E76(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x00E4u);                  /* 0x0F4E76 move.b #$e4,-(a7) */
    push_long(m, r, 0x0F4E7Eu);
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E7E addq.l #$2,a7 */
    push_word(m, r, 0x00FFu);                  /* 0x0F4E80 */
    push_long(m, r, 0x0F4E88u);
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E88 */
}

static void sF4E8C(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x00E5u);                  /* 0x0F4E8C move.b #$e5,-(a7) */
    push_long(m, r, 0x0F4E94u);
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;
    push_word(m, r, 0x00FFu);                  /* 0x0F4E96 */
    push_long(m, r, 0x0F4E9Eu);
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;
}

/* 0x0ED406: one player record's "start pressed" step. D2 = the key-repeat
 * bit, A0 = the record, A2 = the credit counters, A4 = the repeat word,
 * D4 = the delay, A3 = the gate word. */
static void sED406(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a2, a3, a4;
    uint16_t d0;

    push_long(m, r, 0x0ED40Au);                /* 0x0ED406 bsr.w $ed4d6 */
    Bb_0ED4D6(m, r);
    a0 = r->a[0]; a2 = r->a[2]; a3 = r->a[3]; a4 = r->a[4];
    if ((r->d[3] & (1u << (r->d[2] & 31u))) == 0u) /* 0x0ED40A btst.l d2,d3 ; beq 0x0ED44C */
        goto L_44C;
    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) + 1u));   /* 0x0ED410 */
    wr8(m, a5 - 0x7D8Eu, (uint8_t)(rd8(m, a5 - 0x7D8Eu) + 1u)); /* 0x0ED414 */
    sF4E76(m, r);                              /* 0x0ED418 jsr $f4e76 */
    wr16(m, a5 - 0x7D90u, (uint16_t)(rd16(m, a5 - 0x7D90u) + 1u)); /* 0x0ED41E */
    wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u)); /* 0x0ED422 addq.w #$1,(a4) */
    d0 = rd16(m, a2);                          /* 0x0ED424 move.w (a2),d0 */
    if (d0 != rd16(m, a4))                     /* 0x0ED426 cmp.w (a4),d0 ; bne 0x0ED44C */
        goto L_44C;
    wr16(m, a4, 0u);                           /* 0x0ED42C clr.w (a4) */
    d0 = (uint16_t)(rd16(m, a5 - 0x7DE0u) + rd16(m, a2 + 2u)); /* 0x0ED42E */
    if ((int16_t)d0 > 9)                       /* 0x0ED436 cmpi.w #$9 ; ble */
        d0 = 9u;                               /* 0x0ED43C moveq #$9,d0 */
    wr16(m, a5 - 0x7DE0u, d0);                 /* 0x0ED43E */
    wr16(m, a3, 0x00F0u);                      /* 0x0ED442 move.w #$f0,(a3) */
    /* 0x0ED446 bsr 0x0ED460: a bare rts */
    goto L_45A;
L_44C:
    if (rd8(m, a5 - 0x7D86u) != 0u) {          /* 0x0ED44C tst.b ; beq 0x0ED45A */
        /* 0x0ED452 move.w -$7de0(a5),d0 ; 0x0ED456 bsr 0x0ED460 (rts) */
    }
L_45A:
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0u;    /* 0x0ED45A move.w #$0,d4 */
}

int Bb_0ECF58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    sED628(m, r);                              /* 0x0ECF58 bsr.w $ed628 */
    if (rd8(m, a5 - 0x7E62u) != 0u)            /* 0x0ECF5C tst.b ; bne 0x0ECF9E */
        goto L_9E;
    if ((rd8(m, a5 - 0x7DC4u) & 1u) == 0u)     /* 0x0ECF62 btst.b #0 ; beq.w 0x0ED52C */
        return -1;                             /* 0x0ED52C: Line-A dispatch, not translated */
    if (rd16(m, a5 - 0x7DDEu) > 9u             /* 0x0ECF6C cmpi.w #$9 ; bhi 0x0ED516 */
        || rd16(m, a5 - 0x7DDCu) > 9u          /* 0x0ECF76 */
        || rd16(m, a5 - 0x7DDAu) > 9u          /* 0x0ECF80 */
        || rd16(m, a5 - 0x7DD8u) > 9u          /* 0x0ECF8A */
        || rd16(m, a5 - 0x7DD6u) > 9u)         /* 0x0ECF94 */
        return -1;                             /* 0x0ED516: Line-A dispatch, not translated */
L_9E:
    push_long(m, r, 0x0ECFA2u);                /* 0x0ECF9E bsr.w $ed54c */
    Bb_0ED54C(m, r);
    if (rd8(m, a5 - 0x7E62u) != 0u)            /* 0x0ECFA2 tst.b ; bne 0x0ED0BC */
        goto L_0BC;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 - 0x7DC4u); /* 0x0ECFAA move.b -$7dc4(a5),d1 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a5 - 0x7DC1u); /* 0x0ECFAE move.b -$7dc1(a5),d3 */
    if (rd8(m, a5 - 0x7DC0u) == 4u)            /* 0x0ECFB2 */
        goto L_26A;
    if (rd8(m, a5 - 0x7DC0u) == 3u)            /* 0x0ECFBC */
        goto L_362;
    goto L_30E;                                /* 0x0ECFC6 bra.w */

    /* ---- game mode 4: four records, delays 0/0x0A/0x14/0x1E ---- */
L_26A:
    r->d[2] = 4u;                              /* 0x0ED26A moveq #$4,d2 */
    r->a[0] = a5 - 0x7DBEu;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = a5 - 0x7DD4u;
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDCu));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0u;
    r->a[3] = 0x400234u;
    push_long(m, r, 0x0ED28Cu);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DDCu, rd16(m, a5 - 0x7DE0u)); /* 0x0ED28C */
    r->d[2] = 5u;                              /* 0x0ED292 moveq #$5,d2 */
    r->a[0] = a5 - 0x7DBAu;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = rd32(m, a5 - 0x7DAEu);
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDAu));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x0Au;
    r->a[3] = 0x400236u;
    push_long(m, r, 0x0ED2B4u);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DDAu, rd16(m, a5 - 0x7DE0u)); /* 0x0ED2B4 */
    r->d[2] = 6u;                              /* 0x0ED2BA moveq #$6,d2 */
    r->a[0] = a5 - 0x7DB6u;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = a5 - 0x7DD0u;
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD8u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x14u;
    r->a[3] = 0x400238u;
    push_long(m, r, 0x0ED2DCu);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DD8u, rd16(m, a5 - 0x7DE0u)); /* 0x0ED2DC */
    r->d[2] = 7u;                              /* 0x0ED2E2 moveq #$7,d2 */
    r->a[0] = a5 - 0x7DB2u;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = rd32(m, a5 - 0x7DAAu);
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD6u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x1Eu;
    r->a[3] = 0x40023Au;
    push_long(m, r, 0x0ED304u);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DD6u, rd16(m, a5 - 0x7DE0u)); /* 0x0ED304 */
    goto L_FCA;                                /* 0x0ED30A bra.w 0x0ECFCA */

    /* ---- default mode: records 0 and 1, delay 0x1E ---- */
L_30E:
    r->d[2] = 4u;                              /* 0x0ED30E moveq #$4,d2 */
    r->a[0] = a5 - 0x7DBEu;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = a5 - 0x7DD4u;
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDEu));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x1Eu;
    r->a[3] = 0x400234u;
    push_long(m, r, 0x0ED330u);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DDEu, rd16(m, a5 - 0x7DE0u)); /* 0x0ED330 */
    r->d[2] = 5u;                              /* 0x0ED336 moveq #$5,d2 */
    r->a[0] = a5 - 0x7DBAu;
    r->a[2] = a5 - 0x7DA0u;
    r->a[4] = rd32(m, a5 - 0x7DAEu);
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDEu));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x1Eu;
    r->a[3] = 0x400234u;
    push_long(m, r, 0x0ED358u);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DDEu, rd16(m, a5 - 0x7DE0u)); /* 0x0ED358 */
    goto L_FCA;                                /* 0x0ED35E bra.w 0x0ECFCA */

    /* ---- game mode 3 ---- */
L_362:
    r->d[2] = 4u;                              /* 0x0ED362 moveq #$4,d2 */
    r->a[0] = a5 - 0x7DBEu;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = a5 - 0x7DD4u;
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDCu));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0u;
    r->a[3] = 0x400234u;
    push_long(m, r, 0x0ED384u);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DDCu, rd16(m, a5 - 0x7DE0u)); /* 0x0ED384 */
    r->d[2] = 5u;                              /* 0x0ED38A moveq #$5,d2 */
    r->a[0] = a5 - 0x7DBAu;
    r->a[2] = a5 - 0x7DA4u;
    r->a[4] = rd32(m, a5 - 0x7DAEu);
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDCu));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0u;
    r->a[3] = 0x400234u;
    push_long(m, r, 0x0ED3ACu);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DDCu, rd16(m, a5 - 0x7DE0u)); /* 0x0ED3AC */
    r->d[2] = 6u;                              /* 0x0ED3B2 moveq #$6,d2 */
    r->a[0] = a5 - 0x7DB6u;
    r->a[2] = a5 - 0x7DA0u;
    r->a[4] = a5 - 0x7DD0u;
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD8u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x1Eu;
    r->a[3] = 0x400238u;
    push_long(m, r, 0x0ED3D4u);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DD8u, rd16(m, a5 - 0x7DE0u)); /* 0x0ED3D4 */
    r->d[2] = 7u;                              /* 0x0ED3DA moveq #$7,d2 */
    r->a[0] = a5 - 0x7DB2u;
    r->a[2] = a5 - 0x7DA0u;
    r->a[4] = rd32(m, a5 - 0x7DAAu);
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD8u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x1Eu;
    r->a[3] = 0x400238u;
    push_long(m, r, 0x0ED3FCu);
    sED406(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    wr16(m, a5 - 0x7DD8u, rd16(m, a5 - 0x7DE0u)); /* 0x0ED3FC */
    goto L_FCA;                                /* 0x0ED402 bra.w 0x0ECFCA */

    /* ---- shared tail: a start key press adds a credit ---- */
L_FCA:
    if ((r->d[3] & 0x02u) != 0u)              /* 0x0ECFCA btst.b #$1,d3 ; bne 0x0ECFE0 */
        goto L_FE0;
    if ((r->d[3] & 0x04u) != 0u)              /* 0x0ECFD0 btst.b #$2,d3 */
        goto L_FE0;
    if ((r->d[3] & 0x08u) != 0u)              /* 0x0ECFD6 btst.b #$3,d3 */
        goto L_FE0;
    goto L_0BC;                                /* 0x0ECFDC bra.w 0x0ED0BC */
L_FE0:
    if (rd8(m, a5 - 0x7DC0u) == 4u)            /* 0x0ECFE0 */
        goto L_058;
    if (rd8(m, a5 - 0x7DC0u) == 3u)            /* 0x0ECFEA */
        goto L_018;
    if (rd16(m, a5 - 0x7DDEu) >= 9u)           /* 0x0ECFF4 cmpi.w #$9 ; bcc 0x0ED0B8 */
        goto L_0B8;
    wr16(m, a5 - 0x7DDEu, (uint16_t)(rd16(m, a5 - 0x7DDEu) + 1u)); /* 0x0ECFFE */
    wr16(m, a5 - 0x7D94u, (uint16_t)(rd16(m, a5 - 0x7D94u) + 1u)); /* 0x0ED002 */
    wr8(m, a5 - 0x7D8Eu, (uint8_t)(rd8(m, a5 - 0x7D8Eu) + 1u));    /* 0x0ED006 */
    sF4E8C(m, r);                              /* 0x0ED00A jsr $f4e8c */
    wr16(m, a5 - 0x7D92u, (uint16_t)(rd16(m, a5 - 0x7D92u) + 1u)); /* 0x0ED010 */
    goto L_0B8;                                /* 0x0ED014 bra.w */
L_018:
    if (rd16(m, a5 - 0x7DDCu) < 9u) {          /* 0x0ED018 cmpi.w #$9 ; bcc 0x0ED02A */
        wr16(m, a5 - 0x7DDCu, (uint16_t)(rd16(m, a5 - 0x7DDCu) + 1u));
        wr8(m, a5 - 0x7D87u, 1u);              /* 0x0ED024 move.b #$1 */
    }
    if (rd16(m, a5 - 0x7DD8u) < 9u) {          /* 0x0ED02A */
        wr16(m, a5 - 0x7DD8u, (uint16_t)(rd16(m, a5 - 0x7DD8u) + 1u));
        wr8(m, a5 - 0x7D87u, 1u);
    }
    if (rd8(m, a5 - 0x7D87u) == 0u)            /* 0x0ED03C tst.b ; beq 0x0ED0B8 */
        goto L_0B8;
    wr16(m, a5 - 0x7D94u, (uint16_t)(rd16(m, a5 - 0x7D94u) + 1u)); /* 0x0ED042 */
    wr8(m, a5 - 0x7D8Eu, (uint8_t)(rd8(m, a5 - 0x7D8Eu) + 1u));    /* 0x0ED046 */
    sF4E8C(m, r);                              /* 0x0ED04A */
    wr16(m, a5 - 0x7D92u, (uint16_t)(rd16(m, a5 - 0x7D92u) + 1u)); /* 0x0ED050 */
    goto L_0B8;                                /* 0x0ED054 */
L_058:
    if (rd16(m, a5 - 0x7DDCu) < 9u) {          /* 0x0ED058 */
        wr16(m, a5 - 0x7DDCu, (uint16_t)(rd16(m, a5 - 0x7DDCu) + 1u));
        wr8(m, a5 - 0x7D87u, 1u);
    }
    if (rd16(m, a5 - 0x7DDAu) < 9u) {          /* 0x0ED06A */
        wr16(m, a5 - 0x7DDAu, (uint16_t)(rd16(m, a5 - 0x7DDAu) + 1u));
        wr8(m, a5 - 0x7D87u, 1u);
    }
    if (rd16(m, a5 - 0x7DD8u) < 9u) {          /* 0x0ED07C */
        wr16(m, a5 - 0x7DD8u, (uint16_t)(rd16(m, a5 - 0x7DD8u) + 1u));
        wr8(m, a5 - 0x7D87u, 1u);
    }
    if (rd16(m, a5 - 0x7DD6u) < 9u) {          /* 0x0ED08E */
        wr16(m, a5 - 0x7DD6u, (uint16_t)(rd16(m, a5 - 0x7DD6u) + 1u));
        wr8(m, a5 - 0x7D87u, 1u);
    }
    if (rd8(m, a5 - 0x7D87u) == 0u)            /* 0x0ED0A0 tst.b ; beq 0x0ED0B8 */
        goto L_0B8;
    wr16(m, a5 - 0x7D94u, (uint16_t)(rd16(m, a5 - 0x7D94u) + 1u)); /* 0x0ED0A6 */
    wr8(m, a5 - 0x7D8Eu, (uint8_t)(rd8(m, a5 - 0x7D8Eu) + 1u));    /* 0x0ED0AA */
    sF4E8C(m, r);                              /* 0x0ED0AE */
    wr16(m, a5 - 0x7D92u, (uint16_t)(rd16(m, a5 - 0x7D92u) + 1u)); /* 0x0ED0B4 */
L_0B8:
    wr8(m, a5 - 0x7D87u, 0u);                  /* 0x0ED0B8 clr.b -$7d87(a5) */

    /* ---- per-player key-repeat delay helpers ---- */
L_0BC:
    if (rd8(m, a5 - 0x7E62u) != 0u)            /* 0x0ED0BC tst.b ; bne.w 0x0ED14C */
        goto L_14C;
    r->a[0] = a5 - 0x7DBEu;                    /* 0x0ED0C4 lea */
    if (rd8(m, r->a[0] + 1u) != 0u) {          /* 0x0ED0C8 tst.b $1(a0) */
        r->a[4] = a5 - 0x7D8Au;                /* 0x0ED0CE lea */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0ED0D2 moveq #$2,d1 */
        push_long(m, r, 0x0ED0D8u);
        sED4F0(m, r);                          /* 0x0ED0D4 bsr.w */
    }
    r->a[0] = a5 - 0x7DBAu;                    /* 0x0ED0D8 lea */
    if (rd8(m, r->a[0] + 1u) != 0u) {          /* 0x0ED0DC */
        r->a[0] = a5 - 0x7DBAu;                /* 0x0ED0E2 */
        r->a[4] = a5 - 0x7D8Au;                /* 0x0ED0E6 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u; /* 0x0ED0EA moveq #$3,d1 */
        if (rd8(m, a5 - 0x7DC0u) == 4u)        /* 0x0ED0EC */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0ED0F4 */
        push_long(m, r, 0x0ED0FAu);
        sED4F0(m, r);                          /* 0x0ED0F6 */
        if ((int8_t)rd8(m, a5 - 0x7DC0u) > 2)  /* 0x0ED0FA cmpi.b #$2 ; ble 0x0ED14C */
            goto L_14C;
    }
    r->a[0] = a5 - 0x7DB6u;                    /* 0x0ED102 lea */
    if (rd8(m, r->a[0] + 1u) != 0u) {          /* 0x0ED106 */
        r->a[0] = a5 - 0x7DB6u;                /* 0x0ED10C */
        r->a[4] = a5 - 0x7D89u;                /* 0x0ED110 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0ED114 moveq #$2,d1 */
        if (rd8(m, a5 - 0x7DC0u) == 4u)        /* 0x0ED116 */
            r->a[4] = a5 - 0x7D8Au;            /* 0x0ED11E lea */
        push_long(m, r, 0x0ED126u);
        sED4F0(m, r);                          /* 0x0ED122 */
    }
    r->a[0] = a5 - 0x7DB2u;                    /* 0x0ED126 lea */
    if (rd8(m, r->a[0] + 1u) != 0u) {          /* 0x0ED12A */
        r->a[0] = a5 - 0x7DB2u;                /* 0x0ED130 */
        r->a[4] = a5 - 0x7D89u;                /* 0x0ED134 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u; /* 0x0ED138 moveq #$3,d1 */
        if (rd8(m, a5 - 0x7DC0u) == 4u) {      /* 0x0ED13A */
            r->a[4] = a5 - 0x7D8Au;            /* 0x0ED142 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0ED146 moveq #$2 */
        }
        push_long(m, r, 0x0ED14Cu);
        sED4F0(m, r);                          /* 0x0ED148 */
    }

L_14C:
    if (rd8(m, a5 - 0x7E68u) != 0u)            /* 0x0ED14C tst.b ; bne */
        goto L_16C;
    if (rd8(m, a5 - 0x7DC0u) == 4u)            /* 0x0ED152 */
        goto L_1BA;
    if (rd8(m, a5 - 0x7DC0u) == 3u)            /* 0x0ED15C */
        goto L_21A;
    goto L_238;                                /* 0x0ED166 bra.w */

L_16C:                                         /* 0x0ED16C: apply the join mask */
    {
        uint8_t d0 = rd8(m, a5 - 0x7E68u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
        wr8(m, a5 - 0x7D8Au, (uint8_t)(rd8(m, a5 - 0x7D8Au) | 0x01u)); /* 0x0ED170 bset.b #0 */
        if ((d0 & 0x01u) != 0u)                                        /* 0x0ED176 btst.b #0,d0 */
            wr8(m, a5 - 0x7D8Au, (uint8_t)(rd8(m, a5 - 0x7D8Au) & ~0x01u)); /* 0x0ED17C bclr.b #0 */
        wr8(m, a5 - 0x7D8Au, (uint8_t)(rd8(m, a5 - 0x7D8Au) | 0x02u)); /* 0x0ED182 bset.b #1 */
        if ((d0 & 0x02u) != 0u)                                        /* 0x0ED188 */
            wr8(m, a5 - 0x7D8Au, (uint8_t)(rd8(m, a5 - 0x7D8Au) & ~0x02u)); /* 0x0ED18E */
        wr8(m, a5 - 0x7D89u, (uint8_t)(rd8(m, a5 - 0x7D89u) | 0x01u)); /* 0x0ED194 bset.b #0 */
        if ((d0 & 0x04u) != 0u)                                        /* 0x0ED19A btst.b #2 */
            wr8(m, a5 - 0x7D89u, (uint8_t)(rd8(m, a5 - 0x7D89u) & ~0x01u)); /* 0x0ED1A0 */
        wr8(m, a5 - 0x7D89u, (uint8_t)(rd8(m, a5 - 0x7D89u) | 0x02u)); /* 0x0ED1A6 bset.b #1 */
        if ((d0 & 0x08u) != 0u)                                        /* 0x0ED1AC btst.b #3 */
            wr8(m, a5 - 0x7D89u, (uint8_t)(rd8(m, a5 - 0x7D89u) & ~0x02u)); /* 0x0ED1B2 */
    }
    r->a[7] += 4u;                             /* 0x0ED1B8 rts */
    return 0;

L_1BA:                                         /* 0x0ED1BA: all four records */
    r->a[2] = a5 - 0x7D8Au;                    /* 0x0ED1BA */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0u;    /* 0x0ED1BE move.b #$0,d0 */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDCu)); /* 0x0ED1C2 */
    push_long(m, r, 0x0ED1CCu);
    sED204(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[2] = a5 - 0x7D8Au;                    /* 0x0ED1CC */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;    /* 0x0ED1D0 move.b #$1,d0 */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDAu)); /* 0x0ED1D4 */
    push_long(m, r, 0x0ED1DEu);
    sED204(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[2] = a5 - 0x7D89u;                    /* 0x0ED1DE */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0u;    /* 0x0ED1E2 */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD8u)); /* 0x0ED1E6 */
    push_long(m, r, 0x0ED1F0u);
    sED204(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[2] = a5 - 0x7D89u;                    /* 0x0ED1F0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;    /* 0x0ED1F4 */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD6u)); /* 0x0ED1F8 */
    push_long(m, r, 0x0ED202u);
    sED204(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[7] += 4u;                             /* 0x0ED202 rts */
    return 0;

L_21A:                                         /* 0x0ED21A: records 0 and 2 */
    r->a[2] = a5 - 0x7D8Au;                    /* 0x0ED21A */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDCu)); /* 0x0ED21E */
    push_long(m, r, 0x0ED228u);
    sED248(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[2] = a5 - 0x7D89u;                    /* 0x0ED228 */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DD8u)); /* 0x0ED22C */
    push_long(m, r, 0x0ED236u);
    sED248(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[7] += 4u;                             /* 0x0ED236 rts */
    return 0;

L_238:                                         /* 0x0ED238: record 0 only */
    r->a[2] = a5 - 0x7D8Au;                    /* 0x0ED238 */
    wr16(m, a5 - 0x7DE0u, rd16(m, a5 - 0x7DDEu)); /* 0x0ED23C */
    push_long(m, r, 0x0ED246u);
    sED248(m, r);
    r->a[7] += 4u;                         /* the inline model's rts */
    r->a[7] += 4u;                             /* 0x0ED246 rts */
    return 0;
}
