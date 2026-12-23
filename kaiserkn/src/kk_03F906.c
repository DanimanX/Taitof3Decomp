/* ROM 0x03F906: Mode/screen init task; clears layers, loads palettes, runs 0x0436B6 setup (yielding inside 0x0436B6 at 0x0436E6). */
#include "kk_auto.h"

/* ROM 0x0024D6: clear tilemap/VRAM at 0x610000 and palette/scroll RAM at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear tilemap/VRAM at 0x611000 and RAM at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x0025CA: mask words at A0 with 0xFE00 for D1/2 words. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = 0xFE00u;                                        /* 0x0025CA move.w #$fe00,d0 */
    uint16_t d1w = (uint16_t)((r->d[1] >> 1) - 1u);                /* 0x0025CE..0x0025D0 lsr.l #$1,d1 ; subq.w #$1,d1 */
    r->d[0] = set_word(r->d[0], d0w);
    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & d0w));                /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
    } while (d1w-- != 0u);                                         /* 0x0025D4 dbra d1,$25d2 */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x002526: clear tilemap/VRAM at 0x612000 and associated RAM ranges. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0,d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear all tilemaps and playfield control RAM. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);                                  /* 0x00262A jsr $24d6(pc) */
    if (sKk_0024D6(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002632u);                                  /* 0x00262E jsr $24fe(pc) */
    if (sKk_0024FE(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002636u);                                  /* 0x002632 jsr $2526(pc) */
    if (sKk_002526(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    if (Kk_002578(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c ; 0x00265C rts */
    return 0;
}

/* ROM 0x048196: set lower 4 bits of palette/prio words in 0x62B000 (+A5-0x7EF8) from nibbles of D0. */
static void restore_priority_registers(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned i = 2; i <= 4; ++i) {
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w, d2w, d3w, d4w;

    r->a[7] -= 12u;                                                /* 0x048196 movem.l d2-d4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);

    d4w = 3u;                                                      /* 0x04819A moveq #$3,d4 */
    a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C..0x0481A2 */
    for (;;) {
        d0w = (uint16_t)((d0w << 4) | (d0w >> 12));                /* 0x0481A6 rol.w #$4,d0 */
        d1w = (uint16_t)(d0w & 0x000Fu);                           /* 0x0481A8..0x0481AA */
        if (d1w == 0u) {                                           /* 0x0481AE beq.b $481d0 */
            a0 += 0x200u;                                          /* 0x0481D0 lea.l $200(a0),a0 */
        } else {
            d2w = (uint16_t)(rd16(m, a0) & 0xFFF0u);               /* 0x0481B0..0x0481B2 */
            d1w = (uint16_t)(d1w | d2w);                           /* 0x0481B6 or.w d2,d1 */
            d3w = 0x00DFu;                                         /* 0x0481B8 move.w #$df,d3 */
            do {
                wr16(m, a0, d1w);                                  /* 0x0481BC move.w d1,(a0)+ */
                a0 += 2u;
            } while (d3w-- != 0u);                                 /* 0x0481BE dbra d3,$481bc */
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        }
        if (d4w-- == 0u) {                                         /* 0x0481C6/0x0481D4 dbra d4,$481a6 */
            break;
        }
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    /* The last nibble selects one of two identical ROM epilogues. */
    if (d1w == 0u) {
        restore_priority_registers(m, r);                          /* 0x0481D8 */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                  /* 0x0481DC rts */
    } else {
        restore_priority_registers(m, r);                          /* 0x0481CA */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                  /* 0x0481CE rts */
    }
    return 0;
}

/* ROM 0x040E46: retry Kk_0027FA until it succeeds (yields on failure). */
static int sKk_040E46(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040E4Au);                                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }
    if (r->d[1] == 0u) {                                           /* 0x040E4A beq.b $40e58 */
        r->a[7] += 4u;                                             /* 0x040E58 rts */
        return 0;
    }
    push_word(m, r, 1u);
    push_long(m, r, 0x00040E54u);
    r->pc = 0x000A86u;
    return 1;
}

/* ROM 0x0436B6: set up screen palette/layer and spawn task 0x0437D2, then yield at 0x0436E6. */
static int sKk_0436B6(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    r->d[4] = 0x00004060u;                                         /* 0x0436B6 move.l #$4060,d4 */
    push_long(m, r, 0x000436C0u);                                  /* 0x0436BC jsr $43940(pc) */
    if (Kk_043940(m, r) < 0) {
        return -1;
    }
    r->d[0] = 0x0C60001Fu;                                         /* 0x0436C0 move.l #$c60001f,d0 */
    r->a[0] = 0x0003EF6Cu;                                         /* 0x0436C6 lea.l $3ef6c(pc),a0 */
    push_long(m, r, 0x000436CEu);                                  /* 0x0436CA jsr $40e46(pc) */
    rc = sKk_040E46(m, r);
    if (rc != 0) {
        return rc;
    }
    push_long(m, r, 0x000436D2u);                                  /* 0x0436CE jsr $4395e(pc) */
    if (Kk_04395E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000437D2u);                                  /* 0x0436D2 move.l #$437d2,-(a7) */
    push_word(m, r, 3u);                                           /* 0x0436D8 move.w #$3,-(a7) */
    push_long(m, r, 0x000436E0u);                                  /* 0x0436DC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x0436E0 addq.l #$6,a7 */
    push_word(m, r, 1u);                                           /* 0x0436E2 move.w #$1,-(a7) */
    push_long(m, r, 0x000436EAu);                                  /* 0x0436E6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

int Kk_03F906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x048196u: /* Direct invocation of the priority fill helper. */
        return sKk_048196(m, r);
    case 0x03F906u: goto L_03F906;
    case 0x03F928u: goto L_03F928;
    case 0x03F9BEu: goto L_03F9BE;                                 /* 0x0436B6 yields inside itself and returns here */
    case 0x03F9DAu: goto L_03F9DA;
    default: return -1;
    }

L_03F906:
    push_long(m, r, 0x0003F90Au);                                  /* 0x03F906 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003F90Eu);                                  /* 0x03F90A jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003F912u);                                  /* 0x03F90E jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003F916u);                                  /* 0x03F912 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x03F916 sf.b -$7ea0(a5) */
    push_long(m, r, 0x0003F920u);                                  /* 0x03F91A jsr $7c76.l */
    if (Kk_007C76(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x03F920 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F928u);                                  /* 0x03F924 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_03F928:
    r->a[7] += 2u;                                                 /* 0x03F928 addq.l #$2,a7 */
    push_long(m, r, 0x0003F930u);                                  /* 0x03F92A jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 9u);                                           /* 0x03F930 move.w #$9,-(a7) */
    push_long(m, r, 0x0003F938u);                                  /* 0x03F934 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03F938 addq.l #$2,a7 */
    push_word(m, r, 0x0011u);                                      /* 0x03F93A move.w #$11,-(a7) */
    push_long(m, r, 0x0003F942u);                                  /* 0x03F93E jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03F942 addq.l #$2,a7 */
    push_word(m, r, 0x0011u);                                      /* 0x03F944 move.w #$11,-(a7) */
    push_long(m, r, 0x0003F94Cu);                                  /* 0x03F948 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x03F94C addq.l #$2,a7 */
    if (rd8(m, a5 - 0x7EF5u) == 0u) {                              /* 0x03F94E..0x03F952 tst.b -$7ef5(a5) ; bne.b $3f968 */
        push_word(m, r, 0x0012u);                                  /* 0x03F954 move.w #$12,-(a7) */
        push_long(m, r, 0x0003F95Cu);                              /* 0x03F958 jsr $c4c.w */
        if (Kk_000C4C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x03F95C addq.l #$2,a7 */
        push_word(m, r, 0x0012u);                                  /* 0x03F95E move.w #$12,-(a7) */
        push_long(m, r, 0x0003F966u);                              /* 0x03F962 jsr $b98.w */
        r->pc = 0x000B98u;
        if (Kk_000B98(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
        r->a[7] += 2u;                                             /* 0x03F966 addq.l #$2,a7 */
    }
    wr8(m, a5 + 0x45B0u, 0u);                                      /* 0x03F968 sf.b $45b0(a5) */
    wr8(m, a5 + 0x45B2u, 0u);                                      /* 0x03F96C sf.b $45b2(a5) */
    wr8(m, a5 + 0x455Au, 0u);                                      /* 0x03F970 sf.b $455a(a5) */
    wr8(m, a5 + 0x455Bu, 0u);                                      /* 0x03F974 sf.b $455b(a5) */
    wr16(m, a5 + 0x454Cu, 0u);                                     /* 0x03F978 clr.w $454c(a5) */
    wr16(m, a5 + 0x454Eu, 1u);                                     /* 0x03F97C move.w #$1,$454e(a5) */
    wr16(m, a5 + 0x4550u, rd16(m, a5 + 0x454Cu));                  /* 0x03F982 move.w $454c(a5),$4550(a5) */
    wr16(m, a5 + 0x4552u, rd16(m, a5 + 0x454Eu));                  /* 0x03F988 move.w $454e(a5),$4552(a5) */
    wr16(m, a5 + 0x45ACu, 0u);                                     /* 0x03F98E clr.w $45ac(a5) */
    wr16(m, a5 + 0x45AEu, 0u);                                     /* 0x03F992 clr.w $45ae(a5) */
    wr16(m, a5 + 0x4554u, rd16(m, a5 + 0x13A6u));                  /* 0x03F996 move.w $13a6(a5),$4554(a5) */
    wr8(m, a5 + 0x4556u, 0xFFu);                                   /* 0x03F99C st.b $4556(a5) */
    push_long(m, r, 0x0003F9A6u);                                  /* 0x03F9A0 jsr $55d4.l */
    if (Kk_0055D4(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], 0xEEEEu);                          /* 0x03F9A6 move.w #$eeee,d0 */
    push_long(m, r, 0x0003F9B0u);                                  /* 0x03F9AA jsr $4817c.l */
    if (Kk_04817C(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], 0x6428u);                          /* 0x03F9B0 move.w #$6428,d0 */
    push_long(m, r, 0x0003F9BAu);                                  /* 0x03F9B4 jsr $48196.l */
    sKk_048196(m, r);
    push_long(m, r, 0x0003F9BEu);                                  /* 0x03F9BA jsr $436b6(pc) */
    rc = sKk_0436B6(m, r);
    if (rc < 0) {
        return -1;
    }
    if (rc > 0) {
        return 0;
    }
L_03F9BE:
    wr8(m, r->a[5] + 0x4557u, 0xFFu);                                   /* 0x03F9BE st $4557(a5) */
    if (rd16(m, r->a[5] + 0x13A6u) == 0x0001u) goto L_03F9CE;           /* 0x03F9C2 cmpi.w #$1,$13a6(a5); 0x03F9C8 beq $3f9ce */
    wr8(m, r->a[5] + 0x4557u, 0u);                                      /* 0x03F9CA sf $4557(a5) */
L_03F9CE:
    push_long(m, r, 0x0003F9D2u); if (Kk_04331E(m, r) < 0) return -1;   /* 0x03F9CE jsr $4331e(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x03F9D2 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F9DAu); r->pc = 0x00000A86u; return 0;        /* 0x03F9D6 jsr $a86.w */
L_03F9DA:
    r->a[7] += 2u;                                                      /* 0x03F9DA addq.l #2,a7 */
    wr8(m, r->a[5] + 0x45B7u, 0xFFu);                                   /* 0x03F9DC st $45b7(a5) */
    r->pc = 0x0003F9E6u; return 0;                                          /* 0x03F9E0 bra $3f9e6 */
}
