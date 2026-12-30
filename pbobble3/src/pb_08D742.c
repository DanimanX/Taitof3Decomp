/* ROM 0x08D742: initialize attract/game entry state via Pb_08D792/Pb_096724 and 0x0A638C before entering the trap #5 main loop. */
#include "pb_auto.h"

/* ROM 0x0A64E2: clear object, playfield, score, and sprite work RAM buffers. */
static int sub_0A64E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00413410u;                      /* 0x0A64E2 lea.l $413410.l, a0 */
    uint32_t a1 = 0x00413510u;                      /* 0x0A64E8 lea.l $413510.l, a1 */
    uint32_t a2;
    uint32_t a3;
    uint16_t i;

    for (i = 0u; i <= 0x003Fu; i++) {               /* 0x0A64EE..0x0A64F6 */
        wr32(m, a0, 0u);
        wr32(m, a1, 0u);
        a0 += 4u;
        a1 += 4u;
    }

    a0 = 0x00413610u;                               /* 0x0A64FA lea.l $413610.l, a0 */
    a1 = 0x004148D0u;                               /* 0x0A6500 lea.l $4148d0.l, a1 */
    for (i = 0u; i <= 0x04AFu; i++) {               /* 0x0A6506..0x0A650E */
        wr32(m, a0, 0u);
        wr32(m, a1, 0u);
        a0 += 4u;
        a1 += 4u;
    }

    a0 = 0x00415B90u;                               /* 0x0A6512 lea.l $415b90.l, a0 */
    a1 = 0x004193D0u;                               /* 0x0A6518 lea.l $4193d0.l, a1 */
    for (i = 0u; i <= 0x0E0Fu; i++) {               /* 0x0A651E..0x0A6526 */
        wr32(m, a0, 0u);
        wr32(m, a1, 0u);
        a0 += 4u;
        a1 += 4u;
    }

    a0 = 0x0041CC10u;                               /* 0x0A652A lea.l $41cc10.l, a0 */
    for (i = 0u; i <= 0x000Fu; i++) {               /* 0x0A6530..0x0A6536 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }

    a0 = 0x0041CC50u;                               /* 0x0A653A lea.l $41cc50.l, a0 */
    for (i = 0u; i <= 0x0017u; i++) {               /* 0x0A6540..0x0A6546 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }

    a0 = 0x0041CCB0u;                               /* 0x0A654A lea.l $41ccb0.l, a0 */
    for (i = 0u; i <= 0x003Fu; i++) {               /* 0x0A6550..0x0A6556 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }

    a0 = 0x0041CDF0u;                               /* 0x0A655A lea.l $41cdf0.l, a0 */
    for (i = 0u; i <= 0x007Fu; i++) {               /* 0x0A6560..0x0A6566 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }

    a0 = 0x0041CFF0u;                               /* 0x0A656A lea.l $41cff0.l, a0 */
    a1 = 0x0041D7F0u;                               /* 0x0A6570 lea.l $41d7f0.l, a1 */
    a2 = 0x0041DFF0u;                               /* 0x0A6576 lea.l $41dff0.l, a2 */
    a3 = 0x0041E7F0u;                               /* 0x0A657C lea.l $41e7f0.l, a3 */
    for (i = 0u; i <= 0x01FFu; i++) {               /* 0x0A6582..0x0A658E */
        wr32(m, a0, 0u);
        wr32(m, a1, 0u);
        wr32(m, a2, 0u);
        wr32(m, a3, 0u);
        a0 += 4u;
        a1 += 4u;
        a2 += 4u;
        a3 += 4u;
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x0A6592 rts */
    return 0;
}

/* ROM 0x0A638C: initialize round/match variables and clear playfield RAM via 0x0A64E2. */
static int sub_0A638C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode;
    uint16_t diff;
    int rc;

    push_long(m, r, r->d[6]);                       /* 0x0A638C movem.l d6, -(a7) */
    wr32(m, 0x0041F74Cu, rd32(m, 0x0041F74Cu) + r->d[7]); /* 0x0A6396 add.l d7, $41f74c.l */
    r->a[7] += 4u;                                  /* 0x0A639C movem.l (a7)+, d6 */

    push_long(m, r, 0x000A63A4u);                   /* 0x0A63A0 bsr.w $a64e2 */
    rc = sub_0A64E2(m, r);
    if (rc < 0) {
        return rc;
    }

    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A63A4 cmpi.w #$2, $41f76c.l */
    if (mode != 2u) {                               /* 0x0A63AC beq.b $a63bc */
        uint16_t v = rd16(m, 0x00407B94u);          /* 0x0A63AE move.w $407b94.l, d0 */
        r->d[0] = set_word(r->d[0], v);
        wr8(m, 0x0041F85Eu, (uint8_t)v);            /* 0x0A63B4 move.b d0, $41f85e.l */
    } else {
        wr8(m, 0x0041F85Eu, 3u);                    /* 0x0A63BC move.b #$3, $41f85e.l */
    }

    wr8(m, 0x0041F85Fu, rd8(m, 0x0041F85Eu));       /* 0x0A63C4 move.b $41f85e.l, $41f85f.l */
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A63CE clr.b $40afca.l */
    if (mode == 1u) {                               /* 0x0A63D4..0x0A63DC */
        wr16(m, 0x0041F772u, 0x000Eu);              /* 0x0A63DE move.w #$e, $41f772.l */
    }

    wr8(m, 0x0041F854u, 2u);                        /* 0x0A63E6 move.b #$2, $41f854.l */
    diff = rd16(m, 0x00407974u);                    /* 0x0A63EE cmpi.w #$1, $407974.l */
    if (diff == 1u) {
        wr8(m, 0x0041F854u, 1u);                    /* 0x0A63F8 move.b #$1, $41f854.l */
    } else if (diff == 3u) {                        /* 0x0A6402 cmpi.w #$3, $407974.l */
        wr8(m, 0x0041F854u, 2u);                    /* 0x0A640C move.b #$2, $41f854.l */
    } else if (diff == 5u) {                        /* 0x0A6416 cmpi.w #$5, $407974.l */
        wr8(m, 0x0041F854u, 3u);                    /* 0x0A6420 move.b #$3, $41f854.l */
    }

    wr8(m, 0x0041F860u, 0u);                        /* 0x0A6428 move.b #$0, $41f860.l */
    wr16(m, 0x0041F780u, 0u);                       /* 0x0A6430 move.w #$0, $41f780.l */
    wr16(m, 0x0041F782u, 0u);                       /* 0x0A6438 move.w #$0, $41f782.l */
    wr16(m, 0x0041F77Eu, 0xFFFFu);                  /* 0x0A6440 move.w #$ffff, $41f77e.l */
    wr16(m, 0x0041F776u, 0u);                       /* 0x0A6448 move.w #$0, $41f776.l */
    wr8(m, 0x0041F858u, 0u);                        /* 0x0A6450 clr.b $41f858.l */
    wr8(m, 0x0041F859u, 0u);                        /* 0x0A6456 clr.b $41f859.l */
    wr16(m, 0x0041F778u, 0u);                       /* 0x0A645C move.w #$0, $41f778.l */
    wr16(m, 0x0041F77Cu, 0u);                       /* 0x0A6464 move.w #$0, $41f77c.l */
    wr16(m, 0x0041F806u, 0xFFFFu);                  /* 0x0A646C move.w #$ffff, $41f806.l */
    wr16(m, 0x0041F804u, 0xFFFFu);                  /* 0x0A6474 move.w #$ffff, $41f804.l */
    wr8(m, 0x0041F850u, 0u);                        /* 0x0A647C clr.b $41f850.l */
    wr8(m, 0x0041F851u, 0u);                        /* 0x0A6482 clr.b $41f851.l */
    wr8(m, 0x0041F852u, 0u);                        /* 0x0A6488 clr.b $41f852.l */
    wr8(m, 0x0041F853u, 0u);                        /* 0x0A648E clr.b $41f853.l */
    wr32(m, 0x0041F6B0u, 0u);                       /* 0x0A6494 clr.l $41f6b0.l */
    wr32(m, 0x0041F6B4u, 0u);                       /* 0x0A649A clr.l $41f6b4.l */
    wr8(m, 0x0041F865u, 0u);                        /* 0x0A64A0 clr.b $41f865.l */
    wr8(m, 0x0041F869u, 0u);                        /* 0x0A64A6 clr.b $41f869.l */
    wr8(m, 0x0041F86Au, 0u);                        /* 0x0A64AC clr.b $41f86a.l */
    wr32(m, 0x0041F760u, 0u);                       /* 0x0A64B2 clr.l $41f760.l */
    wr32(m, 0x0041F764u, 0u);                       /* 0x0A64B8 clr.l $41f764.l */
    wr32(m, 0x0041F6C0u, 0u);                       /* 0x0A64BE clr.l $41f6c0.l */
    wr16(m, 0x0041F7FEu, 0u);                       /* 0x0A64C4 clr.w $41f7fe.l */
    wr8(m, 0x0041F872u, 0u);                        /* 0x0A64CA clr.b $41f872.l */
    wr16(m, 0x0041F7F2u, 0xFFFFu);                  /* 0x0A64D0 move.w #$ffff, $41f7f2.l */
    wr16(m, 0x0041F7F4u, 0xFFFFu);                  /* 0x0A64D8 move.w #$ffff, $41f7f4.l */

    r->a[7] += 4u;                                  /* 0x0A64E0 rts */
    return 0;
}

int Pb_08D742(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0008D746u);                   /* 0x08D742 bsr.w $8d792 */
    rc = Pb_08D792(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x0008D74Cu);                   /* 0x08D746 jsr $96724.l */
    rc = Pb_096724(m, r);
    if (rc < 0) {
        return rc;
    }

    if (rd8(m, a5 + 0x2FE4u) != 0u) {               /* 0x08D74C..0x08D750 tst.b $2fe4(a5) ; bne.b $8d782 */
        push_long(m, r, 0x0008D788u);               /* 0x08D782 jsr $a638c.l */
        rc = sub_0A638C(m, r);
        if (rc < 0) {
            return rc;
        }
        /* Capture stops at 0x08D788 (trap #$5 halt loop, F3_EXIT=08D778,08D788 F3_INJECT_ABORT=1); SP stays at entry_SP. */
        return 0;
    }

    if (rd8(m, a5 + 0x2FE5u) != 0u) {               /* 0x08D752..0x08D756 tst.b $2fe5(a5) ; bne.b $8d760 */
        push_long(m, r, 0x0008D766u);               /* 0x08D760 jsr $a638c.l */
        rc = sub_0A638C(m, r);
        if (rc < 0) {
            return rc;
        }
        wr16(m, 0x0041F780u, 0u);                   /* 0x08D766 clr.w $41f780.l */
        wr16(m, 0x0041F77Eu, 0u);                   /* 0x08D76C clr.w $41f77e.l */
        wr16(m, 0x0041F776u, 0u);                   /* 0x08D772 clr.w $41f776.l */
        /* Capture stops at 0x08D778 (trap #$5 halt loop, F3_EXIT=08D778,08D788 F3_INJECT_ABORT=1); SP stays at entry_SP. */
        return 0;
    }

    /* 0x08D758 jsr $94a36.l (no capture reaches it yet, not counted) */
    return -1;
}
