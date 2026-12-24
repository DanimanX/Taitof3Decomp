/* ROM 0x086D18: attract/ending sequence task body; picks random character order into (A0)+, spawns screens 0x086EEC/0x087190/0x087274, clears layers on exit, and yields via 0x000A86. */
#include "kk_auto.h"

static void yield_one(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_word(m, r, 0x0001u);                                      /* move.w #$1, -(a7) */
    push_long(m, r, ret_pc);                                       /* jsr $a86.w */
    r->pc = 0x000A86u;
}

static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a1, uint16_t *d1_w)
{
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5), a2 */
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);                                    /* 0x096C62 move.b (a2)+, d0 */
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);/* 0x096C64 move.b d0, (a1, d1.w) */
    cnt = (uint16_t)(cnt - 1u);                                    /* 0x096C68 subq.w #$1, d0 */
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);                /* 0x096C70..0x096C72 */
        if (cnt == 0u) {                                           /* 0x096C76 dbra d0, $96c6c */
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2)); /* 0x096C6C */
        a2 += 1u;
    }
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
}

/* 0x096ED4: dispatch sound stop/cancel command (SP+4). */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t arg_id, d1_w, disp;
    uint32_t a1, a0, a2, a3;
    uint8_t kind;

    r->a[7] = sp - 28u;                                            /* 0x096ED4 movem.l d0-d2/a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);

    arg_id = rd16(m, r->a[7] + 0x20u);                             /* 0x096ED8 move.w $20(a7), d0 */
    a1 = 0x00C00000u;                                              /* 0x096EDC lea.l $c00000.l, a1 */
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);                 /* 0x096EE2..0x096EE6 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096EE8 movea.l $761c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)arg_id * 4));   /* 0x096EEC movea.l (a0, d0.w*4), a0 */
    kind = rd8(m, a0);                                             /* 0x096EF2 move.b (a0)+, d0 */
    a0 += 1u;
    disp = rd16(m, 0x00096F0Cu + (uint32_t)kind * 2u);             /* 0x096EF4 move.w $96f0c(pc, d0.w*2), d0 */

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc, d0.w) */
    switch ((uint32_t)(0x00096F0Cu + (int32_t)(int16_t)disp)) {
    case 0x00096F16u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint8_t active = rd8(m, a5 + 0x7622u + (uint32_t)ch);
        if (active != 0u) {
            wr8(m, a5 + 0x7622u + (uint32_t)ch, 0u);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, active);
            wr8(m, a2 + 3u, 0u);
            sKk_096C5C(m, r, 0x00096F3Eu, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, active);
            sKk_096C5C(m, r, 0x00096F4Cu, a1, &d1_w);
        }
        break;
    }
    case 0x00096F4Eu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        a3 = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);
        if (rd16(m, a3) != 0u) {
            uint8_t val;
            a2 = a5 + 0x7BFFu + (uint32_t)sidx;
            val = rd8(m, a2);
            if (val != 0u) {
                wr16(m, a3, 0u);
                wr8(m, a2, 0u);
                a2 = a5 + 0x76A2u;
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096F88u, a1, &d1_w);
            }
        }
        break;
    }
    default:
        break;
    }
    r->a[7] += 4u;
    d1_w = (uint16_t)(d1_w + d1_w);                                /* 0x096F00 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1_w);                                   /* 0x096F02 move.w d1, $480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096F06 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                                             /* 0x096F0A rts */
    return 0;
}

/* 0x00262A: clear three tile layers and reset line tables. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t caller[] = {0x00262Eu, 0x002632u, 0x002636u};
    static const uint32_t cleared[] = {0x0024E8u, 0x002510u, 0x002538u};
    for (unsigned layer = 0u; layer < 3u; layer++) {
        push_long(m, r, caller[layer]);                            /* 0x00262A / 0x00262E / 0x002632 */
        r->a[0] = 0x00610000u + layer * 0x1000u;                   /* 0x0024D6 / 0x0024FE / 0x002526 */
        r->d[1] = 0x00001000u;                                     /* 0x0024DC / 0x002504 / 0x00252C */
        push_long(m, r, cleared[layer]);
        if (Kk_001FC4(m, r) < 0) {
            return -1;
        }
        r->a[0] = 0x0062A000u + layer * 0x0200u;                   /* 0x0024E8 / 0x002510 / 0x002538 */
        r->d[1] = 0x00000200u;                                     /* 0x0024EE / 0x002516 / 0x00253E */
        r->d[0] = set_word(r->d[0], 0x003Fu);                      /* 0x0024F4 / 0x00251C / 0x002544 */
        if (layer < 2u) {
            if (Kk_001FC6(m, r) < 0) {
                return -1;
            }
        } else {
            push_long(m, r, 0x0000254Eu);                          /* 0x002548 jsr $1fc6.l */
            if (Kk_001FC6(m, r) < 0) {
                return -1;
            }
            r->a[0] = 0x00624400u;                                 /* 0x00254E */
            r->d[1] = 0x00000200u;                                 /* 0x002554 */
            push_long(m, r, 0x0000255Eu);                          /* 0x00255A jsr $25ca(pc) */
            r->d[0] = set_word(r->d[0], 0xFE00u);                  /* 0x0025CA */
            for (unsigned i = 0u; i < 0x100u; i++) {
                wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFE00u);
                r->a[0] += 2u;
            }
            r->d[1] = 0x0000FFFFu;
            r->a[7] += 4u;
            r->a[0] = 0x00628400u + (int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
            r->d[0] = set_word(r->d[0], 0x0080u);                  /* 0x002568 */
            r->d[1] = 0x000001C0u;                                 /* 0x00256C */
            if (Kk_001FC6(m, r) < 0) {                             /* 0x002572 */
                return -1;
            }
        }
    }
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    if (Kk_002578(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x00263E -> 0x00265C */
    return 0;
}

/* ROM 0x000CD2: deactivate matching tasks via 0x000B56 (yielding at 0x000A86 if current slot >= 0), else allocate via Kk_000CDC. */
static int sKk_000CD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp_cd2 = r->a[7];
    uint16_t id = rd16(m, sp_cd2 + 4u);
    uint32_t a6, sp_b56;

    push_word(m, r, id);                                           /* 0x000CD2 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000CDAu);                                  /* 0x000CD6 jsr $b56(pc) */
    sp_b56 = r->a[7];
    r->a[7] = sp_b56 - 8u;                                         /* 0x000B56 movem.l d0/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[6]);
    for (a6 = 0x00408162u; a6 < 0x0040E162u; a6 += 0x200u) {       /* 0x000B5E..0x000B7A */
        if (rd16(m, a6) != 0u && rd16(m, a6 + 6u) == id) {         /* 0x000B64..0x000B6C */
            wr16(m, a6, 0u);                                       /* 0x000B6E */
        }
    }
    a6 = rd32(m, 0x0040E162u);                                     /* 0x000B7C */
    if ((int16_t)rd16(m, a6 - 2u) >= 0) {                          /* 0x000B82..0x000B8A */
        r->d[0] = rd32(m, r->a[7] + 0u);                           /* 0x000B86 movem.l (a7)+ */
        r->a[6] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp_b56;
        wr16(m, r->a[7] + 4u, 1u);                                 /* 0x000B8E move.w #1, $4(a7) */
        r->pc = 0x000A86u;                                         /* 0x000B94 bra.w $a86 */
        return 1;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x000B86 movem.l (a7)+ */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp_b56 + 4u;                                         /* 0x000B8C rts */
    r->a[7] += 2u;                                                 /* 0x000CDA addq.l #$2, a7 */
    return Kk_000CDC(m, r);                                        /* 0x000CDC fallthrough */
}

static int spawn_screen(const f3mem_t *m, f3regs_t *r, uint32_t fn,
                        uint32_t ret1, uint32_t ret2, uint32_t ret3, uint32_t ret4)
{
    int rc;
    wr8(m, r->a[5] + 0x7615u, 0u);                                 /* sf.b $7615(a5) */
    push_long(m, r, ret1);                                         /* jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, ret2);                                         /* jsr $d0c.w */
    if (Kk_000D0C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0047u);                                      /* move.w #$47, -(a7) */
    push_long(m, r, ret3);                                         /* jsr $cd2.w */
    rc = sKk_000CD2(m, r);
    if (rc != 0) {
        return rc;
    }
    r->a[7] += 2u;                                                 /* addq.l #$2, a7 */
    push_long(m, r, fn);                                           /* move.l #fn, -(a7) */
    push_word(m, r, 0x000Au);                                      /* move.w #$a, -(a7) */
    push_long(m, r, ret4);                                         /* jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* addq.l #$6, a7 */
    return 0;
}

int Kk_086D18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x096ED4u: { if (sKk_096ED4(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    case 0u:
    case 0x086D18u:
        goto L_086D18;
    case 0x086D48u:
        goto L_086D48;
    case 0x086D86u:
        goto L_086D86;
    case 0x086DC4u:
        goto L_086DC4;
    case 0x086E0Eu:
        goto L_086E0E;
    case 0x086E8Cu:
        goto L_086E8C;
    case 0x086E9Cu:
        goto L_086E9C;
    case 0x086D00u:                                                /* called by 0x053A54 and 0x053B54; the scene 0x086BB2 calls it too */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x086D00 moveq #$ff, d0 */
        wr8(m, a5 + 0x760Eu, 0xFFu);                               /* 0x086D02 move.b d0, $760e(a5) */
        wr8(m, a5 + 0x760Fu, 0xFFu);                               /* 0x086D06 move.b d0, $760f(a5) */
        wr8(m, a5 + 0x7614u, 0u);                                  /* 0x086D0A sf.b $7614(a5) */
        r->a[0] = a5 + 0x7610u;                                    /* 0x086D0E lea.l $7610(a5), a0 */
        r->d[5] = set_word(r->d[5], 0xFB00u);                      /* 0x086D12 move.w #$fb00, d5 */
        r->d[7] = 2u;                                              /* 0x086D16 moveq #$2, d7 */
        goto L_086D18;
    default:
        return -1;
    }

L_086D18:
    for (;;) {
        uint16_t d0w, d1w, d7w;

        push_long(m, r, 0x00086D1Cu);                              /* 0x086D18 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 0x000Fu);                       /* 0x086D1C andi.w #$f, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1w = 0x000Bu;                                             /* 0x086D20 moveq #$b, d1 */
        for (;;) {
            if ((r->d[5] & (1u << (d1w & 31u))) == 0u) {           /* 0x086D22..0x086D24 btst.l d1, d5 ; beq.b $86d2e */
                d0w = (uint16_t)(d0w - 1u);                        /* 0x086D2E subq.w #$1, d0 */
                if ((int16_t)d0w < 0) {                            /* 0x086D30 bpl.b $86d26 */
                    break;
                }
            }
            d1w = (uint16_t)(d1w - 1u);                            /* 0x086D26 subq.w #$1, d1 */
            if ((int16_t)d1w < 0) {                                /* 0x086D28 bpl.b $86d22 */
                d1w = 0x000Bu;                                     /* 0x086D2A moveq #$b, d1 ; 0x086D2C bra.b $86d22 */
            }
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = (uint32_t)d1w;
        r->d[5] |= (1u << (d1w & 31u));                            /* 0x086D32 bset.l d1, d5 */
        wr8(m, r->a[0], (uint8_t)d1w);                             /* 0x086D34 move.b d1, (a0)+ */
        r->a[0] += 1u;
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x086D36 dbra d7, $86d18 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    push_long(m, r, 0x00086D3Eu);                                  /* 0x086D3A jsr $86ea0(pc) */
    if (Kk_086EA0(m, r) < 0) {
        return -1;
    }
    if (r->d[0] != 0u) {                                           /* 0x086D3E beq.b $86d4e */
        yield_one(m, r, 0x00086D48u);                              /* 0x086D40..0x086D44 */
        return 0;
    }

    /* 0x086D4E..0x086D74 */
    {
        int rc = spawn_screen(m, r, 0x00086EECu, 0x00086D58u, 0x00086D5Cu, 0x00086D64u, 0x00086D74u);
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }

L_086D76:
    push_long(m, r, 0x00086D7Au);                                  /* 0x086D76 jsr $86ea0(pc) */
    if (Kk_086EA0(m, r) < 0) {
        return -1;
    }
    if (r->d[0] != 0u) {                                           /* 0x086D7A bne.w $86e18 */
        goto L_086E18;
    }
    yield_one(m, r, 0x00086D86u);                                  /* 0x086D7E..0x086D82 */
    return 0;

L_086D48:
    r->a[7] += 2u;                                                 /* 0x086D48 addq.l #$2, a7 */
    goto L_086E3A;                                                 /* 0x086D4A bra.w $86e3a */

L_086D86:
    r->a[7] += 2u;                                                 /* 0x086D86 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x7615u) >= 0) {                       /* 0x086D88..0x086D8C tst.b $7615(a5) ; bpl.b $86d76 */
        goto L_086D76;
    }

L_086D8E:
    /* 0x086D8E..0x086DB4 */
    {
        int rc = spawn_screen(m, r, 0x00087190u, 0x00086D98u, 0x00086D9Cu, 0x00086DA4u, 0x00086DB4u);
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }

L_086DB6:
    push_long(m, r, 0x00086DBAu);                                  /* 0x086DB6 jsr $86ea0(pc) */
    if (Kk_086EA0(m, r) < 0) {
        return -1;
    }
    if (r->d[0] != 0u) {                                           /* 0x086DBA bne.b $86e3a */
        goto L_086E3A;
    }
    yield_one(m, r, 0x00086DC4u);                                  /* 0x086DBC..0x086DC0 */
    return 0;

L_086DC4:
    r->a[7] += 2u;                                                 /* 0x086DC4 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x7615u) >= 0) {                       /* 0x086DC6..0x086DCA tst.b $7615(a5) ; bpl.b $86db6 */
        goto L_086DB6;
    }
    {
        uint8_t c = (uint8_t)(rd8(m, a5 + 0x7614u) + 1u);          /* 0x086DCC addq.b #$1, $7614(a5) */
        wr8(m, a5 + 0x7614u, c);
        if (c < 0x03u) {                                           /* 0x086DD0..0x086DD6 cmpi.b #$3, $7614(a5) ; bcs.b $86d8e */
            goto L_086D8E;
        }
    }

    /* 0x086DD8..0x086DFE */
    {
        int rc = spawn_screen(m, r, 0x00087274u, 0x00086DE2u, 0x00086DE6u, 0x00086DEEu, 0x00086DFEu);
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }

L_086E00:
    push_long(m, r, 0x00086E04u);                                  /* 0x086E00 jsr $86ea0(pc) */
    if (Kk_086EA0(m, r) < 0) {
        return -1;
    }
    if (r->d[0] != 0u) {                                           /* 0x086E04 bne.b $86e3a */
        goto L_086E3A;
    }
    yield_one(m, r, 0x00086E0Eu);                                  /* 0x086E06..0x086E0A */
    return 0;

L_086E0E:
    r->a[7] += 2u;                                                 /* 0x086E0E addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x7615u) >= 0) {                       /* 0x086E10..0x086E14 tst.b $7615(a5) ; bpl.b $86e00 */
        goto L_086E00;
    }
    goto L_086E3A;                                                 /* 0x086E16 bra.b $86e3a */

L_086E18:
    {
        uint16_t d5w = (rd8(m, a5 - 0x7EFAu) != 0u) ? 0x01C0u : 0x003Eu; /* 0x086E18..0x086E20 */
        uint32_t a0 = 0x0062B000u + (int32_t)(int16_t)d5w;         /* 0x086E24..0x086E2A */
        r->d[5] = (uint32_t)d5w;
        r->a[0] = a0;
        wr16(m, a0 + 0x0000u, 0u);                                 /* 0x086E2C */
        wr16(m, a0 + 0x0200u, 0u);                                 /* 0x086E2E */
        wr16(m, a0 + 0x0400u, 0u);                                 /* 0x086E32 */
        wr16(m, a0 + 0x0600u, 0u);                                 /* 0x086E36 */
    }

L_086E3A:
    push_word(m, r, 0x0211u);                                      /* 0x086E3A move.w #$211, -(a7) */
    push_long(m, r, 0x00086E44u);                                  /* 0x086E3E jsr $96ed4.l */
    if (sKk_096ED4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x086E44 addq.l #$2, a7 */
    push_long(m, r, 0x00086E4Cu);                                  /* 0x086E46 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086E50u);                                  /* 0x086E4C jsr $d0c.w */
    if (Kk_000D0C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0047u);                                      /* 0x086E50 move.w #$47, -(a7) */
    push_long(m, r, 0x00086E58u);                                  /* 0x086E54 jsr $cd2.w */
    {
        int rc = sKk_000CD2(m, r);
        if (rc != 0) {                                             /* > 0: yielded inside $b56 */
            return (rc > 0) ? 0 : -1;
        }
    }
    r->a[7] += 2u;                                                 /* 0x086E58 addq.l #$2, a7 */
    push_long(m, r, 0x00086E60u);                                  /* 0x086E5A jsr $55d4.l */
    if (Kk_0055D4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x00620400u;                                         /* 0x086E60 lea.l $620400.l, a0 */
    r->d[0] = set_word(r->d[0], 0u);                               /* 0x086E66 move.w #$0, d0 */
    push_long(m, r, 0x00086E70u);                                  /* 0x086E6A jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086E74u);                                  /* 0x086E70 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x086E74 sf.b -$7ea0(a5) */
    push_long(m, r, 0x00086E7Cu);                                  /* 0x086E78 jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086E80u);                                  /* 0x086E7C jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086E84u);                                  /* 0x086E80 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    yield_one(m, r, 0x00086E8Cu);                                  /* 0x086E84..0x086E88 */
    return 0;

L_086E8C:
    r->a[7] += 2u;                                                 /* 0x086E8C addq.l #$2, a7 */
    push_long(m, r, 0x00086E94u);                                  /* 0x086E8E jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) {
        return -1;
    }
    yield_one(m, r, 0x00086E9Cu);                                  /* 0x086E94..0x086E98 */
    return 0;

L_086E9C:
    r->a[7] += 2u;                                                 /* 0x086E9C addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]);                                      /* 0x086E9E rts */
    r->a[7] += 4u;
    return 0;
}
