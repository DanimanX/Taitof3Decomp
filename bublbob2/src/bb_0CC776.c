/* ROM 0x0CC776: boss intro / phase-transition state: set attr +0x18=0x3535,
 * handler A4=0x0CC776, hitbox +0x16=6, load speed D5 (0x0CC7DE), dispatch
 * +0x70 via 0x0CC7A0 (0x0CD070 aim to center, 0x0CD0EA approach center,
 * 0x0CD12C hover countdown -> 0x0CC660 / 0x0CC732), then check defeat via
 * 0x0CD1B0 (+3 bit 1 -> 0x0CC7AC). */
#include "bb_auto.h"

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    uint32_t fn;

    push_movem(m, r, 0x471Fu);                         /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                        /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);              /* 0x04269C */
    r->a[1] = rd32(m, descriptor);                     /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                       /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                       /* 0x0426AA */
    r->a[2] = extra;                                   /* 0x0426AE */
    for (unsigned i = count; i != 0u; --i)             /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                          /* 0x0426C8 */
    push_long(m, r, r->a[1]);                          /* 0x0426CA */
    push_long(m, r, r->d[1]);                          /* 0x0426CC */
    push_long(m, r, r->d[2]);                          /* 0x0426CE */
    push_word(m, r, command);                          /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                      /* 0x0426D2 */
    fn = rd32(m, r->a[0]);
    if (fn == 0x000C4B7Eu) {
        if (Bb_0C4B7E(m, r) < 0) return -1;
    } else if (fn == 0x000C5018u) {
        if (Bb_0C5018(m, r) < 0) return -1;
    } else {
        return -1;
    }
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                 /* 0x0426DC rts */
    return 0;
}

/* ROM 0x0D1768: reset boss HP bar GFX state. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);
    wr8(m, a5 + 0x6F0Eu, 0u);
    wr8(m, a5 + 0x6F0Fu, 0u);
    wr32(m, a5 + 0x6F10u, 0x00610108u);
    wr8(m, a5 + 0x6F14u, 0u);
    wr8(m, a5 + 0x6F16u, 0u);
    r->a[7] += 4u;
}

/* ROM 0x0CD5FE: load boss HP thresholds from round table 0x0CD626. */
static void h_0CD5FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0x00F6u);
    uint16_t d1 = rd16(m, 0x000CD626u + (uint32_t)((int32_t)(int16_t)d0 * 2));

    wr16(m, a5 + 0x6EEEu, d1);
    d1 >>= 1;
    wr16(m, a5 + 0x6EF2u, d1);
    d1 >>= 1;
    wr16(m, a5 + 0x6EF0u, d1);
    r->a[7] += 4u;
}

/* ROM 0x0CC660: initialize boss phase state. */
static void h_0CC660(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000CC666u);
    h_0D1768(m, r);
    push_long(m, r, 0x000CC66Au);
    h_0CD5FE(m, r);
    wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6EEEu));
    wr8(m, a5 + 0x6F1Au, 0u);
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u));
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u));
    wr8(m, a5 + 0x6EE1u, 0u);
    wr16(m, a5 + 0x6EE2u, 0u);
    wr16(m, a5 + 0x6EE4u, 0u);
    wr16(m, a5 + 0x6EE8u, 0u);
    wr8(m, a5 + 0x6EF6u, 0u);
    wr16(m, a5 + 0x6EE6u, 0u);
    wr16(m, a6 + 0x60u, 0u);
    wr8(m, a6 + 0x62u, 0u);
    wr8(m, a6 + 0x63u, 0u);
    wr16(m, a6 + 0x64u, 0u);
    wr16(m, a6 + 0x66u, 0u);
    wr32(m, a6 + 0x68u, 0u);
    wr32(m, a6 + 0x6Cu, 0u);
    wr8(m, a6 + 0x70u, 0u);
    wr8(m, a6 + 0x71u, 0u);
    wr8(m, a6 + 0x72u, 0u);
    wr8(m, a6 + 0x73u, 0u);
    wr8(m, a6 + 0x76u, 0u);
    wr8(m, a6 + 0x77u, 0u);
    wr8(m, a6 + 0x74u, 0u);
    wr8(m, a5 + 0x01FBu, 1u);
    wr8(m, a6 + 0x0Eu, 0xAAu);
    if (rd8(m, a6) & 0x02u) {
        wr8(m, a6 + 0x62u, 0x80u);
        wr8(m, a6 + 0x71u, 0u);
    } else {
        wr8(m, a6 + 0x62u, 0u);
        wr8(m, a6 + 0x71u, 1u);
    }
    wr8(m, a6 + 0x63u, 0u);
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EEEu));
    wr16(m, a6 + 0x78u, 0x0140u);
    wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u));
    wr8(m, a6 + 0x70u, 0u);
    wr8(m, a6 + 0x72u, 0u);
    wr16(m, a5 + 0x6EE2u, (uint16_t)(rd16(m, a6 + 0x60u) - 3u));
    wr32(m, a5 + 0x6EEAu, rd32(m, a5 + 0x0272u));
    r->a[7] += 4u;
}

/* ROM 0x0CD070: aim at center (0xA0, 0x70) and set velocity (+0x68/+0x6C). */
static int h_0CD070(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t ang;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));         /* 0x0CD070 */
    r->d[0] = 0u;                                      /* 0x0CD074 */
    push_long(m, r, 0x00A00000u);                      /* 0x0CD076 */
    push_long(m, r, 0x00700000u);                      /* 0x0CD07C */
    push_long(m, r, rd32(m, a6 + 6u));                 /* 0x0CD082 */
    push_long(m, r, rd32(m, a6 + 0x0Au));              /* 0x0CD086 */
    push_word(m, r, 0u);                               /* 0x0CD08A */
    push_long(m, r, 0u);                               /* 0x0CD08E */
    push_long(m, r, 0x000CD09Au);                      /* 0x0CD094 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0CD09A, 0x0CD0A4-0x0CD0A6 */
    r->d[1] = rd32(m, r->a[7]);                        /* 0x0CD09E */
    r->a[7] += 0x16u;                                  /* 0x0CD0A0 */
    r->d[0] = ang;

    push_word(m, r, ang);                              /* 0x0CD0AA */
    push_word(m, r, 0x0020u);                          /* 0x0CD0AC */
    push_long(m, r, 0u);                               /* 0x0CD0B0 */
    push_long(m, r, 0u);                               /* 0x0CD0B6 */
    push_long(m, r, 0x000CD0C2u);                      /* 0x0CD0BC jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));        /* 0x0CD0C2 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));             /* 0x0CD0C8 */
    r->a[7] += 0x0Cu;                                  /* 0x0CD0CC */
    wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD0D0 */
    wr32(m, a6 + 0x26u, 0x000CC31Cu);                  /* 0x0CD0D4 */
    wr32(m, a6 + 0x2Au, 0x000CC31Cu);                  /* 0x0CD0DC */
    wr16(m, a6 + 0x2Eu, 0u);                           /* 0x0CD0E4 */
    r->a[7] += 4u;                                     /* 0x0CD0E8 rts */
    return 0;
}

/* ROM 0x0CD0EA: move toward (0xA0, 0x70) until within 0x10 pixels, then set +0x66=0x258. */
static void h_0CD0EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u); /* 0x0CD0EA-0x0CD0EE */
    uint16_t dy;

    if (dx & 0x8000u)                                  /* 0x0CD0F2 bpl */
        dx = (uint16_t)(0u - dx);                      /* 0x0CD0F4 neg.w */
    r->d[0] = set_word(r->d[0], dx);
    if ((int16_t)dx <= 0x10) {                         /* 0x0CD0F6-0x0CD0FA bgt */
        dy = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x0070u); /* 0x0CD0FC-0x0CD100 */
        if (dy & 0x8000u)                              /* 0x0CD104 bpl */
            dy = (uint16_t)(0u - dy);                  /* 0x0CD106 neg.w */
        r->d[0] = set_word(r->d[0], dy);
        if ((int16_t)dy <= 0x10) {                     /* 0x0CD108-0x0CD10C bgt */
            wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD10E */
            wr16(m, a6 + 0x66u, 0x0258u);              /* 0x0CD112 */
            r->a[7] += 4u;                             /* 0x0CD118 rts */
            return;
        }
    }
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + rd32(m, a6 + 0x68u)); /* 0x0CD11A-0x0CD11E */
    r->d[0] = rd32(m, a6 + 0x6Cu);                     /* 0x0CD122 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]); /* 0x0CD126 */
    r->a[7] += 4u;                                     /* 0x0CD12A rts */
}

/* ROM 0x0CD12C: hover countdown (+0x66); on underflow call 0x0CC660 and switch to 0x0CC732. */
static int h_0CD12C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x66u) - 1u); /* 0x0CD12C */
    uint32_t d0, d1;

    wr16(m, a6 + 0x66u, t);
    if (t & 0x8000u) {                                 /* 0x0CD130 bpl */
        uint16_t idx;
        push_long(m, r, 0x000CD136u);                  /* 0x0CD132 bsr.w 0x0CC660 */
        h_0CC660(m, r);
        wr32(m, r->a[4], 0x000CC732u);                 /* 0x0CD136 */
        wr8(m, a6 + 0x0Eu, 0xAAu);                     /* 0x0CD13C */
        wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EF0u));    /* 0x0CD142 */
        wr16(m, a5 + 0x6F0Cu, rd16(m, a6 + 0x60u));    /* 0x0CD148 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));     /* 0x0CD14E */
        wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x10u)); /* 0x0CD152 */
        wr16(m, a5 + 0x6EE8u, 0x00FCu);                /* 0x0CD158 */
        idx = rd8(m, a5 + 0x6EF6u);                    /* 0x0CD15E-0x0CD160 */
        wr16(m, a5 + 0x6EE6u, rd16(m, 0x000CC9BAu + (uint32_t)(idx * 2u))); /* 0x0CD164-0x0CD16A */
    }
    if ((int16_t)rd16(m, a6 + 0x66u) <= 0x78)          /* 0x0CD16E-0x0CD174 bgt */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u));     /* 0x0CD176 */
    d0 = rd8(m, a6 + 0x68u);                           /* 0x0CD17A-0x0CD17C */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                     /* 0x0CD180 */
    push_word(m, r, 0x0018u);                          /* 0x0CD182 */
    push_long(m, r, 0u);                               /* 0x0CD186 */
    push_long(m, r, 0u);                               /* 0x0CD18C */
    push_long(m, r, 0x000CD198u);                      /* 0x0CD192 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                        /* 0x0CD198 */
    d1 = rd32(m, r->a[7]);                             /* 0x0CD19C */
    r->a[7] += 0x0Cu;                                  /* 0x0CD19E */
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);           /* 0x0CD1A2 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1);     /* 0x0CD1A6 */
    wr8(m, a6 + 0x68u, (uint8_t)(rd8(m, a6 + 0x68u) + 1u)); /* 0x0CD1AA */
    r->a[7] += 4u;                                     /* 0x0CD1AE rts */
    return 0;
}

/* ROM 0x0D18DC: clear boss HP bar GFX slots at 0x610108. */
static void h_0D18DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610108u;                         /* 0x0D18DC */
    uint16_t d0 = 0x14u;                               /* 0x0D18E2 */

    do {
        wr32(m, a0, 0u);                               /* 0x0D18E6 */
        a0 += 4u;
    } while ((d0 = (uint16_t)(d0 - 1u)) != 0xFFFFu);   /* 0x0D18E8 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                     /* 0x0D18EC rts */
}

/* ROM 0x0C97C8: flag all active helper slots at A5-0x43B8 to disperse. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t a0 = r->a[5] - 0x43B8u;                   /* 0x0C97CC */
    uint16_t d0 = 3u;                                  /* 0x0C97D0 */

    push_movem(m, r, 0x0101u);                         /* 0x0C97C8 movem.l d0/a0,-(a7) */
    do {
        if (rd8(m, a0) & 0x80u) {                      /* 0x0C97D4 */
            wr8(m, a0 + 0x36u, 0u);                    /* 0x0C97DA */
            wr8(m, a0 + 0x31u, 1u);                    /* 0x0C97DE */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C97E4 */
        }
        a0 += 0x40u;                                   /* 0x0C97EA */
    } while ((d0 = (uint16_t)(d0 - 1u)) != 0xFFFFu);   /* 0x0C97EE */
    r->d[0] = sv_d0;
    r->a[0] = sv_a0;
    r->a[7] += 8u;                                     /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[7] += 4u;                                     /* 0x0C97F6 rts */
}

/* ROM 0x005FE6: add score SP+4 to player SP+8 and update high score A5+0x220. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];

    push_movem(m, r, 0x0003u);                         /* 0x005FE6 movem.l d0-d1,-(a7) */

    if (rd8(m, a5 - 0x326Bu) == 2u) {                  /* 0x005FEA */
        uint16_t p = rd16(m, sp + 8u);                 /* 0x005FF2 */
        uint32_t s = rd32(m, a5 + 0x0230u + (uint32_t)(int16_t)p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
        int32_t diff;
        if ((int32_t)(s - 0x05F5E0FFu) >= 0)           /* 0x006000-0x006006 bmi */
            s = 0x05F5E0FFu;                           /* 0x006008 */
        wr32(m, a5 + 0x0230u + (uint32_t)(int16_t)p * 4u, s); /* 0x00600E */
        diff = (int32_t)(s - rd32(m, a5 + 0x0220u));   /* 0x006014 */
        if (diff >= 0) {                               /* 0x006018 bmi */
            int ok = (diff != 0);                      /* 0x00601A bne */
            if (!ok) {
                uint16_t d2 = rd16(m, a5 + 0x0242u + (uint32_t)(int16_t)p * 2u); /* 0x00601C */
                r->d[2] = set_word(r->d[2], d2);
                ok = (((int16_t)(d2 - rd16(m, a5 + 0x0240u))) >= 0); /* 0x006022-0x006026 bmi */
            }
            if (ok) {
                wr32(m, a5 + 0x0220u, s);              /* 0x006028 */
                wr16(m, a5 + 0x0240u, rd16(m, a5 + 0x0242u + (uint32_t)(int16_t)p * 2u)); /* 0x00602C */
            }
        }
    }
    r->d[0] = sv_d0;                                   /* 0x006034 */
    r->d[1] = sv_d1;
    r->a[7] = sp + 4u;                                 /* 0x006038 rts */
}

/* ROM 0x0A9F54: spawn chain/boss-defeat score sparkle and award score to player. */
static int h_0A9F54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv_d[4], sv_a[3];
    uint16_t y = rd16(m, sp + 4u), x = rd16(m, sp + 6u);
    uint16_t idx = rd16(m, sp + 8u), pl = rd16(m, sp + 10u);
    uint32_t tbl, a1, score;
    uint16_t d0;

    for (int i = 0; i < 4; i++) sv_d[i] = r->d[i];
    for (int i = 0; i < 3; i++) sv_a[i] = r->a[i + 1];
    push_movem(m, r, 0x0E0Fu);                         /* 0x0A9F54 movem.l d0-d3/a1-a3,-(a7) */

    push_word(m, r, 0x00ECu);                          /* 0x0A9F68 */
    push_word(m, r, x);                                /* 0x0A9F6C */
    push_word(m, r, y);                                /* 0x0A9F6E */
    r->d[0] = set_word(r->d[0], x);
    r->d[1] = set_word(r->d[1], y);
    r->d[2] = set_word(r->d[2], idx);
    r->d[3] = set_word(r->d[3], pl);
    push_long(m, r, 0x000A9F76u);                      /* 0x0A9F70 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x0A9F76 */

    if (!(r->sr & 1u)) {                               /* 0x0A9F7A bcs */
        tbl = (rd8(m, a5 + 0x6A60u) == 0u) ? 0x000AA03Cu : 0x000AA09Cu; /* 0x0A9F7E-0x0A9F8A */
        r->a[2] = tbl;
        if ((int16_t)idx > 0x17)                       /* 0x0A9F8E-0x0A9F92 */
            idx = 0x0Fu;                               /* 0x0A9F94 */
        r->d[2] = set_word(r->d[2], idx);
        if ((int16_t)idx > 0x0F) {                     /* 0x0A9F98-0x0A9F9C */
            d0 = rd16(m, 0x000AA024u + (uint32_t)(int16_t)pl * 2u); /* 0x0A9FA8 */
            r->d[0] = set_word(r->d[0], d0);
            if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
                rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0A9FAE-0x0A9FC0 */
                wr16(m, a5 - 0x32B4u, d0);             /* 0x0A9FCE */
                push_word(m, r, d0);                   /* 0x0A9FD2 */
                push_long(m, r, 0x000A9FDAu);          /* 0x0A9FD4 jsr 0x0F42E6 */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                         /* 0x0A9FDA */
            } else {
                wr16(m, r->a[7] - 2u, d0);             /* 0x0A9FC2 */
                if (d0 == 0x008Bu) {                   /* 0x0A9FC4-0x0A9FCC */
                    wr16(m, a5 - 0x32B4u, d0);
                    push_word(m, r, d0);
                    push_long(m, r, 0x000A9FDAu);
                    if (Bb_0F42E6(m, r) < 0)
                        return -1;
                    r->a[7] += 2u;
                }
            }
        }
        wr16(m, r->a[3] + 4u, rd16(m, tbl + (uint32_t)(int16_t)idx * 4u)); /* 0x0A9FDC */
        a1 = (a5 - 0x36B8u) + (uint32_t)pl * 0x80u;    /* 0x0A9FE2-0x0A9FEC */
        d0 = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9FEE-0x0A9FF2 */
        r->a[1] = a1;
        r->d[0] = (uint32_t)d0;
        wr8(m, r->a[3] + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int16_t)d0)); /* 0x0A9FF6 */
    } else {
        tbl = r->a[2];
    }
    score = rd16(m, tbl + 2u + (uint32_t)(int16_t)idx * 4u); /* 0x0A9FFE-0x0AA000 */
    if (score == 0xFFFFu)                              /* 0x0AA004 */
        score = 0x000186A0u;                           /* 0x0AA00A */
    r->d[0] = score;
    push_word(m, r, pl);                               /* 0x0AA010 */
    push_long(m, r, score);                            /* 0x0AA012 */
    push_long(m, r, 0x000AA01Au);                      /* 0x0AA014 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                                     /* 0x0AA01A */

    for (int i = 0; i < 4; i++) r->d[i] = sv_d[i];     /* 0x0AA01E movem.l (a7)+ */
    for (int i = 0; i < 3; i++) r->a[i + 1] = sv_a[i];
    r->a[7] = sp + 4u;                                 /* 0x0AA022 rts */
    return 0;
}

/* ROM 0x0CD1B0: if bit 1 of +3(A6) is set, transition boss to defeat state 0x0CC7AC. */
static int h_0CD1B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0, d1;

    if (!(rd8(m, a6 + 3u) & 0x02u)) {                  /* 0x0CD1B0-0x0CD1B6 */
        r->a[7] += 4u;                                 /* 0x0CD292 rts */
        return 0;
    }
    wr32(m, r->a[4], 0x000CC7ACu);                     /* 0x0CD1BA */
    wr8(m, a5 + 0x6ED8u, 1u);                          /* 0x0CD1C0 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CD1C6 */

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {                  /* 0x0CD1CC-0x0CD1EC */
        wr16(m, a5 - 0x32B4u, 0x0047u);                /* 0x0CD1EE */
        push_word(m, r, 0x0047u);                      /* 0x0CD1F4 */
        push_long(m, r, 0x000CD1FEu);                  /* 0x0CD1F8 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                 /* 0x0CD1FE */
    } else {
        wr16(m, r->a[7] - 2u, 0x0047u);                /* 0x0CD1E0 move.w #$47,-(a7) */
    }
    push_word(m, r, 0u);                               /* 0x0CD200 */
    push_long(m, r, rd32(m, a6 + 6u));                 /* 0x0CD204 */
    push_long(m, r, rd32(m, a6 + 0x0Au));              /* 0x0CD208 */
    push_long(m, r, a6);                               /* 0x0CD20C */
    push_word(m, r, 0x21u);                            /* 0x0CD20E */
    push_long(m, r, 0x000CD218u);                      /* 0x0CD212 jsr 0x042694 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                                  /* 0x0CD218 */

    push_word(m, r, 0u);                               /* 0x0CD21C */
    push_long(m, r, rd32(m, a6 + 6u));                 /* 0x0CD220 */
    push_long(m, r, rd32(m, a6 + 0x0Au));              /* 0x0CD224 */
    push_long(m, r, a6);                               /* 0x0CD228 */
    push_word(m, r, 0x29u);                            /* 0x0CD22A */
    push_long(m, r, 0x000CD234u);                      /* 0x0CD22E jsr 0x042694 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                                  /* 0x0CD234 */

    wr32(m, a6 + 0x26u, 0x000CC308u);                  /* 0x0CD238 */
    wr32(m, a6 + 0x2Au, 0x000CC308u);                  /* 0x0CD240 */
    wr16(m, a6 + 0x2Eu, 0u);                           /* 0x0CD248 */
    wr8(m, a6 + 0x70u, 0u);                            /* 0x0CD24C */
    push_long(m, r, 0x000CD256u);                      /* 0x0CD250 jsr 0x0D18DC */
    h_0D18DC(m, r);
    push_long(m, r, 0x000CD25Cu);                      /* 0x0CD256 jsr 0x0C97C8 */
    h_0C97C8(m, r);

    d0 = rd16(m, 0x000CD294u + (uint32_t)((int32_t)(int16_t)rd16(m, a5 + 0x00F6u) * 2)); /* 0x0CD260-0x0CD264 */
    d0 = (uint16_t)(d0 + 0x0Fu);                       /* 0x0CD26C */
    r->d[0] = d0;
    r->d[1] = 0u;                                      /* 0x0CD25E */
    if (rd16(m, a5 + 0x01E0u) != 0u) {                 /* 0x0CD270 */
        d1 = (uint16_t)(rd16(m, a5 + 0x01E0u) - 1u);   /* 0x0CD276-0x0CD27A */
        r->d[1] = d1;
        push_word(m, r, (uint16_t)d1);                 /* 0x0CD27C */
        push_word(m, r, (uint16_t)d0);                 /* 0x0CD27E */
        push_word(m, r, rd16(m, a6 + 6u));             /* 0x0CD280 */
        push_word(m, r, rd16(m, a6 + 0x0Au));          /* 0x0CD284 */
        push_long(m, r, 0x000CD28Eu);                  /* 0x0CD288 jsr 0x0A9F54 */
        if (h_0A9F54(m, r) < 0)
            return -1;
        r->a[7] += 8u;                                 /* 0x0CD28E */
    }
    r->a[7] += 4u;                                     /* 0x0CD292 rts */
    return 0;
}

int Bb_0CC776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t spd_idx;
    uint32_t d0;

    wr16(m, a6 + 0x18u, 0x3535u);                      /* 0x0CC776 */
    wr32(m, r->a[4], 0x000CC776u);                     /* 0x0CC77C */
    wr16(m, a6 + 0x16u, 6u);                           /* 0x0CC782 */

    /* 0x0CC788 bsr.w 0x0CC7DE */
    spd_idx = rd16(m, a5 + 0x01C8u);                   /* 0x0CC7DE */
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)spd_idx * 4)); /* 0x0CC7E2 */

    d0 = rd8(m, a6 + 0x70u);                           /* 0x0CC78C-0x0CC78E */
    r->d[0] = d0;
    push_long(m, r, 0x000CC79Au);                      /* 0x0CC792 jsr ([$cc7a0,pc,d0.w*4]) */
    switch (d0) {
    case 0:
        if (h_0CD070(m, r) < 0) return -1;
        break;
    case 1:
        h_0CD0EA(m, r);
        break;
    case 2:
        if (h_0CD12C(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x000CC79Eu);                      /* 0x0CC79A bsr.w 0x0CD1B0 */
    if (h_0CD1B0(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x0CC79E rts */
    return 0;
}
