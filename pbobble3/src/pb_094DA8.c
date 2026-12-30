/* ROM 0x094DA8: set game mode config 0x41F76C/0x41F772 from A5+0x305A and reset playfield/game state via 0x0A638C. */
#include "pb_auto.h"

/* ROM 0x0A64E2: clear object/playfield/score/sprite work RAM buffers. */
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
    if ((rc = sub_0A64E2(m, r)) < 0) return rc;

    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A63A4 cmpi.w #$2, $41f76c.l */
    if (mode != 2u) {                               /* 0x0A63AC beq.b $a63bc */
        uint16_t v = rd16(m, 0x00407B94u);          /* 0x0A63AE move.w $407b94.l, d0 */
        r->d[0] = set_word(r->d[0], v);
        wr8(m, 0x0041F85Eu, (uint8_t)v);            /* 0x0A63B4 move.b d0, $41f85e.l */
    } else {
        /* 0x0A63BC (no capture reaches it yet, not counted) */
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
        /* 0x0A63F8 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F854u, 1u);                    /* 0x0A63F8 move.b #$1, $41f854.l */
    } else if (diff == 3u) {                        /* 0x0A6402 cmpi.w #$3, $407974.l */
        wr8(m, 0x0041F854u, 2u);                    /* 0x0A640C move.b #$2, $41f854.l */
    } else if (diff == 5u) {                        /* 0x0A6416 cmpi.w #$5, $407974.l */
        /* 0x0A6420 (no capture reaches it yet, not counted) */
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

int Pb_094DA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    d0w = (uint16_t)(rd16(m, a5 + 0x305Au) << 2);   /* 0x094DA8..0x094DAC move.w $305a(a5), d0 ; lsl.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, 0x0041F76Cu, rd16(m, (uint32_t)(0x00094DCE + (int32_t)(int16_t)d0w))); /* 0x094DAE */

    push_long(m, r, r->d[0]);                       /* 0x094DB6 movem.l d0, -(a7) */
    push_long(m, r, 0x00094DC0u);                   /* 0x094DBA jsr $a638c.l */
    if ((rc = sub_0A638C(m, r)) < 0) return rc;

    d0w = (uint16_t)rd32(m, r->a[7]);               /* 0x094DC0 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    wr16(m, 0x0041F772u, rd16(m, (uint32_t)(0x00094DD0 + (int32_t)(int16_t)d0w))); /* 0x094DC4 */
    r->a[7] += 4u;                                  /* 0x094DCC rts */
    return 0;
}
