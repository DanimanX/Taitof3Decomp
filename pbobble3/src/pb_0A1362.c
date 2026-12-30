/* ROM 0x0A1362: main round gameplay frame update dispatcher (state copy, grid/shooters/physics/HUD/render). */
#include "pb_auto.h"

/* ROM 0x0A13A8: update active player score mirrors at 0x41F6B0/0x41F6B4 (or clear when 0x41F863 != 0). */
static int sub_0A13A8(const f3mem_t *m, f3regs_t *r)
{
    uint8_t mode;

    if (rd8(m, 0x0041F863u) != 0u) {                /* 0x0A13A8..0x0A13AE */
        wr8(m, 0x0041F863u, 0u);                    /* 0x0A13B0 clr.b $41f863.l */
        wr32(m, 0x0041F6B0u, 0u);                   /* 0x0A13B6 clr.l $41f6b0.l */
        wr32(m, 0x0041F6B4u, 0u);                   /* 0x0A13BC clr.l $41f6b4.l */
        r->a[7] += 4u;                              /* 0x0A13C2 rts */
        return 0;
    }

    mode = rd8(m, 0x0041F85Eu);                     /* 0x0A13C4..0x0A13E0 */
    if (mode == 1u) {
        r->a[0] = 0x00413410u;                      /* 0x0A13E4 lea.l $413410.l, a0 */
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u)); /* 0x0A13EA move.l $78(a0), $41f6b0.l */
    } else if (mode == 2u) {                        /* 0x0A1402 (no capture reaches it yet, not counted) */
        r->a[0] = 0x00413510u;
        wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u));
    } else if (mode == 3u) {                        /* 0x0A13F4 (no capture reaches it yet, not counted) */
        r->a[0] = 0x00413410u;
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u));
        r->a[0] = 0x00413510u;
        wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u));
    }
    r->a[7] += 4u;                                  /* 0x0A13E2 rts */
    return 0;
}

/* ROM 0x0A81DC: stage active player struct (P1 or P2) and input/flag mirrors into working globals. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 cmpi.b #1,$41f85e.l ; bne.w $a829e */
        a0 = 0x00413410u;                           /* 0x0A81E8 */
        r->a[0] = a0;
        r->a[3] = 0x00415B90u;                      /* 0x0A81EE */
        r->a[4] = 0x00413610u;                      /* 0x0A81F4 */
        wr8(m, 0x0041F831u, rd8(m, 0x00407954u));   /* 0x0A81FA */
        wr8(m, 0x0041F832u, rd8(m, 0x00407955u));   /* 0x0A8204 */
        if (rd8(m, 0x0040AFE4u) != 0u) {            /* 0x0A820E..0x0A8214 */
            wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u)); /* 0x0A8216 */
            wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u)); /* 0x0A8220 */
        }
        if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 2u) { /* 0x0A822A..0x0A823C */
            /* 0x0A823E..0x0A8246 (no capture reaches it yet, not counted) */
            wr8(m, 0x0041F831u, 0u);
            wr8(m, 0x0041F832u, 0u);
        }
        wr8(m, 0x0041F838u, rd8(m, 0x0041F836u));   /* 0x0A824E */
        wr8(m, 0x0041F83Bu, rd8(m, 0x0041F839u));   /* 0x0A8258 */
        wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Cu));   /* 0x0A8262 */
        wr8(m, 0x0041F841u, rd8(m, 0x0041F83Fu));   /* 0x0A826C */
        wr8(m, 0x0041F844u, rd8(m, 0x0041F842u));   /* 0x0A8276 */
        wr8(m, 0x0041F847u, rd8(m, 0x0041F845u));   /* 0x0A8280 */
        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x80u)); /* 0x0A828A bclr #7 */
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));  /* 0x0A8292 bset #0 */
    } else {
        /* 0x0A829E..0x0A8348 (no capture reaches it yet, not counted) */
        a0 = 0x00413510u;
        r->a[0] = a0;
        r->a[3] = 0x004193D0u;
        r->a[4] = 0x004148D0u;
        wr8(m, 0x0041F831u, rd8(m, 0x00407958u));
        wr8(m, 0x0041F832u, rd8(m, 0x00407959u));
        if (rd8(m, 0x0040AFE4u) != 0u) {
            wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));
            wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));
        }
        if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 1u) {
            wr8(m, 0x0041F831u, 0u);
            wr8(m, 0x0041F832u, 0u);
        }
        wr8(m, 0x0041F838u, rd8(m, 0x0041F837u));
        wr8(m, 0x0041F83Bu, rd8(m, 0x0041F83Au));
        wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Du));
        wr8(m, 0x0041F841u, rd8(m, 0x0041F840u));
        wr8(m, 0x0041F844u, rd8(m, 0x0041F843u));
        wr8(m, 0x0041F847u, rd8(m, 0x0041F846u));
        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x80u));
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));
    }

    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));      /* 0x0A8350 */
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));      /* 0x0A8358 */
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));      /* 0x0A8360 */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));      /* 0x0A8368 */
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));      /* 0x0A8370 */
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));      /* 0x0A8378 */
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));      /* 0x0A8380 */
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));      /* 0x0A8388 */
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));      /* 0x0A8390 */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));        /* 0x0A8398 */
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));        /* 0x0A83A0 */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));        /* 0x0A83A8 */
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));        /* 0x0A83B0 */
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));      /* 0x0A83B8 */
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));      /* 0x0A83C0 */
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));        /* 0x0A83C8 */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));        /* 0x0A83D0 */
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));      /* 0x0A83D8 */
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));      /* 0x0A83E0 */
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));        /* 0x0A83E8 */
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));        /* 0x0A83F0 */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));        /* 0x0A83F8 */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));        /* 0x0A8400 */
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));      /* 0x0A8408 */
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));        /* 0x0A8410 */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));        /* 0x0A8418 */
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));        /* 0x0A8420 */

    r->a[7] += 4u;                                  /* 0x0A8428 rts */
    return 0;
}

/* ROM 0x0B5062: dispatch P1 AI controller if 0x40AFE5==1 and 0x41F772==2, else tail-jump to Pb_0B04CA. */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A cmpi.b #1,$40afe5.l ; beq.w $b50be */
        /* 0x0B50BE..0x0B50D2 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F831u, 0u);
        wr8(m, 0x0041F832u, 0u);
        if (rd16(m, 0x0041F772u) == 2u) {
            return -1;                              /* falls into Pb_0B5072 body (0x0B50D4) */
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B50B8 jmp $b04ca.l */
}

/* ROM 0x0A842A: restore P1 state flags and player struct fields from working globals (or Pb_0A8474 for P2). */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A842A..0x0A8432 cmpi.b #1,$41f85e.l ; bne.w $a8474 */
        return Pb_0A8474(m, r);                     /* (no capture reaches it yet, not counted) */
    }

    wr8(m, 0x0041F836u, rd8(m, 0x0041F838u));       /* 0x0A8436 */
    wr8(m, 0x0041F839u, rd8(m, 0x0041F83Bu));       /* 0x0A8440 */
    wr8(m, 0x0041F83Cu, rd8(m, 0x0041F83Eu));       /* 0x0A844A */
    wr8(m, 0x0041F83Fu, rd8(m, 0x0041F841u));       /* 0x0A8454 */
    wr8(m, 0x0041F842u, rd8(m, 0x0041F844u));       /* 0x0A845E */
    wr8(m, 0x0041F845u, rd8(m, 0x0041F847u));       /* 0x0A8468 */

    wr16(m, a0 + 0x32u, rd16(m, 0x0041F7B2u));      /* 0x0A84B0 */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));      /* 0x0A84B8 */
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));      /* 0x0A84C0 */
    wr16(m, a0 + 0x38u, rd16(m, 0x0041F7B6u));      /* 0x0A84C8 */
    wr32(m, a0 + 0xE0u, rd32(m, 0x0041F768u));      /* 0x0A84D0 */
    wr32(m, a0 + 0x40u, rd32(m, 0x0041F684u));      /* 0x0A84D8 */
    wr32(m, a0 + 0x44u, rd32(m, 0x0041F68Cu));      /* 0x0A84E0 */
    wr32(m, a0 + 0x48u, rd32(m, 0x0041F690u));      /* 0x0A84E8 */
    wr8(m, a0 + 0x4Cu, rd8(m, 0x0041F82Eu));        /* 0x0A84F0 */
    wr8(m, a0 + 0x4Du, rd8(m, 0x0041F82Fu));        /* 0x0A84F8 */
    wr8(m, a0 + 0x4Eu, rd8(m, 0x0041F849u));        /* 0x0A8500 */
    wr8(m, a0 + 0x4Fu, rd8(m, 0x0041F84Au));        /* 0x0A8508 */
    wr32(m, a0 + 0x60u, rd32(m, 0x0041F680u));      /* 0x0A8510 */
    wr16(m, a0 + 0x64u, rd16(m, 0x0041F78Cu));      /* 0x0A8518 */
    wr8(m, a0 + 0x66u, rd8(m, 0x0041F824u));        /* 0x0A8520 */
    wr8(m, a0 + 0x67u, rd8(m, 0x0041F82Eu));        /* 0x0A8528 */
    wr16(m, a0 + 0x68u, rd16(m, 0x0041F7AEu));      /* 0x0A8530 */
    wr16(m, a0 + 0x6Au, rd16(m, 0x0041F7B0u));      /* 0x0A8538 */
    wr8(m, a0 + 0x6Cu, rd8(m, 0x0041F82Au));        /* 0x0A8540 */
    wr8(m, a0 + 0x6Du, rd8(m, 0x0041F82Bu));        /* 0x0A8548 */
    wr8(m, a0 + 0x6Eu, rd8(m, 0x0041F855u));        /* 0x0A8550 */
    wr8(m, a0 + 0x6Fu, rd8(m, 0x0041F849u));        /* 0x0A8558 */
    wr32(m, a0 + 0x70u, rd32(m, 0x0041F694u));      /* 0x0A8560 */
    wr8(m, a0 + 0x74u, rd8(m, 0x0041F857u));        /* 0x0A8568 */
    wr8(m, a0 + 0x75u, rd8(m, 0x0041F855u));        /* 0x0A8570 */
    wr8(m, a0 + 0x76u, rd8(m, 0x0041F856u));        /* 0x0A8578 */

    r->a[7] += 4u;                                  /* 0x0A8580 rts */
    return 0;
}

int Pb_0A1362(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A1366u);                   /* 0x0A1362 bsr.w $a13a8 */
    if ((rc = sub_0A13A8(m, r)) < 0) return rc;

    push_long(m, r, 0x000A136Cu);                   /* 0x0A1366 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1372u);                   /* 0x0A136C jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1378u);                   /* 0x0A1372 jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;

    push_long(m, r, 0x000A137Eu);                   /* 0x0A1378 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1384u);                   /* 0x0A137E jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;

    push_long(m, r, 0x000A138Au);                   /* 0x0A1384 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1390u);                   /* 0x0A138A jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1396u);                   /* 0x0A1390 jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;

    push_long(m, r, 0x000A139Cu);                   /* 0x0A1396 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A13A0u);                   /* 0x0A139C bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A13A0 rts */
    return 0;
}
