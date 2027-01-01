/* ROM 0x0900F0: attract/stage transition task body; init scene pointers, clear buffers, sleep 2 frames, and dispatch state callback *(A5+0x2FEE) each frame until NULL. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x090600: load scene descriptor *(A5+0x2FF2)->(0), start palette fade-in via Pb_090132, and arm state 0x090614. */
static int sub_090600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[4] = rd32(m, a5 + 0x2FF2u);                /* 0x090600 movea.l $2ff2(a5), a4 */
    r->a[4] = rd32(m, r->a[4]);                     /* 0x090604 movea.l (a4), a4 */
    push_long(m, r, 0x0009060Au);                   /* 0x090606 bsr.w $90132 */
    if (Pb_090132(m, r) < 0) return -1;
    wr32(m, a5 + 0x2FEEu, 0x00090614u);             /* 0x09060A move.l #$90614, $2fee(a5) */
    r->a[7] += 4u;                                  /* 0x090612 rts */
    return 0;
}

/* ROM 0x090D0E: draw RLE blocks 0x24140 and 0x2421A to 0x612000 and 0x613000 via Pb_0053A0. */
static int sub_090D0E(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);                            /* 0x090D0E clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D10 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D12 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x090D14 move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x090D18 pea.l $612000.l */
    push_long(m, r, 0x00024140u);                   /* 0x090D1E move.l #$24140, -(a7) */
    push_long(m, r, 0x00090D2Au);                   /* 0x090D24 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090D2A lea.l $10(a7), a7 */

    push_word(m, r, 0u);                            /* 0x090D2E clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D30 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D32 clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x090D34 move.w #$24, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x090D38 pea.l $613000.l */
    push_long(m, r, 0x0002421Au);                   /* 0x090D3E move.l #$2421a, -(a7) */
    push_long(m, r, 0x00090D4Au);                   /* 0x090D44 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090D4A lea.l $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x090D4E rts */
    return 0;
}

/* 0x09078A (no capture reaches it yet, not counted) */
static int sub_09078A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;

    push_long(m, r, 0x0009078Eu);                   /* 0x09078A bsr.w $902b2 (no capture reaches it yet, not counted) */
    if (Pb_0902B2(m, r) < 0) return -1;
    a4 = r->a[4];
    wr32(m, a5 + 0x2FFEu, rd32(m, a4 + 0x2Eu));     /* 0x09078E move.l $2e(a4), $2ffe(a5) */
    wr32(m, a5 + 0x3002u, rd32(m, a4 + 0x32u));     /* 0x090794 move.l $32(a4), $3002(a5) */
    wr16(m, a5 + 0x300Eu, rd16(m, a4 + 0x36u));     /* 0x09079A move.w $36(a4), $300e(a5) */
    wr16(m, a5 + 0x3010u, 0u);                      /* 0x0907A0 clr.w $3010(a5) */
    wr32(m, a5 + 0x2FEEu, 0x000907AEu);             /* 0x0907A4 move.l #$907ae, $2fee(a5) */
    r->a[7] += 4u;                                  /* 0x0907AC rts */
    return 0;
}

int Pb_0900F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x000900F0u: goto L_0900F0;
    case 0x00090102u: goto L_090102;
    case 0x00090120u: goto L_090120;
    case 0x00090124u: goto L_090124;
    default: return -1;
    }

L_0900F0:
    wr32(m, a5 + 0x2FF2u, 0x00090EA0u);             /* 0x0900F0 move.l #$90ea0, $2ff2(a5) */
    wr32(m, a5 + 0x2FEEu, 0x00090600u);             /* 0x0900F8 move.l #$90600, $2fee(a5) */
    r->pc = 0x00090100u;                            /* 0x090100 trap #$5 */
    return 0;

L_090102:
    wr16(m, a5 - 0x0640u, 0u);                      /* 0x090102 clr.w -$640(a5) */
    wr16(m, a5 - 0x0638u, 0u);                      /* 0x090106 clr.w -$638(a5) */
    wr16(m, a5 - 0x0650u, 0u);                      /* 0x09010A clr.w -$650(a5) */
    wr16(m, a5 - 0x0648u, 0u);                      /* 0x09010E clr.w -$648(a5) */
    push_long(m, r, 0x00090118u);                   /* 0x090112 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    push_long(m, r, 2u);                            /* 0x090118 move.l #$2, -(a7) */
    r->pc = 0x0009011Eu;                            /* 0x09011E trap #$4 */
    return 0;

L_090120:
    r->a[7] += 4u;                                  /* 0x090120 addq.l #$4, a7 */
    r->pc = 0x00090122u;                            /* 0x090122 trap #$5 */
    return 0;

L_090124:
    d0 = rd32(m, a5 + 0x2FEEu);                     /* 0x090124 move.l $2fee(a5), d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x090128 beq.b $90130 */
        r->pc = 0x00090130u;                        /* 0x090130 rts */
        return 0;
    }
    r->a[0] = d0;                                   /* 0x09012A movea.l d0, a0 */
    push_long(m, r, 0x0009012Eu);                   /* 0x09012C jsr (a0) */
    switch (d0) {
    case 0x00090600u: rc = sub_090600(m, r); break;
    case 0x00090614u: rc = Pb_090614(m, r); break;
    case 0x0009062Au:
        rc = Pb_09062A(m, r);
        if (rc < 0 && r->a[0] == 0x00090D0Eu) {
            if ((rc = sub_090D0E(m, r)) < 0) return rc;
            wr32(m, a5 + 0x2FEEu, 0x00090640u);     /* 0x090636 move.l #$90640, $2fee(a5) */
            r->a[7] += 4u;                          /* 0x09063E rts */
            rc = 0;
        }
        break;
    case 0x00090640u: rc = Pb_090640(m, r); break;
    case 0x000906AEu: rc = Pb_0906AE(m, r); break;
    case 0x000906F6u: rc = Pb_0906F6(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00090752u: rc = Pb_090752(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00090782u: rc = Pb_090782(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x0009078Au: rc = sub_09078A(m, r); break; /* (no capture reaches it yet, not counted) */
    case 0x000907AEu: rc = Pb_0907AE(m, r); break;  /* (no capture reaches it yet, not counted) */
    default: return -1;
    }
    if (rc < 0) return rc;
    r->pc = 0x00090122u;                            /* 0x09012E bra.b $90122 ; trap #$5 */
    return 0;
}
