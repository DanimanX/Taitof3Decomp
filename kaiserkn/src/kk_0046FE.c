/* ROM 0x0046FE: clear transition scroll bar/overlay, reset player timer fields, and invoke 0x00532C across task frames.
 * A challenger has joined: show the challenge screen (0x00532C), fade (0x0052B0), call 0x000B98 on the
 * task of each new player (0x11 / 0x12), record the join and go back to the start of the match.
 * 0x00474A / 0x00474E: where 0x00532C / 0x0052B0 return to after their own yields.
 * Exits: r->pc = 0x000A86 (yield) or 0x00434C (new match). */
#include "kk_auto.h"

static int yield_0046FE(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x00532C: set transition flags, draw overlay via Kk_003E3C, and yield one frame. */
static int sKk_00532C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x13CCu, 0xFFu);                                   /* 0x00532C st.b $13cc(a5) */
    wr8(m, a5 + 0x13CEu, 0xFFu);                                   /* 0x005330 st.b $13ce(a5) */
    wr8(m, a5 + 0x13CFu, 0x00u);                                   /* 0x005334 sf.b $13cf(a5) */
    r->d[0] = set_word(r->d[0], 0x1383u);                          /* 0x005338 move.w #$1383,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                          /* 0x00533C move.w #$a0,d2 */
    r->d[3] = 0x00000018u;                                         /* 0x005340 moveq #$18,d3 */
    r->d[4] = 0x000000FFu;                                         /* 0x005342 move.l #$ff,d4 */
    r->d[5] = set_word(r->d[5], 0x034Au);                          /* 0x005348 move.w #$34a,d5 */
    push_long(m, r, 0x00005350u);                                  /* 0x00534C jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0)
        return -1;
    return yield_0046FE(m, r, 0x0001u, 0x00005358u);               /* 0x005350..0x005354 */
}

/* helpers copied from kk_0043A4.c */
/* 0x096C5C: copy length-prefixed sound command packet at A5+0x76A2 into ring buffer at A1. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d0w = rd8(m, a2++);                                   /* 0x096C60..0x096C62 moveq #0,d0 ; move.b (a2)+,d0 */
    uint16_t d1w = (uint16_t)r->d[1];

    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)d0w); /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        if (d0w-- == 0u) {                                         /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2++)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
    }
    r->d[0] = (uint32_t)d0w;                                       /* d0 high word was 0, low ends at 0xFFFF */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
}

/* 0x096ED4: dispatch a sound stop/cleanup command for table entry arg0. */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7];
    uint32_t d0_s = r->d[0], d1_s = r->d[1], d2_s = r->d[2];
    uint32_t a0_s = r->a[0], a1_s = r->a[1], a2_s = r->a[2], a3_s = r->a[3];
    uint16_t d0w, d1w;
    uint32_t a0, a1;
    int16_t disp;

    /* 0x096ED4 movem.l d0-d2/a0-a3,-(a7) */
    push_long(m, r, a3_s);
    push_long(m, r, a2_s);
    push_long(m, r, a1_s);
    push_long(m, r, a0_s);
    push_long(m, r, d2_s);
    push_long(m, r, d1_s);
    push_long(m, r, d0_s);

    d0w = rd16(m, r->a[7] + 0x20u);                                /* 0x096ED8 move.w $20(a7),d0 */
    a1 = 0x00C00000u;                                              /* 0x096EDC lea.l $c00000.l,a1 */
    d1w = rd16(m, a1 + 0x480u) >> 1;                               /* 0x096EE2..0x096EE6 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096EE8 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u);       /* 0x096EEC movea.l (a0,d0.w*4),a0 */
    d0w = rd8(m, a0++);                                            /* 0x096EF0..0x096EF2 moveq #0,d0 ; move.b (a0)+,d0 */
    disp = (int16_t)rd16(m, 0x00096F0Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */
    r->d[0] = (uint32_t)(uint16_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    {
        uint32_t tgt = (uint32_t)(0x00096F0C + disp);
        if (tgt == 0x00096F16u) {
            uint8_t idx = (uint8_t)(rd8(m, r->a[0]) & 0x7Fu);      /* 0x096F16..0x096F1A */
            uint32_t tbl = a5 + 0x7622u;                           /* 0x096F1E lea.l $7622(a5),a2 */
            uint8_t d2b = rd8(m, tbl + idx);                       /* 0x096F22 move.b (a2,d0.w),d2 */
            if (d2b != 0u) {                                       /* 0x096F26 beq.b $96f4c */
                wr8(m, tbl + idx, 0u);                             /* 0x096F28 clr.b (a2,d0.w) */
                wr16(m, a5 + 0x76A2u, 0x0486u);                    /* 0x096F2C..0x096F30 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F34 */
                wr8(m, a5 + 0x76A5u, 0u);                          /* 0x096F36 */
                push_long(m, r, 0x00096F3Eu);                      /* 0x096F3A bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
                wr16(m, a5 + 0x76A2u, 0x0382u);                    /* 0x096F3E..0x096F42 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F46 */
                push_long(m, r, 0x00096F4Cu);                      /* 0x096F48 bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
            }
            r->a[7] += 4u;                                         /* 0x096F4C rts */
        } else if (tgt == 0x00096F4Eu) {
            /* 0x096F4E (not run in this copy, not counted here: validated in another file) */
            uint16_t idx = (uint16_t)((((int16_t)rd8(m, r->a[0]) - 1) << 3));
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((uint8_t)idx + rd8(m, r->a[0] + 2u)));
            uint32_t p3 = a5 + 0x7C0Eu + (uint32_t)(int32_t)(int16_t)idx * 2u;
            if (rd16(m, p3) != 0u) {
                uint32_t p2 = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;
                uint8_t b = rd8(m, p2);
                if (b != 0u) {
                    wr16(m, p3, 0u);
                    wr8(m, p2, 0u);
                    wr16(m, a5 + 0x76A2u, 0x058Fu);
                    wr8(m, a5 + 0x76A4u, rd8(m, r->a[0]));
                    wr8(m, a5 + 0x76A5u, rd8(m, r->a[0] + 2u));
                    wr8(m, a5 + 0x76A6u, b);
                    push_long(m, r, 0x00096F88u);
                    sKk_096C5C(m, r);
                    r->a[7] += 4u;
                }
            }
            r->a[7] += 4u;                                         /* 0x096F88 rts */
        } else if (tgt == 0x00096F8Au) {
            /* 0x096F8A (not counted: impossible, the table holds only the handlers above) */
            r->a[7] += 4u;                                         /* 0x096F8A rts */
        } else {
            return -1;
        }
    }

    d1w = (uint16_t)(r->d[1] << 1);                                /* 0x096F00 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1w);                                     /* 0x096F02 move.w d1,$480(a1) */

    /* 0x096F06 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[0] = d0_s;
    r->d[1] = d1_s;
    r->d[2] = d2_s;
    r->a[0] = a0_s;
    r->a[1] = a1_s;
    r->a[2] = a2_s;
    r->a[3] = a3_s;
    r->a[7] = save_sp + 4u;                                        /* 0x096F0A rts */
    return 0;
}

/* queue the join of player `slot` with 0x0974B4 or 0x097480 */
static int record_join(const f3mem_t *m, f3regs_t *r, uint8_t slot, uint32_t next, int (*log)(const f3mem_t *, f3regs_t *))
{
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));
    r->a[7] -= 2u;
    wr8(m, r->a[7], slot);
    push_long(m, r, next);
    if (log(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

static int stop_music(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    push_word(m, r, rd16(m, r->a[5] + 0x13ACu));
    push_long(m, r, next);
    if (sKk_096ED4(m, r) < 0) return -1;
    r->a[7] += 2u;
    return 0;
}

int Kk_0046FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    uint32_t a0;

    switch (r->pc) {
    case 0x004714u: goto L_004714;
    case 0x0046FEu: goto L_0046FE;
    case 0x004744u: goto L_004744;
    case 0x00474Au: goto L_00474A;
    case 0x00474Eu: goto L_00474E;
    default: return -1;
    }

L_0046FE:
    r->a[7] += 2u;                                                 /* 0x0046FE addq.l #$2,a7 */
    push_long(m, r, 0x0000531Cu);                                  /* 0x004700 move.l #$531c,-(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x004706 move.w #$3,-(a7) */
    push_long(m, r, 0x0000470Eu);                                  /* 0x00470A jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x00470E addq.l #$6,a7 */
    push_long(m, r, 0x00004714u);                                  /* 0x004710 jsr $5226(pc) */
    if (Kk_005226(m, r) < 0)
        return -1;
L_004714:
    a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x004714..0x00471A */
    d0w = 0x00DFu;                                                 /* 0x00471E move.w #$df,d0 */
    d1w = 0x00F0u;                                                 /* 0x004722 move.w #$f0,d1 */
    for (;;) {
        wr16(m, a0, d1w);                                          /* 0x004726 move.w d1,(a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x004728 dbra d0,$4726 */
        if (d0w == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    wr16(m, a5 + 0x31CCu + 0xE4u, 0u);                             /* 0x00472C..0x004730 */
    r->a[0] = a5 + 0x33CCu;                                        /* 0x004734 lea.l $33cc(a5),a0 */
    wr16(m, r->a[0] + 0xE4u, 0u);                                  /* 0x004738 clr.w $e4(a0) */
    return yield_0046FE(m, r, 0x0001u, 0x00004744u);               /* 0x00473C..0x004740 */

L_004744:
    r->a[7] += 2u;                                                 /* 0x004744 addq.l #$2,a7 */
    push_long(m, r, 0x0000474Au);                                  /* 0x004746 jsr $532c(pc) */
    return sKk_00532C(m, r);

L_00474A:
    r->pc = 0x0052B0u;
    push_long(m, r, 0x00474Eu);                                    /* 0x00474A jsr $52b0(pc): it yields */
    return Kk_0052B0(m, r);

L_00474E:
    if (rd8(m, a5 + 0x139Fu) != 0u) {                              /* 0x00474E, 0x004752: player 1 joins */
        push_word(m, r, 0x11u);                                    /* 0x004754 move.w #$11,-(a7) */
        push_long(m, r, 0x00475Cu);                                /* 0x004758 jsr $b98.w */
        r->pc = 0x000B98u;
        if (Kk_000B98(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
        r->a[7] += 2u;                                             /* 0x00475C addq.l #$2,a7 */
        wr8(m, a5 + 0x139Bu, 0xFFu);                               /* 0x00475E st.b $139b(a5) */
        if (rd8(m, a5 + 0x45B0u) == 0u) {                          /* 0x004762, 0x004766 */
            if (record_join(m, r, 0u, 0x004776u, Kk_0974B4) < 0) return -1; /* 0x004768, 0x00476C, 0x004770, 0x004776 */
            r->a[0] = a0 = a5 + 0x31CCu;                           /* 0x004778 lea.l $31cc(a5),a0 */
            wr32(m, a0 + 0xE0u, 0u);                               /* 0x00477C clr.l $e0(a0) */
            wr8(m, a0 + 0xF2u, 0u);                                /* 0x004780 clr.b $f2(a0) */
            wr8(m, a0 + 0xF3u, 0u);                                /* 0x004784 clr.b $f3(a0) */
            wr8(m, a0 + 0xF4u, 0u);                                /* 0x004788, 0x00478C */
        } else {
            if (record_join(m, r, 0u, 0x00479Eu, Kk_097480) < 0) return -1; /* 0x004790, 0x004794, 0x004798, 0x00479E */
        }
    }
    r->pc = 0x00434Cu;
    if (rd8(m, a5 + 0x13A1u) != 0u) {                              /* 0x0047A0, 0x0047A4: player 2 joins */
        push_word(m, r, 0x12u);                                    /* 0x0047A6 move.w #$12,-(a7) */
        push_long(m, r, 0x0047AEu);                                /* 0x0047AA jsr $b98.w */
        r->pc = 0x000B98u;
        if (Kk_000B98(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
        r->pc = 0x00434Cu;
        r->a[7] += 2u;                                             /* 0x0047AE addq.l #$2,a7 */
        wr8(m, a5 + 0x139Cu, 0xFFu);                               /* 0x0047B0 st.b $139c(a5) */
        if (rd8(m, a5 + 0x45B2u) == 0u) {                          /* 0x0047B4, 0x0047B8 */
            if (record_join(m, r, 1u, 0x0047C8u, Kk_0974B4) < 0) return -1; /* 0x0047BA, 0x0047BE, 0x0047C2, 0x0047C8 */
            r->a[0] = a0 = a5 + 0x33CCu;                           /* 0x0047CA lea.l $33cc(a5),a0 */
            wr32(m, a0 + 0xE0u, 0u);                               /* 0x0047CE clr.l $e0(a0) */
            wr8(m, a0 + 0xF2u, 0u);                                /* 0x0047D2 clr.b $f2(a0) */
            wr8(m, a0 + 0xF3u, 0u);                                /* 0x0047D6 clr.b $f3(a0) */
            wr8(m, a0 + 0xF4u, 0u);                                /* 0x0047DA clr.b $f4(a0) */
            return stop_music(m, r, 0x0047E8u);                    /* 0x0047DE, 0x0047E2, 0x0047E8, 0x0047EA */
        }
        if (record_join(m, r, 1u, 0x0047FCu, Kk_097480) < 0) return -1; /* 0x0047EE, 0x0047F2, 0x0047F6, 0x0047FC */
    }
    return stop_music(m, r, 0x004808u);                            /* 0x0047FE, 0x004802, 0x004808, 0x00480A */
}
