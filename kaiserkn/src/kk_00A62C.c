/* ROM 0x00A62C: attract/demo loop tail; clears playfields and text layer via 0x00262A and 0x002618, increments A5+0x30C0, clamps A5+0x13C0 down by 2, then enters 0x00A5A4 (calls 0x000CD2, 0x0055B2, optionally 0x029BAE, 0x029CB6, 0x025E6A, 0x0055D4) and yields via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;                                       /* 0x0025CA move.w #$fe00,d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x0025CE lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);                /* 0x0025D0 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));               /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1,$25d2 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and line scroll 0 (0x62A000). */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear playfield 1 (0x611000) and line scroll 1 (0x62A200). */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear playfield 2 (0x612000), line scroll 2 (0x62A400), and line RAM (0x624400/0x628400). */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) return -1;
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    if (sKk_0025CA(m, r) < 0) return -1;
    r->a[0] = (uint32_t)(0x00628400 + (int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0,d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear playfields 0..3 and text layer. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);                                  /* 0x00262A jsr $24d6(pc) */
    if (sKk_0024D6(m, r) < 0) return -1;
    push_long(m, r, 0x00002632u);                                  /* 0x00262E jsr $24fe(pc) */
    if (sKk_0024FE(m, r) < 0) return -1;
    push_long(m, r, 0x00002636u);                                  /* 0x002632 jsr $2526(pc) */
    if (sKk_002526(m, r) < 0) return -1;
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    if (Kk_002578(m, r) < 0) return -1;
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    if (Kk_0025DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c ; 0x00265C rts */
    return 0;
}

/* ROM 0x029CB6: demo/mode-2 screen clear (no-op unless ROM word 0x1FFFFE == 2). */
static int sKk_029CB6(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) == 2u) {                              /* 0x029CB6 cmpi.w #$2, $1ffffe.l; 0x029CBE bne.w $29da6 */
        /* 0x029CC2..0x029DA4 */
        return -1; /* not counted: impossible, the region word of this ROM is 3 */
    }
    r->a[7] += 4u;                                                 /* 0x029DA6 rts */
    return 0;
}

/* ROM 0x000B56: deactivate task slots matching arg0; yield at 0x000A86 if current slot header >= 0. */
static int sKk_000B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);                                /* 0x000B5A move.w $c(a7),d0 */
    uint32_t a6;

    r->a[7] = sp - 8u;                                             /* 0x000B56 movem.l d0/a6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    for (a6 = 0x00408162u; a6 < 0x0040E162u; a6 += 0x200u) {       /* 0x000B5E..0x000B7A */
        if (rd16(m, a6) != 0u && rd16(m, a6 + 6u) == id) {         /* 0x000B64..0x000B6C */
            wr16(m, a6, 0u);                                       /* 0x000B6E */
        }
    }

    a6 = rd32(m, 0x0040E162u);                                     /* 0x000B7C */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x000B86 movem.l (a7)+ */
    r->a[6] = rd32(m, r->a[7] + 4u);
    if ((int16_t)rd16(m, a6 - 2u) >= 0) {                          /* 0x000B82..0x000B8A */
        r->a[7] = sp;
        wr16(m, r->a[7] + 4u, 1u);                                 /* 0x000B8E move.w #1,$4(a7) */
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 */
        return 0;
    }

    r->a[7] = sp + 4u;                                             /* 0x000B8C rts */
    return 0;
}

/* ROM 0x000CD2: stop task arg0 via 0x000B56 (forwarding yield if taken), then allocate via Kk_000CDC. */
static int sKk_000CD2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);

    push_word(m, r, id);                                           /* 0x000CD2 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000CDAu);                                  /* 0x000CD6 jsr $b56(pc) */
    if (sKk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 2u;                                                 /* 0x000CDA addq.l #$2,a7 */
    return Kk_000CDC(m, r);                                        /* 0x000CDC fallthrough */
}

/* ROM 0x025E6A: entry to first yield at 0x000A86 (Kk_025E6A in kk_auto.h only covers later segments). */
static int sKk_025E6A_to_yield(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00025E6Eu);                                  /* 0x025E6A jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x00025E72u);                                  /* 0x025E6E jsr $262a.w */
    if (sKk_00262A(m, r) < 0) return -1;
    push_long(m, r, 0x00025E76u);                                  /* 0x025E72 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x00025E7Au);                                  /* 0x025E76 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) return -1;
    push_long(m, r, 0x00025E80u);                                  /* 0x025E7A jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                      /* 0x025E80 move.w #$1, -(a7) */
    push_long(m, r, 0x00025E88u);                                  /* 0x025E84 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_00A62C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b;
    uint16_t w;

    switch (r->pc) {
    case 0x00A634u: goto L_00A634;
    case 0x0000A62Cu:
        goto L_00A62C;
    default:
        return -1;
    }

L_00A62C:
    push_long(m, r, 0x0000A630u);                                  /* 0x00A62C jsr $262a.w */
    if (sKk_00262A(m, r) < 0) return -1;
    push_long(m, r, 0x0000A634u);                                  /* 0x00A630 jsr $2618.w */
    if (Kk_002618(m, r) < 0) return -1;

    /* 0x00A634 */
L_00A634:
    wr8(m, a5 + 0x30C0u, (uint8_t)(rd8(m, a5 + 0x30C0u) + 1u));    /* 0x00A634 addq.b #$1, $30c0(a5) */
    w = rd16(m, a5 + 0x13C0u);                                     /* 0x00A638 tst.w $13c0(a5) */
    if (w != 0u) {                                                 /* 0x00A63C beq.w $a5a4 */
        w = (uint16_t)(w - 2u);                                    /* 0x00A640 subq.w #$2, $13c0(a5) */
        if ((int16_t)w < 0) {                                      /* 0x00A644 bpl.w $a5a4 */
            w = 0u;                                                /* 0x00A648 clr.w $13c0(a5) ; 0x00A64C bra.w $a5a4 */
        }
        wr16(m, a5 + 0x13C0u, w);
    }

    /* 0x00A5A4 */
    push_word(m, r, 0x0009u);                                      /* 0x00A5A4 move.w #$9, -(a7) */
    push_long(m, r, 0x0000A5ACu);                                  /* 0x00A5A8 jsr $cd2.w */
    if (sKk_000CD2(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 2u;                                                 /* 0x00A5AC addq.l #$2, a7 */

    push_long(m, r, 0x0000A5B4u);                                  /* 0x00A5AE jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;

    d0b = (uint8_t)(rd8(m, a5 + 0x30C0u) & 0x03u);                 /* 0x00A5B4..0x00A5B8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {                                               /* 0x00A5BC bne.b $a5c4 */
        push_long(m, r, 0x0000A5C4u);                              /* 0x00A5BE jsr $29bae.l */
        if (Kk_029BAE(m, r) < 0) return -1;
        return 0;
    }

    push_long(m, r, 0x0000A5CAu);                                  /* 0x00A5C4 jsr $29cb6.l */
    if (sKk_029CB6(m, r) < 0) return -1;

    push_long(m, r, 0x0000A5D0u);                                  /* 0x00A5CA jsr $25e6a.l */
    if (sKk_025E6A_to_yield(m, r) < 0) return -1;
    return 0;
}
