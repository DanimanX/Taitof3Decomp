/* ROM 0x025B08: attract-mode demo fight setup and loop task (resets round state, clears/reloads gfx & tasks) */
#include "kk_auto.h"

/* 0x000B56 helper: kill all active tasks matching group word at SP+4 */
static int helper_000B56(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, neg_flag;
    uint32_t a6;

    /* 0x000B56 movem.l d0/a6, -(a7) */
    push_long(m, r, r->a[6]);
    push_long(m, r, r->d[0]);
    /* 0x000B5A move.w $c(a7), d0 */
    d0w = rd16(m, r->a[7] + 0x0Cu);
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x000B5E lea.l $408162.l, a6 */
    a6 = 0x00408162u;
    do {
        /* 0x000B64 tst.w (a6) ; 0x000B66 beq.b $b70 */
        if (rd16(m, a6) != 0u) {
            /* 0x000B68 cmp.w $6(a6), d0 ; 0x000B6C bne.b $b70 */
            if (rd16(m, a6 + 6u) == d0w) {
                /* 0x000B6E clr.w (a6) */
                wr16(m, a6, 0u);
            }
        }
        /* 0x000B70 lea.l $200(a6), a6 */
        a6 += 0x200u;
    } while (a6 < 0x0040E162u); /* 0x000B74 cmpa.l #$40e162, a6 ; 0x000B7A bcs.b $b64 */
    /* 0x000B7C movea.l $40e162.l, a6 */
    a6 = rd32(m, 0x0040E162u);
    r->a[6] = a6;
    /* 0x000B82 tst.w -$2(a6) */
    neg_flag = rd16(m, a6 - 2u);
    /* 0x000B86 movem.l (a7)+, d0/a6 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x000B8A bpl.b $b8e */
    if ((int16_t)neg_flag >= 0) {
        /* 0x000B8E (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x000B8C rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x000CBA helper: kill tasks of group arg, then fall through into Kk_000CC4 */
static int helper_000CBA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x000CBA move.w $4(a7), -(a7) */
    push_word(m, r, rd16(m, r->a[7] + 4u));
    /* 0x000CBE jsr $b56(pc) */
    push_long(m, r, 0x00000CC2u);
    if (helper_000B56(m, r) != 0) return -1;
    /* 0x000CC2 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x000CC4 fall through to Kk_000CC4 */
    return Kk_000CC4(m, r);
}

/* 0x0024D6 helper: clear layer 0 RAM */
static int helper_0024D6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024D6 lea.l $610000.l, a0 */
    r->a[0] = 0x00610000u;
    /* 0x0024DC move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x0024E2 jsr $1fc4.l */
    push_long(m, r, 0x000024E8u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x0024E8 lea.l $62a000.l, a0 */
    r->a[0] = 0x0062A000u;
    /* 0x0024EE move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x0024F4 move.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], 0x003Fu);
    /* 0x0024F8 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x0024FE helper: clear layer 1 RAM */
static int helper_0024FE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024FE lea.l $611000.l, a0 */
    r->a[0] = 0x00611000u;
    /* 0x002504 move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x00250A jsr $1fc4.l */
    push_long(m, r, 0x00002510u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x002510 lea.l $62a200.l, a0 */
    r->a[0] = 0x0062A200u;
    /* 0x002516 move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00251C move.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], 0x003Fu);
    /* 0x002520 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x0025CA helper: mask D1/2 words at (A0)+ with 0xFE00 */
static int helper_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;
    /* 0x0025CA move.w #$fe00, d0 */
    r->d[0] = set_word(r->d[0], 0xFE00u);
    /* 0x0025CE lsr.l #$1, d1 */
    r->d[1] >>= 1;
    /* 0x0025D0 subq.w #$1, d1 */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);
    r->d[1] = set_word(r->d[1], d1w);
    do {
        /* 0x0025D2 and.w d0, (a0)+ */
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFE00u));
        r->a[0] += 2u;
        /* 0x0025D4 dbra d1, $25d2 */
        d1w = (uint16_t)(d1w - 1u);
        r->d[1] = set_word(r->d[1], d1w);
    } while (d1w != 0xFFFFu);
    /* 0x0025D8 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x002526 helper: clear layer 2 RAM */
static int helper_002526(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002526 lea.l $612000.l, a0 */
    r->a[0] = 0x00612000u;
    /* 0x00252C move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x002532 jsr $1fc4.l */
    push_long(m, r, 0x00002538u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x002538 lea.l $62a400.l, a0 */
    r->a[0] = 0x0062A400u;
    /* 0x00253E move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x002544 move.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], 0x003Fu);
    /* 0x002548 jsr $1fc6.l */
    push_long(m, r, 0x0000254Eu);
    if (Kk_001FC6(m, r) != 0) return -1;
    /* 0x00254E lea.l $624400.l, a0 */
    r->a[0] = 0x00624400u;
    /* 0x002554 move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00255A jsr $25ca(pc) */
    push_long(m, r, 0x0000255Eu);
    if (helper_0025CA(m, r) != 0) return -1;
    /* 0x00255E lea.l $628400.l, a0 */
    r->a[0] = 0x00628400u;
    /* 0x002564 adda.w -$7ef8(a5), a0 */
    r->a[0] = (uint32_t)((int32_t)r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    /* 0x002568 move.w #$80, d0 */
    r->d[0] = set_word(r->d[0], 0x0080u);
    /* 0x00256C move.l #$1c0, d1 */
    r->d[1] = 0x000001C0u;
    /* 0x002572 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x00262A helper: clear all BG layers */
static int helper_00262A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00262A jsr $24d6(pc) */
    push_long(m, r, 0x0000262Eu);
    if (helper_0024D6(m, r) != 0) return -1;
    /* 0x00262E jsr $24fe(pc) */
    push_long(m, r, 0x00002632u);
    if (helper_0024FE(m, r) != 0) return -1;
    /* 0x002632 jsr $2526(pc) */
    push_long(m, r, 0x00002636u);
    if (helper_002526(m, r) != 0) return -1;
    /* 0x002636 jsr $2578(pc) */
    push_long(m, r, 0x0000263Au);
    if (Kk_002578(m, r) != 0) return -1;
    /* 0x00263A jsr $25da(pc) */
    push_long(m, r, 0x0000263Eu);
    if (Kk_0025DA(m, r) != 0) return -1;
    /* 0x00263E bra.b $265c ; 0x00265C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096D0A: play sound command unless muted/blocked by game flags. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    /* 0x096D0A tst.b $1398(a5); 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) < 0)
        return Kk_096D1A(m, r);
    /* 0x096D10 btst.b #$6, $3156(a5); 0x096D16 bne.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x000C34: remove task by ID via Kk_000B56 and allocate its replacement via Kk_000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                        /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fall through */
}

/* ROM 0x00A8FE: fade the 7 x 32 colours at 0x626200 + -0x7EF8(a5) one step to black, up to its first yield. */
static int sKk_00A8FE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[3] = 0u;                                                      /* 0x00A8FE moveq #$0, d3 */
    r->d[4] = 0xFu;                                                    /* 0x00A900 moveq #$f, d4 */
    r->d[5] = set_word(r->d[5], 0x001Fu);                              /* 0x00A902 move.w #$1f, d5 */
    r->a[0] = 0x00626200u;                                             /* 0x00A906 lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x00A90C adda.w -$7ef8(a5), a0 */
    r->d[6] = 6u;                                                      /* 0x00A910 moveq #$6, d6 */
L_00A912:
    r->d[7] = 0xFu;                                                    /* 0x00A912 moveq #$f, d7 */
L_00A914:
    if ((int16_t)r->d[7] > (int16_t)r->d[3]) goto L_00A93C;            /* 0x00A914..0x00A916 cmp.w d3, d7 ; bgt.b $a93c */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                     /* 0x00A918..0x00A91A move.w (a0), d1 ; beq.b $a93c */
    if ((uint16_t)r->d[1] == 0u) goto L_00A93C;
    if ((uint16_t)r->d[6] != 0x0006u) goto L_00A936;                   /* 0x00A91C..0x00A920 cmpi.w #$6, d6 ; bne.b $a936 */
    if ((int16_t)r->d[7] <= 7) goto L_00A936;                          /* 0x00A922..0x00A926 cmpi.w #$7, d7 ; ble.b $a936 */
    if ((uint16_t)r->d[1] == 0x00F0u) goto L_00A93C;                   /* 0x00A928..0x00A92C cmpi.w #$f0, d1 ; beq.b $a93c */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0101u)); /* 0x00A92E subi.w #$101, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x00A932 move.w d1, (a0) */
    goto L_00A93C;                                                     /* 0x00A934 bra.b $a93c */
L_00A936:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x1111u)); /* 0x00A936 subi.w #$1111, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x00A93A move.w d1, (a0) */
L_00A93C:
    r->a[0] += 2u;                                                     /* 0x00A93C addq.w #$2, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x00A93E dbra d7, $a914 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00A914;
    r->d[7] = 0xFu;                                                    /* 0x00A942 moveq #$f, d7 */
L_00A944:
    if ((int16_t)r->d[7] < (int16_t)r->d[4]) goto L_00A952;            /* 0x00A944..0x00A946 cmp.w d4, d7 ; blt.b $a952 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                     /* 0x00A948..0x00A94A move.w (a0), d1 ; beq.b $a952 */
    if ((uint16_t)r->d[1] == 0u) goto L_00A952;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x1111u)); /* 0x00A94C subi.w #$1111, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x00A950 move.w d1, (a0) */
L_00A952:
    r->a[0] += 2u;                                                     /* 0x00A952 addq.w #$2, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x00A954 dbra d7, $a944 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00A944;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x00A958 dbra d6, $a912 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_00A912;
    push_word(m, r, 0x0001u);                                          /* 0x00A95C move.w #$1, -(a7) */
    push_long(m, r, 0x0000A964u);                                      /* 0x00A960 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* ROM 0x00A974: fade the same colours one step to white, up to its first yield. */
static int sKk_00A974(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[3] = 0u;                                                      /* 0x00A974 moveq #$0, d3 */
    r->d[4] = 0xFu;                                                    /* 0x00A976 moveq #$f, d4 */
    r->d[5] = set_word(r->d[5], 0x001Fu);                              /* 0x00A978 move.w #$1f, d5 */
    r->a[0] = 0x00626200u;                                             /* 0x00A97C lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x00A982 adda.w -$7ef8(a5), a0 */
    r->d[6] = 6u;                                                      /* 0x00A986 moveq #$6, d6 */
L_00A988:
    r->d[7] = 0xFu;                                                    /* 0x00A988 moveq #$f, d7 */
L_00A98A:
    if ((int16_t)r->d[7] > (int16_t)r->d[3]) goto L_00A9B6;            /* 0x00A98A..0x00A98C cmp.w d3, d7 ; bgt.b $a9b6 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                     /* 0x00A98E move.w (a0), d1 */
    if ((uint16_t)r->d[1] == 0xFFFFu) goto L_00A9B6;                   /* 0x00A990..0x00A994 cmpi.w #$ffff, d1 ; beq.b $a9b6 */
    if ((uint16_t)r->d[6] != 0x0006u) goto L_00A9B0;                   /* 0x00A996..0x00A99A cmpi.w #$6, d6 ; bne.b $a9b0 */
    if ((int16_t)r->d[7] <= 7) goto L_00A9B0;                          /* 0x00A99C..0x00A9A0 cmpi.w #$7, d7 ; ble.b $a9b0 */
    if ((uint16_t)r->d[1] == 0x0FFFu) goto L_00A9B6;                   /* 0x00A9A2..0x00A9A6 cmpi.w #$fff, d1 ; beq.b $a9b6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0101u)); /* 0x00A9A8 addi.w #$101, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x00A9AC move.w d1, (a0) */
    goto L_00A9B6;                                                     /* 0x00A9AE bra.b $a9b6 */
L_00A9B0:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x1111u)); /* 0x00A9B0 addi.w #$1111, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x00A9B4 move.w d1, (a0) */
L_00A9B6:
    r->a[0] += 2u;                                                     /* 0x00A9B6 addq.w #$2, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x00A9B8 dbra d7, $a98a */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00A98A;
    r->d[7] = 0xFu;                                                    /* 0x00A9BC moveq #$f, d7 */
L_00A9BE:
    if ((int16_t)r->d[7] < (int16_t)r->d[4]) goto L_00A9D0;            /* 0x00A9BE..0x00A9C0 cmp.w d4, d7 ; blt.b $a9d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                     /* 0x00A9C2 move.w (a0), d1 */
    if ((uint16_t)r->d[1] == 0xFFFFu) goto L_00A9D0;                   /* 0x00A9C4..0x00A9C8 cmpi.w #$ffff, d1 ; beq.b $a9d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x1111u)); /* 0x00A9CA addi.w #$1111, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x00A9CE move.w d1, (a0) */
L_00A9D0:
    r->a[0] += 2u;                                                     /* 0x00A9D0 addq.w #$2, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x00A9D2 dbra d7, $a9be */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00A9BE;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x00A9D6 dbra d6, $a988 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_00A988;
    push_word(m, r, 0x0001u);                                          /* 0x00A9DA move.w #$1, -(a7) */
    push_long(m, r, 0x0000A9E2u);                                      /* 0x00A9DE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* ROM 0x0507C2: round-transition helper up to its first yield at 0x0507DC. */
static int sKk_0507C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, a5 + 0x45ACu) == 2u && rd16(m, a5 + 0x13A4u) > 1u) { /* 0x0507C2..0x0507D0 */
        /* 0x0507D2 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_word(m, r, 2u);                                           /* 0x0507D8 move.w #$2,-(a7) */
    push_long(m, r, 0x000507E0u);                                  /* 0x0507DC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_025B08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x025B08u: goto L_025B08;
    case 0x025CD8u: goto L_025CD8;
    case 0x00025BB4u: goto L_025BB4;
    case 0x00025C34u: goto L_025C34;
    case 0x00025C4Au: goto L_025C4A;
    case 0x00025C58u: goto L_025C58;
    case 0x00025C8Eu: goto L_025C8E;
    case 0x00025C96u: goto L_025C96;
    case 0x00025D12u: goto L_025D12;
    case 0x00025D26u: goto L_025D26;
    case 0x00025D7Au: goto L_025D7A;
    case 0x00025D90u: goto L_025D90;
    case 0x00025DAAu: goto L_025DAA;
    case 0x00025DC0u: goto L_025DC0;
    case 0x00025DD8u: goto L_025DD8;
    case 0x00025DE4u: goto L_025DE4;
    default: return -1;
    }

L_025B08:
    /* 0x025B08 clr.w $13a6(a5) */
    wr16(m, a5 + 0x13A6u, 0u);
    /* 0x025B0C move.w #$20, $13be(a5) */
    wr16(m, a5 + 0x13BEu, 0x0020u);
    /* 0x025B12 move.w #$2, $13bc(a5) */
    wr16(m, a5 + 0x13BCu, 0x0002u);
    /* 0x025B18 move.w $13c2(a5), -$1e96(a5) */
    wr16(m, a5 - 0x1E96u, rd16(m, a5 + 0x13C2u));
    /* 0x025B1E lea.l $31cc(a5), a0 */
    r->a[0] = a5 + 0x31CCu;
    /* 0x025B22 lea.l $33cc(a5), a1 */
    r->a[1] = a5 + 0x33CCu;
    /* 0x025B26 clr.l $e0(a0) */
    wr32(m, r->a[0] + 0xE0u, 0u);
    /* 0x025B2A clr.l $e0(a1) */
    wr32(m, r->a[1] + 0xE0u, 0u);
    /* 0x025B2E clr.w $e6(a0) */
    wr16(m, r->a[0] + 0xE6u, 0u);
    /* 0x025B32 clr.w $e6(a1) */
    wr16(m, r->a[1] + 0xE6u, 0u);
    /* 0x025B36 sf.b $139a(a5) */
    wr8(m, a5 + 0x139Au, 0u);
    /* 0x025B3A clr.w $13a4(a5) */
    wr16(m, a5 + 0x13A4u, 0u);
    /* 0x025B3E lea.l $31cc(a5), a0 */
    r->a[0] = a5 + 0x31CCu;
    /* 0x025B42 lea.l $33cc(a5), a1 */
    r->a[1] = a5 + 0x33CCu;
    /* 0x025B46 clr.w $e4(a0) */
    wr16(m, r->a[0] + 0xE4u, 0u);
    /* 0x025B4A clr.w $e4(a1) */
    wr16(m, r->a[1] + 0xE4u, 0u);
    /* 0x025B4E move.w #$9, -(a7) */
    push_word(m, r, 0x0009u);
    /* 0x025B52 jsr $cba.w */
    push_long(m, r, 0x00025B56u);
    if (helper_000CBA(m, r) != 0) return -1;
    /* 0x025B56 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025B58 move.w #$5, -(a7) */
    push_word(m, r, 0x0005u);
    /* 0x025B5C jsr $cd2.w */
    push_long(m, r, 0x00025B60u);
    if (Kk_000CD2(m, r) != 0) return -1;
    /* 0x025B60 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025B62 jsr $262a.w */
    push_long(m, r, 0x00025B66u);
    if (helper_00262A(m, r) != 0) return -1;
    /* 0x025B66 jsr $268e.w */
    push_long(m, r, 0x00025B6Au);
    if (Kk_00268E(m, r) != 0) return -1;
    /* 0x025B6A jsr $3d2.w */
    push_long(m, r, 0x00025B6Eu);
    if (Kk_0003D2(m, r) != 0) return -1;
    /* 0x025B6E addq.w #$1, $13a4(a5) */
    wr16(m, a5 + 0x13A4u, (uint16_t)(rd16(m, a5 + 0x13A4u) + 1u));
    /* 0x025B72 clr.w $13a8(a5) */
    wr16(m, a5 + 0x13A8u, 0u);
    /* 0x025B76 sf.b $13a2(a5) */
    wr8(m, a5 + 0x13A2u, 0u);
    /* 0x025B7A sf.b -$7ea0(a5) */
    wr8(m, a5 - 0x7EA0u, 0u);
    /* 0x025B7E jsr $26ba.w */
    push_long(m, r, 0x00025B82u);
    if (Kk_0026BA(m, r) != 0) return -1;
    /* 0x025B82 move.l #$3d5e0, -(a7) */
    push_long(m, r, 0x0003D5E0u);
    /* 0x025B88 move.w #$3, -(a7) */
    push_word(m, r, 0x0003u);
    /* 0x025B8C jsr $cdc.w */
    push_long(m, r, 0x00025B90u);
    if (Kk_000CDC(m, r) != 0) return -1;
    /* 0x025B90 addq.l #$6, a7 */
    r->a[7] += 6u;
    /* 0x025B92 move.l #$3d45e, -(a7) */
    push_long(m, r, 0x0003D45Eu);
    /* 0x025B98 move.w #$3, -(a7) */
    push_word(m, r, 0x0003u);
    /* 0x025B9C jsr $cc4.w */
    push_long(m, r, 0x00025BA0u);
    if (Kk_000CC4(m, r) != 0) return -1;
    /* 0x025BA0 addq.l #$6, a7 */
    r->a[7] += 6u;
    /* 0x025BA2 move.w #$b, -(a7) */
    push_word(m, r, 0x000Bu);
    /* 0x025BA6 jsr $cba.w */
    push_long(m, r, 0x00025BAAu);
    if (helper_000CBA(m, r) != 0) return -1;
    /* 0x025BAA addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025BAC move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x025BB0 jsr $a86.w */
    push_long(m, r, 0x00025BB4u);
    r->pc = 0x000A86u;
    return 0;

L_025BB4:
    r->a[7] += 2u;                                                     /* 0x025BB4 addq.l #$2, a7 */
    r->a[0] = a5 + 0x31CCu;                                            /* 0x025BB6 lea.l $31cc(a5), a0 */
    r->d[0] = set_word(r->d[0], 0x00DFu);                              /* 0x025BBA move.w #$df, d0 */
L_025BBE:
    wr8(m, r->a[0], 0u);                                               /* 0x025BBE clr.b (a0)+ */
    r->a[0] += 1u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x025BC0 dbra d0, $25bbe */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_025BBE;
    r->a[0] = a5 + 0x33CCu;                                            /* 0x025BC4 lea.l $33cc(a5), a0 */
    r->d[0] = set_word(r->d[0], 0x00DFu);                              /* 0x025BC8 move.w #$df, d0 */
L_025BCC:
    wr8(m, r->a[0], 0u);                                               /* 0x025BCC clr.b (a0)+ */
    r->a[0] += 1u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x025BCE dbra d0, $25bcc */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_025BCC;
    wr16(m, a5 + 0x3948u, 0u);                                         /* 0x025BD2 clr.w $3948(a5) */
    wr16(m, a5 + 0x39B4u, 0u);                                         /* 0x025BD6 clr.w $39b4(a5) */
    r->a[0] = a5 + 0x33CCu;                                            /* 0x025BDA lea.l $33cc(a5), a0 */
L_025BDE:
    push_long(m, r, 0x00025BE2u);                                      /* 0x025BDE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x025BE2 andi.w #$f, d0 */
    if ((int16_t)r->d[0] >= 9) goto L_025BDE;                          /* 0x025BE6..0x025BEA cmpi.w #$9, d0 ; bge.b $25bde */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x00025AE8u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x025BEC move.b $fefa(a16, d0.w), d0 */
    if ((uint8_t)r->d[0] == rd8(m, a5 + 0x40C4u)) goto L_025BDE;       /* 0x025BF2..0x025BF6 cmp.b $40c4(a5), d0 ; beq.b $25bde */
    if ((uint8_t)r->d[0] == rd8(m, a5 + 0x40C5u)) goto L_025BDE;       /* 0x025BF8..0x025BFC cmp.b $40c5(a5), d0 ; beq.b $25bde */
    wr8(m, r->a[0] + 0xE8u, (uint8_t)r->d[0]);                         /* 0x025BFE move.b d0, $e8(a0) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x025C02 move.b d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x025C04 andi.w #$ff, d1 */
    r->a[0] = a5 + 0x31CCu;                                            /* 0x025C08 lea.l $31cc(a5), a0 */
L_025C0C:
    push_long(m, r, 0x00025C10u);                                      /* 0x025C0C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x025C10 andi.w #$f, d0 */
    if ((int16_t)r->d[0] >= 9) goto L_025C0C;                          /* 0x025C14..0x025C18 cmpi.w #$9, d0 ; bge.b $25c0c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x00025AE8u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x025C1A move.b $fecc(a16, d0.w), d0 */
    if ((uint8_t)r->d[0] == rd8(m, a5 + 0x40C4u)) goto L_025C0C;       /* 0x025C20..0x025C24 cmp.b $40c4(a5), d0 ; beq.b $25c0c */
    if ((uint8_t)r->d[0] == rd8(m, a5 + 0x40C5u)) goto L_025C0C;       /* 0x025C26..0x025C2A cmp.b $40c5(a5), d0 ; beq.b $25c0c */
    wr8(m, r->a[0] + 0xE8u, (uint8_t)r->d[0]);                         /* 0x025C2C move.b d0, $e8(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x025C30 andi.w #$ff, d0 */
L_025C34:
    if ((uint16_t)r->d[1] != (uint16_t)r->d[0]) goto L_025C3C;         /* 0x025C34..0x025C36 cmp.w d0, d1 ; bne.b $25c3c */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] ^ 0x0100u)); /* 0x025C38 eori.w #$100, d1 */
L_025C3C:
    wr8(m, a5 + 0x40C4u, (uint8_t)r->d[0]);                            /* 0x025C3C move.b d0, $40c4(a5) */
    wr8(m, a5 + 0x40C5u, (uint8_t)r->d[1]);                            /* 0x025C40 move.b d1, $40c5(a5) */
    push_long(m, r, 0x00025C4Au);                                      /* 0x025C44 jsr $43434.l */
    r->pc = 0x00043434u;
    if (Kk_043434(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_025C4A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x40C5u);          /* 0x025C4A move.b $40c5(a5), d0 */
    wr8(m, a5 + 0x45ADu, (uint8_t)r->d[0]);                            /* 0x025C4E move.b d0, $45ad(a5) */
    push_long(m, r, 0x00025C58u);                                      /* 0x025C52 jsr $50682.l */
    r->pc = 0x00050682u;
    if (Kk_050682(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_025C58:
    push_long(m, r, 0x00025C5Eu);                                      /* 0x025C58 jsr $80bac.l */
    if (Kk_080BAC(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x025C5E move.w d0, d1 */
    r->a[2] = a5 + 0x31CCu;                                            /* 0x025C60 lea.l $31cc(a5), a2 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[1]);                        /* 0x025C64 move.w d1, $4(a2) */
    wr16(m, r->a[2] + 0x4u, (uint16_t)(rd16(m, r->a[2] + 0x4u) + 0x0050u)); /* 0x025C68 addi.w #$50, $4(a2) */
    push_long(m, r, 0x00025C74u);                                      /* 0x025C6E jsr $c90c.l */
    if (Kk_00C90C(m, r) < 0) return -1;
    r->a[2] = a5 + 0x33CCu;                                            /* 0x025C74 lea.l $33cc(a5), a2 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[1]);                        /* 0x025C78 move.w d1, $4(a2) */
    wr16(m, r->a[2] + 0x4u, (uint16_t)(rd16(m, r->a[2] + 0x4u) - 0x0050u)); /* 0x025C7C subi.w #$50, $4(a2) */
    push_long(m, r, 0x00025C88u);                                      /* 0x025C82 jsr $c90c.l */
    if (Kk_00C90C(m, r) < 0) return -1;
    push_long(m, r, 0x00025C8Eu);                                      /* 0x025C88 jsr $507c2.l */
    if (sKk_0507C2(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_025C8E:
    push_word(m, r, 0x0001u);                                          /* 0x025C8E move.w #$1, -(a7) */
    push_long(m, r, 0x00025C96u);                                      /* 0x025C92 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025C96:
    r->a[7] += 2u;                                                     /* 0x025C96 addq.l #$2, a7 */
    r->a[0] = a5 + 0x31CCu;                                            /* 0x025C98 lea.l $31cc(a5), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE8u);       /* 0x025C9C move.b $e8(a0), d0 */
    push_long(m, r, 0x00025CA4u);                                      /* 0x025CA0 jsr $25e12(pc) */
    if (Kk_025E12(m, r) < 0) return -1;
    r->a[0] = a5 + 0x33CCu;                                            /* 0x025CA4 lea.l $33cc(a5), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0xE8u);       /* 0x025CA8 move.b $e8(a0), d0 */
    push_long(m, r, 0x00025CB0u);                                      /* 0x025CAC jsr $25e12(pc) */
    if (Kk_025E12(m, r) < 0) return -1;
    push_long(m, r, 0x004131CCu);                                      /* 0x025CB0 move.l #$4131cc, -(a7) */
    push_word(m, r, 0x0006u);                                          /* 0x025CB6 move.w #$6, -(a7) */
    push_long(m, r, 0x00025CBEu);                                      /* 0x025CBA jsr $c34.w */
    if (sKk_000C34(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x025CBE addq.l #$6, a7 */
    push_long(m, r, 0x004133CCu);                                      /* 0x025CC0 move.l #$4133cc, -(a7) */
    push_word(m, r, 0x0007u);                                          /* 0x025CC6 move.w #$7, -(a7) */
    push_long(m, r, 0x00025CCEu);                                      /* 0x025CCA jsr $c34.w */
    if (sKk_000C34(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x025CCE addq.l #$6, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x025CD0 move.w #$1, -(a7) */
    push_long(m, r, 0x00025CD8u);                                      /* 0x025CD4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_025CD8:
    /* 0x025CD8 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CDA move.w #$3e, -(a7) */
    push_word(m, r, 0x003Eu);
    /* 0x025CDE jsr $c4c.w */
    push_long(m, r, 0x00025CE2u);
    if (Kk_000C4C(m, r) != 0) return -1;
    /* 0x025CE2 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CE4 move.w #$8, -(a7) */
    push_word(m, r, 0x0008u);
    /* 0x025CE8 jsr $c4c.w */
    push_long(m, r, 0x00025CECu);
    if (Kk_000C4C(m, r) != 0) return -1;
    /* 0x025CEC addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CEE move.w #$e, -(a7) */
    push_word(m, r, 0x000Eu);
    /* 0x025CF2 jsr $c4c.w */
    push_long(m, r, 0x00025CF6u);
    if (Kk_000C4C(m, r) != 0) return -1;
    /* 0x025CF6 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CF8 btst.b #$2, $3161(a5) ; 0x025CFE beq.b $25d0a */
    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {
        /* 0x025D00 move.w #$65, -(a7) */
        push_word(m, r, 0x0065u);
        /* 0x025D04 jsr $cba.w */
        push_long(m, r, 0x00025D08u);
        if (helper_000CBA(m, r) != 0) return -1;
        /* 0x025D08 addq.l #$2, a7 */
        r->a[7] += 2u;
    }
    /* 0x025D0A move.w #$a, -(a7) */
    push_word(m, r, 0x000Au);
    /* 0x025D0E jsr $a86.w */
    push_long(m, r, 0x00025D12u);
    r->pc = 0x000A86u;
    return 0;

L_025D12:
    r->a[7] += 2u;                                                     /* 0x025D12 addq.l #$2, a7 */
    r->a[0] = a5 + 0x31CCu;                                            /* 0x025D14 lea.l $31cc(a5), a0 */
    r->a[1] = a5 + 0x33CCu;                                            /* 0x025D18 lea.l $33cc(a5), a1 */
    push_long(m, r, r->a[1]);                                          /* 0x025D1C movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x00025D26u);                                      /* 0x025D20 jsr $a8fe.l */
    if (sKk_00A8FE(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_025D26:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x025D26 movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    wr16(m, r->a[0] + 0x58u, 0u);                                      /* 0x025D2A clr.w $58(a0) */
    wr16(m, r->a[1] + 0x58u, 0u);                                      /* 0x025D2E clr.w $58(a1) */
    wr16(m, r->a[0] + 0x60u, 0x0064u);                                 /* 0x025D32 move.w #$64, $60(a0) */
    wr16(m, r->a[1] + 0x60u, 0x0064u);                                 /* 0x025D38 move.w #$64, $60(a1) */
    push_long(m, r, 0x00025D42u);                                      /* 0x025D3E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x025D42 andi.w #$ff, d0 */
    wr16(m, r->a[0] + 0xECu, (uint16_t)r->d[0]);                       /* 0x025D46 move.w d0, $ec(a0) */
    push_long(m, r, 0x00025D4Eu);                                      /* 0x025D4A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x025D4E andi.w #$ff, d0 */
    wr16(m, r->a[1] + 0xECu, (uint16_t)r->d[0]);                       /* 0x025D52 move.w d0, $ec(a1) */
    push_long(m, r, 0x00000003u);                                      /* 0x025D56 move.l #$3, -(a7) */
    push_word(m, r, 0x0018u);                                          /* 0x025D5C move.w #$18, -(a7) */
    push_long(m, r, 0x00025D64u);                                      /* 0x025D60 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x025D64 addq.l #$6, a7 */
    push_word(m, r, 0x01E1u);                                          /* 0x025D66 move.w #$1e1, -(a7) */
    push_long(m, r, 0x00025D70u);                                      /* 0x025D6A jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x025D70 addq.l #$2, a7 */
    push_word(m, r, 0x0032u);                                          /* 0x025D72 move.w #$32, -(a7) */
    push_long(m, r, 0x00025D7Au);                                      /* 0x025D76 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025D7A:
    r->a[7] += 2u;                                                     /* 0x025D7A addq.l #$2, a7 */
    push_word(m, r, 0x01E2u);                                          /* 0x025D7C move.w #$1e2, -(a7) */
    push_long(m, r, 0x00025D86u);                                      /* 0x025D80 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x025D86 addq.l #$2, a7 */
    push_word(m, r, 0x0032u);                                          /* 0x025D88 move.w #$32, -(a7) */
    push_long(m, r, 0x00025D90u);                                      /* 0x025D8C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025D90:
    r->a[7] += 2u;                                                     /* 0x025D90 addq.l #$2, a7 */
    push_long(m, r, 0x000054C0u);                                      /* 0x025D92 move.l #$54c0, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x025D98 move.w #$3, -(a7) */
    push_long(m, r, 0x00025DA0u);                                      /* 0x025D9C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x025DA0 addq.l #$6, a7 */
    push_word(m, r, 0x0014u);                                          /* 0x025DA2 move.w #$14, -(a7) */
    push_long(m, r, 0x00025DAAu);                                      /* 0x025DA6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025DAA:
    r->a[7] += 2u;                                                     /* 0x025DAA addq.l #$2, a7 */
    push_word(m, r, 0x01E6u);                                          /* 0x025DAC move.w #$1e6, -(a7) */
    push_long(m, r, 0x00025DB6u);                                      /* 0x025DB0 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x025DB6 addq.l #$2, a7 */
    push_word(m, r, 0x0028u);                                          /* 0x025DB8 move.w #$28, -(a7) */
    push_long(m, r, 0x00025DC0u);                                      /* 0x025DBC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025DC0:
    r->a[7] += 2u;                                                     /* 0x025DC0 addq.l #$2, a7 */
    wr8(m, a5 + 0x13A2u, 0xFFu);                                       /* 0x025DC2 st.b $13a2(a5) */
    r->d[7] = set_word(r->d[7], 0x04AFu);                              /* 0x025DC6 move.w #$4af, d7 */
L_025DCA:
    if (rd8(m, a5 + 0x139Au) != 0u) goto L_025DDE;                     /* 0x025DCA..0x025DCE tst.b $139a(a5) ; bne.b $25dde */
    push_word(m, r, 0x0001u);                                          /* 0x025DD0 move.w #$1, -(a7) */
    push_long(m, r, 0x00025DD8u);                                      /* 0x025DD4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025DD8:
    r->a[7] += 2u;                                                     /* 0x025DD8 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x025DDA dbra d7, $25dca */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_025DCA;
L_025DDE:
    push_long(m, r, 0x00025DE4u);                                      /* 0x025DDE jsr $a974.l */
    if (sKk_00A974(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_025DE4:
    push_long(m, r, 0x00025DEAu);                                      /* 0x025DE4 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    push_long(m, r, 0x00025DEEu);                                      /* 0x025DEA jsr $d0c.w */
    if (Kk_000D0C(m, r) < 0) return -1;
    push_word(m, r, 0x0047u);                                          /* 0x025DEE move.w #$47, -(a7) */
    push_long(m, r, 0x00025DF6u);                                      /* 0x025DF2 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x025DF6 addq.l #$2, a7 */
    push_long(m, r, 0x00025DFEu);                                      /* 0x025DF8 jsr $96f9e.l */
    if (Kk_096F9E(m, r) < 0) return -1;
    push_long(m, r, 0x00025E02u);                                      /* 0x025DFE jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x00025E06u);                                      /* 0x025E02 jsr $262a.w */
    if (helper_00262A(m, r) < 0) return -1;
    push_long(m, r, 0x00025E0Au);                                      /* 0x025E06 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x00025E10u);                                      /* 0x025E0A jsr $50ab4.l */
    if (Kk_050AB4(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]);                                          /* 0x025E10 rts */
    r->a[7] += 4u;
    return 0;
}
