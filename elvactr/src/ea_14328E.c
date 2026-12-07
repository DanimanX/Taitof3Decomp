/* ROM 0x14328E: one frame of the object's display pipeline. It runs the two
 * physics helpers, the elevator state machine, the 16-timer tick, then emits
 * this object's sprites on the deferred display list:
 *
 *   14328E  bsr.w $1432ac   gravity/particles
 *   143292  bsr.w $1432f8   per-frame velocity integrate
 *   143296  bsr.w $143382   elevator cursor state machine
 *   14329A  bsr.w $1435cc   tick the 16 timers at A4+0x60
 *   14329E  bsr.w $143610   16 ten-byte records -> 18-byte display entries
 *   1432A2  bsr.w $14332a   object box -> one display entry
 *   1432A6  bsr.w $143470   A5-0x842 / A5+0x9A structs -> $143494 entries
 *   1432AA  rts
 *
 * 0x143610 and 0x143470 do nothing (bare rts) while the A5+0x34FE gate word is
 * non-zero. Both append downward from the A5+0x1D04 list pointer and decrement
 * the A5+0x1CF2 slot counter; neither saves any register. */
#include "ea_auto.h"

/* 0x143610: walk the 16 ten-byte records at A4+0x60. A live record (word 0
 * non-zero) becomes an 18-byte display entry, filled downward from the old
 * A5+0x1D04 list pointer: 0, word(A0+8), 0x4E, D5.w, D4.w, 0, 0 and the long
 * table[A0 word 0] from the array at ROM 0x14367C, where
 *   D4.w = word(A0+4) - word(A5+0x1BC4) + (word(A5+0x1C9E) - 0x41C)
 *   D5.w = word(A0+6) - word(A5+0x1BC6). */
static void s_143610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0, a1, a2;
    uint32_t d0, d1, d2, d3, d4, d5, d6;

    if (rd16(m, a5 + 0x34FEu) != 0) {              /* 0x143610 tst.w / beq.w */
        r->a[7] += 4u;                             /* 0x143618 rts */
        return;
    }

    a0 = a4 + 0x0060u;                             /* 0x14361A lea.l $60(a4),a0 */
    a1 = 0x0014367Cu;                              /* 0x14361E lea.l $14367c(pc),a1 */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x000Fu;        /* 0x143622 move.w #$f,d0 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x1BC4u); /* 0x143626 */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a5 + 0x1BC6u); /* 0x14362A */
    d3 = r->d[3]; d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6];
    a2 = r->a[2];

    for (;;) {
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a0);     /* 0x14362E move.w (a0),d3 */
        if ((uint16_t)d3 == 0u)                    /* 0x143630 beq.w $143672 */
            goto next;

        d4 = (d4 & 0xFFFF0000u) | rd16(m, a0 + 4u);            /* 0x143634 */
        d5 = (d5 & 0xFFFF0000u) | rd16(m, a0 + 6u);            /* 0x143638 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 - (uint16_t)d1); /* 0x14363C sub.w d1,d4 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - (uint16_t)d2); /* 0x14363E sub.w d2,d5 */
        d6 = (d6 & 0xFFFF0000u) | rd16(m, a5 + 0x1C9Eu);       /* 0x143640 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 - 0x041Cu); /* 0x143644 subi.w */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 + (uint16_t)d6); /* 0x143648 add.w d6,d4 */

        if (rd16(m, a5 + 0x1CF2u) == 0u)           /* 0x14364A tst.w / beq.b */
            goto next;

        a2 = rd32(m, a5 + 0x1D04u);                /* 0x143650 movea.l $1d04(a5),a2 */
        a2 -= 2u; wr16(m, a2, 0u);                 /* 0x143654 clr.w -(a2) */
        a2 -= 2u; wr16(m, a2, rd16(m, a0 + 8u));   /* 0x143656 move.w $8(a0),-(a2) */
        a2 -= 2u; wr16(m, a2, 0x004Eu);            /* 0x14365A move.w #$4e,-(a2) */
        a2 -= 2u; wr16(m, a2, (uint16_t)d5);       /* 0x14365E move.w d5,-(a2) */
        a2 -= 2u; wr16(m, a2, (uint16_t)d4);       /* 0x143660 move.w d4,-(a2) */
        a2 -= 2u; wr16(m, a2, 0u);                 /* 0x143662 clr.w -(a2) */
        a2 -= 2u; wr16(m, a2, 0u);                 /* 0x143664 clr.w -(a2) */
        a2 -= 4u;                                  /* 0x143666 move.l (a1,d3.w*4),-(a2) */
        wr32(m, a2, rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 4)));
        wr16(m, a5 + 0x1CF2u,                      /* 0x14366A subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a2);                 /* 0x14366E move.l a2,$1d04(a5) */

    next:
        a0 += 0x000Au;                             /* 0x143672 lea.l $a(a0),a0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x143676 dbra d0 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x14367A rts */
}

/* 0x143470: emit the A5-0x842 and A5+0x9A context structs through 0x143494,
 * each paired with its A4-relative sprite state record. */
static void s_143470(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    if (rd16(m, a5 + 0x34FEu) != 0) {              /* 0x143470 tst.w / beq.w */
        r->a[7] += 4u;                             /* 0x143478 rts */
        return;
    }

    r->a[0] = a5 - 0x0842u;                        /* 0x14347A lea.l -$842(a5),a0 */
    r->a[1] = a4 + 0x0024u;                        /* 0x14347E lea.l $24(a4),a1 */
    push_long(m, r, 0x143486u);                    /* 0x143482 bsr.w $143494 */
    Ea_143494(m, r);

    r->a[0] = a5 + 0x009Au;                        /* 0x143486 lea.l $9a(a5),a0 */
    r->a[1] = a4 + 0x0042u;                        /* 0x14348A lea.l $42(a4),a1 */
    push_long(m, r, 0x143492u);                    /* 0x14348E bsr.w $143494 */
    Ea_143494(m, r);

    r->a[7] += 4u;                                 /* 0x143492 rts */
}

int Ea_14328E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x143292u);                    /* 0x14328E bsr.w $1432ac */
    Ea_1432AC(m, r);

    push_long(m, r, 0x143296u);                    /* 0x143292 bsr.w $1432f8 */
    Ea_1432F8(m, r);

    push_long(m, r, 0x14329Au);                    /* 0x143296 bsr.w $143382 */
    if (Ea_143382(m, r) != 0) return -1;

    push_long(m, r, 0x14329Eu);                    /* 0x14329A bsr.w $1435cc */
    Ea_1435CC(m, r);

    push_long(m, r, 0x1432A2u);                    /* 0x14329E bsr.w $143610 */
    s_143610(m, r);

    push_long(m, r, 0x1432A6u);                    /* 0x1432A2 bsr.w $14332a */
    Ea_14332A(m, r);

    push_long(m, r, 0x1432AAu);                    /* 0x1432A6 bsr.w $143470 */
    s_143470(m, r);

    r->a[7] += 4u;                                 /* 0x1432AA rts */
    return 0;
}
