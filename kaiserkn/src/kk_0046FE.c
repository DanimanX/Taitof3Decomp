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
    if (Kk_096ED4(m, r) < 0) return -1;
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
    return (r->pc = 0x00532Cu, Kk_00532C(m, r));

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
