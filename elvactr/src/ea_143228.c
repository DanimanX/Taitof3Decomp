/* ROM 0x143228: per-frame update of the elevator/floor object at A4 — the
 * "active" variant of the three sibling updates (0x143228, 0x143256,
 * 0x143292) that differ only in how they are armed:
 *
 *   143228  bsr 0x1432F8   velocity integration into A4+0x16 / A4+0x1E
 *   14322C  bsr 0x143382   step the two elevator cursor records (A4+0x24,
 *                          A4+0x42) through their +8 state
 *   143230  bsr 0x1435CC   count the A4+0x60 record timers down
 *   143234  bsr 0x143610   queue one sprite command per active A4+0x60 record
 *   143238  bsr 0x14332A   queue the object's own 0x37E16 sprite command
 *   14323C  bsr 0x143470   queue one command for each player-state sprite
 *                          (0x143494, twice: P1 A5-0x842 / P2 A5+0x9A)
 *   143240  rts
 *
 * 0x143610, 0x143470 and their inner helper 0x143494 are translated here.
 * All three sprite helpers run only while A5+0x1CF2 (the queue counter) is
 * open and (for 0x143610/0x143470) A5+0x34FE is zero.
 *
 * Capture: A4 = 0x41A000 holding one active 0xA-byte record at +0x60 and
 * live cursor records at +0x24/+0x42; A5+0x34FE poked to 0 (it is 0xFFFF in
 * the live P_play5000 state, which would skip every sprite helper), the
 * queue counter to 0x20 and the cursor to 0x41A800. Post: three 18-byte
 * sprite commands at 0x41A7CA..0x41A7FF, the record/timer/cursor writes and
 * the counter 0x20 -> 0x1D. */
#include "ea_auto.h"

/* 0x143494: queue the sprite command for one player-state record. A0 = the
 * player state (P1 A5-0x842 / P2 A5+0x9A), A1 = the object cursor record
 * (A4+0x24 / A4+0x42). Runs only when the state word is negative (active)
 * and the record's +8 state is set. The state's +0x4E picks a ROM row:
 * pointer table 0x143510 (scale 4) and the word table 0x14351C (scale 2);
 * the row is advanced by the record's +0x0A stride * 8. */
static void h_143494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3, a2, a3;
    uint16_t w;

    if ((int16_t)rd16(m, a0) >= 0) {                /* 0x143494 tst.w (a0); bpl */
        r->a[7] += 4u;                              /* 0x14350E rts */
        return;
    }
    if (rd16(m, a1 + 0x08u) == 0u) {                /* 0x14349A tst.w $8(a1); beq */
        r->a[7] += 4u;
        return;
    }
    w = rd16(m, a0 + 0x004Eu);                      /* 0x1434A2 move.w $4e(a0),d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | w;
    a2 = rd32(m, 0x00143510u + (uint32_t)w * 4u);   /* 0x1434A6 (tbl,PC,D0.w*4) */
    d2 = (r->d[2] & 0xFFFF0000u)
       | rd16(m, 0x0014351Cu + (uint32_t)w * 2u);   /* 0x1434AE (tbl,PC,D0.w*2) */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a1 + 0x000Eu); /* 0x1434B6 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a1 + 0x0012u); /* 0x1434BA */
    d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a1 + 0x000Au); /* 0x1434BE */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    if ((uint16_t)d3 != 0u) {                       /* 0x1434C2 beq 0x1434d8 */
        d0 = (d0 & 0xFFFF0000u)
           | (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0012u)); /* 0x1434C6 */
        d1 = (d1 & 0xFFFF0000u)
           | (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0016u)); /* 0x1434CA */
        d2 = (d2 & 0xFFFF0000u)
           | (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu);      /* 0x1434CE */
        d1 = (d1 & 0xFFFF0000u)
           | (uint16_t)((uint16_t)d1 + (uint16_t)d2);          /* 0x1434D6 */
    }
    a2 += (uint32_t)(uint16_t)d3 * 8u;              /* 0x1434D8 lea (a2,d3.w*8) */
    d3 = rd32(m, a2); a2 += 4u;                     /* 0x1434DC move.l (a2)+,d3 */
    d0 = (d0 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d0 + rd16(m, a2));    /* 0x1434DE add.w (a2)+,d0 */
    a2 += 2u;
    d1 = (d1 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d1 + rd16(m, a2));    /* 0x1434E0 add.w (a2)+,d1 */
    a2 += 2u;
    d0 = (d0 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)); /* 0x1434E2 */
    d1 = (d1 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)); /* 0x1434E6 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[2] = a2;
    if (rd16(m, a5 + 0x1CF2u) == 0u) {              /* 0x1434EA beq 0x14350e */
        r->a[7] += 4u;                              /* 0x14350E rts */
        return;
    }
    a3 = rd32(m, a5 + 0x1D04u);                     /* 0x1434F0 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x1434F4 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 1u);                      /* 0x1434F6 move.w #1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)d2);            /* 0x1434FA */
    a3 -= 2u; wr16(m, a3, (uint16_t)d1);            /* 0x1434FC */
    a3 -= 2u; wr16(m, a3, (uint16_t)d0);            /* 0x1434FE */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x143500 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x143502 */
    a3 -= 4u; wr32(m, a3, d3);                      /* 0x143504 move.l d3,-(a3) */
    wr16(m, a5 + 0x1CF2u,
         (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));   /* 0x143506 subq.w #1 */
    wr32(m, a5 + 0x1D04u, a3);                      /* 0x14350A */
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x14350E rts */
}

/* 0x143470: run 0x143494 over the P1 and P2 player-state records. */
static void h_143470(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd16(m, a5 + 0x34FEu) != 0u) {              /* 0x143470 tst.w $34fe(a5) */
        r->a[7] += 4u;                              /* 0x143478 rts */
        return;
    }
    r->a[0] = a5 - 0x0842u;                         /* 0x14347A */
    r->a[1] = a4 + 0x0024u;                         /* 0x14347E */
    push_long(m, r, 0x00143486u);                   /* 0x143482 bsr.w $143494 */
    h_143494(m, r);
    r->a[0] = a5 + 0x009Au;                         /* 0x143486 */
    r->a[1] = a4 + 0x0042u;                         /* 0x14348A */
    push_long(m, r, 0x00143492u);                   /* 0x14348E bsr.w $143494 */
    h_143494(m, r);
    r->a[7] += 4u;                                  /* 0x143492 rts */
}

/* 0x143610: one 0x4E sprite command per active record of the 16 x 0x0A table
 * at A4+0x60, using the long table 0x14367C indexed by the record's state
 * word +0. The record's +4/+6 are object x/y (camera-relative, view offset
 * A5+0x1C9E-0x41C added to x). */
static void h_143610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d0, d1, d2, d3 = r->d[3], d4 = r->d[4], d5 = r->d[5],
             d6 = r->d[6], a2;

    if (rd16(m, a5 + 0x34FEu) != 0u) {              /* 0x143610 tst.w $34fe(a5) */
        r->a[7] += 4u;                              /* 0x143618 rts */
        return;
    }
    a0 = a4 + 0x0060u;                              /* 0x14361A */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x000Fu;         /* 0x143622 move.w #$f,d0 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x1BC4u); /* 0x143626 */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a5 + 0x1BC6u); /* 0x14362A */
    for (;;) {
        d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a0);        /* 0x14362E */
        if ((uint16_t)d3 == 0u)                         /* 0x143630 beq */
            goto next;
        d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a0 + 0x04u); /* 0x143634 */
        d5 = (r->d[5] & 0xFFFF0000u) | rd16(m, a0 + 0x06u); /* 0x143638 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 - (uint16_t)d1); /* 0x14363C */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - (uint16_t)d2); /* 0x14363E */
        d6 = (r->d[6] & 0xFFFF0000u)
           | (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu);  /* 0x143640 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 + (uint16_t)d6); /* 0x143648 */
        if (rd16(m, a5 + 0x1CF2u) == 0u)                /* 0x14364A beq */
            goto next;
        a2 = rd32(m, a5 + 0x1D04u);                     /* 0x143650 */
        a2 -= 2u; wr16(m, a2, 0u);                      /* 0x143654 */
        a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x08u));     /* 0x143656 */
        a2 -= 2u; wr16(m, a2, 0x004Eu);                 /* 0x14365A */
        a2 -= 2u; wr16(m, a2, (uint16_t)d5);            /* 0x14365E */
        a2 -= 2u; wr16(m, a2, (uint16_t)d4);            /* 0x143660 */
        a2 -= 2u; wr16(m, a2, 0u);                      /* 0x143662 */
        a2 -= 2u; wr16(m, a2, 0u);                      /* 0x143664 */
        a2 -= 4u;
        wr32(m, a2, rd32(m, 0x0014367Cu
                         + (uint32_t)(uint16_t)d3 * 4u)); /* 0x143666 */
        wr16(m, a5 + 0x1CF2u,
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));   /* 0x14366A */
        wr32(m, a5 + 0x1D04u, a2);                      /* 0x14366E */
        r->a[2] = a2;
next:
        a0 += 0x000Au;                                  /* 0x143672 */
        d0 = (d0 - 1u) & 0xFFFFu;                       /* 0x143676 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x14367A rts */
}

int Ea_143228(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0014322Cu);                  /* 0x143228 bsr.w $1432f8 */
    Ea_1432F8(m, r);
    push_long(m, r, 0x00143230u);                  /* 0x14322C bsr.w $143382 */
    rc = Ea_143382(m, r);
    if (rc < 0)
        return rc;
    push_long(m, r, 0x00143234u);                  /* 0x143230 bsr.w $1435cc */
    Ea_1435CC(m, r);
    push_long(m, r, 0x00143238u);                  /* 0x143234 bsr.w $143610 */
    h_143610(m, r);
    push_long(m, r, 0x0014323Cu);                  /* 0x143238 bsr.w $14332a */
    Ea_14332A(m, r);
    push_long(m, r, 0x00143240u);                  /* 0x14323C bsr.w $143470 */
    h_143470(m, r);
    r->a[7] += 4u;                                 /* 0x143240 rts */
    return 0;
}
