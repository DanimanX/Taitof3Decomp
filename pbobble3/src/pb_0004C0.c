/* ROM 0x0004C0: initialize video/tilemap/palette/VRAM/work-RAM state at boot/reset, clear watchdog 0x4A0000, and tail-jump to 0x000F4C. */
#include "pb_auto.h"

/* ROM 0x005B96: fill 256 words at A1+ with D0.w. */
static int sub_005B96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    int i;

    for (i = 0; i < 256; i++) {                     /* 0x005B96..0x005B9C move.w #$ff,d1 ; move.w d0,(a1)+ ; dbra d1 */
        wr16(m, a1, d0w);
        a1 += 2u;
    }
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x005BA0 rts */
    return 0;
}

/* ROM 0x005AD2: initialize tilemap/line-scroll RAM at 0x624000..0x62BFFF and 0x620000..0x620FFF. */
static int sub_005AD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00005BA2u;                      /* 0x005AD2 lea.l $5ba2(pc), a0 */
    uint32_t a1 = 0x00624000u;                      /* 0x005AD6 lea.l $624000.l, a1 */
    uint16_t d0w = 0u;                              /* 0x005AE0 moveq #$0, d0 */
    uint32_t d0;
    int i, j;

    r->d[3] = set_word(r->d[3], 7u);                /* 0x005ADC move.w #$7, d3 */
    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x005AE2..0x005AE6 tst.w -$628(a5) ; bne.b $5aea */
        d0w = 0x0030u;                              /* 0x005AE8 moveq #$30, d0 */
    }
    wr16(m, a5 - 0x0626u, d0w);                     /* 0x005AEA move.w d0, -$626(a5) */
    d0w = (uint16_t)(d0w + 0x01CEu);                /* 0x005AEE addi.w #$1ce, d0 */
    wr16(m, a5 - 0x0624u, d0w);                     /* 0x005AF2 move.w d0, -$624(a5) */
    r->d[0] = (uint32_t)d0w;

    for (i = 0; i < 8; i++) {                       /* 0x005AF6..0x005B12 */
        r->d[0] = set_word(r->d[0], rd16(m, a0));   /* 0x005AF6 move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x00005AFCu);               /* 0x005AF8 bsr.w $5b96 */
        sub_005B96(m, r);

        r->d[0] = set_word(r->d[0], rd16(m, a0));   /* 0x005AFC move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        push_long(m, r, 0x00005B02u);               /* 0x005AFE bsr.w $5b96 */
        sub_005B96(m, r);

        r->d[0] = set_word(r->d[0], rd16(m, a0));   /* 0x005B02 move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        push_long(m, r, 0x00005B08u);               /* 0x005B04 bsr.w $5b96 */
        sub_005B96(m, r);

        r->d[0] = set_word(r->d[0], rd16(m, a0));   /* 0x005B08 move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        push_long(m, r, 0x00005B0Eu);               /* 0x005B0A bsr.w $5b96 */
        sub_005B96(m, r);

        a1 = r->a[1] + 0x0800u;                     /* 0x005B0E lea.l $800(a1), a1 */
    }

    a1 = 0x00620000u;                               /* 0x005B16 lea.l $620000.l, a1 */
    d0 = 0x0018100Fu;                               /* 0x005B1E..0x005B30 (((0x624000 >> 12) << 10) + 0xf) & 0x7fff in low word */
    for (i = 0; i < 8; i++) {                       /* 0x005B34..0x005B44 */
        for (j = 0; j < 256; j++) {                 /* 0x005B34..0x005B3A */
            wr16(m, a1, (uint16_t)d0);              /* 0x005B38 move.w d0, (a1)+ */
            a1 += 2u;
        }
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28); /* 0x005B3E ror.l #$4, d2 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0400u)); /* 0x005B40 addi.w #$400, d0 */
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[3] = 0x0000FFFFu;

    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x005B48..0x005B4C tst.w -$628(a5) ; bne.w $5b74 */
        wr16(m, 0x00626000u, 0x0800u);              /* 0x005B50 move.w #$800, $626000.l */
        wr16(m, 0x0062B02Eu, 0u);                   /* 0x005B58 clr.w $62b02e.l */
        wr16(m, 0x0062B22Eu, 0u);                   /* 0x005B5E clr.w $62b22e.l */
        wr16(m, 0x0062B42Eu, 0u);                   /* 0x005B64 clr.w $62b42e.l */
        wr16(m, 0x0062B62Eu, 0u);                   /* 0x005B6A clr.w $62b62e.l */
    } else {
        wr16(m, 0x006261FEu, 0x0800u);              /* 0x005B74 move.w #$800, $6261fe.l (no capture reaches it yet, not counted) */
        wr16(m, 0x0062B1D0u, 0u);                   /* 0x005B7C clr.w $62b1d0.l (no capture reaches it yet, not counted) */
        wr16(m, 0x0062B3D0u, 0u);                   /* 0x005B82 clr.w $62b3d0.l (no capture reaches it yet, not counted) */
        wr16(m, 0x0062B5D0u, 0u);                   /* 0x005B88 clr.w $62b5d0.l (no capture reaches it yet, not counted) */
        wr16(m, 0x0062B7D0u, 0u);                   /* 0x005B8E clr.w $62b7d0.l (no capture reaches it yet, not counted) */
    }

    r->a[7] += 4u;                                  /* 0x005B94 rts */
    return 0;
}

/* ROM 0x00593C: clear all playfield and text planes (Pb_00580C..Pb_0058DA). */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_0004C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w;
    int rc;

    wr16(m, a5 - 0x0628u, (uint16_t)r->d[0]);       /* 0x0004C0 move.w d0, -$628(a5) */
    wr8(m, a5 - 0x0697u, 0xFFu);                    /* 0x0004C4 st.b -$697(a5) */

    a0 = 0x00621000u;                               /* 0x0004C8 lea.l $621000.l, a0 */
    wr16(m, a0, 0x00F0u);                           /* 0x0004CE move.w #$f0, (a0)+ */
    a0 += 2u;
    d0w = 0x07FEu;                                  /* 0x0004D2..0x0004D8 (0x1000 >> 1) - 2 */
    r->d[1] = 0u;                                   /* 0x0004DA moveq #$0, d1 */
    do {                                            /* 0x0004DC..0x0004DE move.w d1,(a0)+ ; dbra d0 */
        wr16(m, a0, 0u);
        a0 += 2u;
        d0w--;
    } while (d0w != 0xFFFFu);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    wr8(m, 0x004A0000u, 0u);                        /* 0x0004E2 move.b #$0, $4a0000.l */
    push_long(m, r, 0x000004EEu);                   /* 0x0004EA jsr $5ad2.w */
    if ((rc = sub_005AD2(m, r)) < 0) return rc;
    push_long(m, r, 0x000004F2u);                   /* 0x0004EE jsr $1760.w */
    if ((rc = Pb_001760(m, r)) < 0) return rc;
    push_long(m, r, 0x000004F6u);                   /* 0x0004F2 jsr $5964.w */
    if ((rc = Pb_005964(m, r)) < 0) return rc;
    push_long(m, r, 0x000004FAu);                   /* 0x0004F6 jsr $593c.w */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    push_long(m, r, 0x000004FEu);                   /* 0x0004FA jsr $2d2c.w */
    if ((rc = Pb_002D2C(m, r)) < 0) return rc;
    push_long(m, r, 0x00000502u);                   /* 0x0004FE jsr $2864.w */
    if ((rc = Pb_002864(m, r)) < 0) return rc;
    push_long(m, r, 0x00000506u);                   /* 0x000502 jsr $294c.w */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;
    push_long(m, r, 0x0000050Au);                   /* 0x000506 jsr $17c4.w */
    if ((rc = Pb_0017C4(m, r)) < 0) return rc;

    wr8(m, 0x004A0000u, 0u);                        /* 0x00050A move.b #$0, $4a0000.l */
    push_long(m, r, 0x00000516u);                   /* 0x000512 jsr $a60.w */
    if ((rc = Pb_000A60(m, r)) < 0) return rc;
    push_long(m, r, 0x0000051Au);                   /* 0x000516 jsr $5ad2.w */
    if ((rc = sub_005AD2(m, r)) < 0) return rc;
    push_long(m, r, 0x0000051Eu);                   /* 0x00051A jsr $1760.w */
    if ((rc = Pb_001760(m, r)) < 0) return rc;
    push_long(m, r, 0x00000522u);                   /* 0x00051E jsr $5964.w */
    if ((rc = Pb_005964(m, r)) < 0) return rc;
    push_long(m, r, 0x00000526u);                   /* 0x000522 jsr $593c.w */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    push_long(m, r, 0x0000052Au);                   /* 0x000526 jsr $2d2c.w */
    if ((rc = Pb_002D2C(m, r)) < 0) return rc;

    r->a[0] = 0x0008B49Cu;                          /* 0x00052A lea.l $8b49c.l, a0 */
    push_long(m, r, 0x00000534u);                   /* 0x000530 jsr $2d5e.w */
    if ((rc = Pb_002D5E(m, r)) < 0) return rc;
    push_long(m, r, 0x00000538u);                   /* 0x000534 jsr $2864.w */
    if ((rc = Pb_002864(m, r)) < 0) return rc;
    push_long(m, r, 0x0000053Cu);                   /* 0x000538 jsr $294c.w */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;
    push_long(m, r, 0x00000540u);                   /* 0x00053C jsr $3bfa.w */
    if ((rc = Pb_003BFA(m, r)) < 0) return rc;
    /* Workaround: Pb_00210E in pbobble3/src/pb_00210E.c preserves high word of D1 instead of clearing it at 0x00211C (moveq #9,d1). */
    r->d[1] &= 0x0000FFFFu;
    push_long(m, r, 0x00000544u);                   /* 0x000540 jsr $2558.w */
    if ((rc = Pb_002558(m, r)) < 0) return rc;

    wr8(m, 0x004A0000u, 0u);                        /* 0x000544 move.b #$0, $4a0000.l */
    push_long(m, r, 0x00000552u);                   /* 0x00054C jsr $b924.l */
    if ((rc = Pb_00B924(m, r)) < 0) return rc;

    /* 0x000552 jmp $f4c.l: capture stops at 0x000F4C (F3_EXIT=000F4C F3_INJECT_ABORT=1); SP stays at entry_SP. */
    return 0;
}
