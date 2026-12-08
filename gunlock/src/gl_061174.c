/* ROM 0x061174: per-frame update of the 8 part slots at A4+0x160: age the
 * slot timers, hit-test each live part against the 0x25676 box, apply the
 * damage (0x1F24 score; on destruction 0x0619B0 -> 0x03BBAA -> 0x03A3B8 plus
 * the frame re-pick 0x0614E6), then let 0x0612CA draw the slot. */
#include "gl_auto.h"

/* ---- ROM 0x03A3B8: claim a free 0x180-byte object slot (0x414208 forwards,
 * 0x418A08 backwards) and initialise it; A1 = slot or 0. ---------------- */
static int Gl_03A3B8_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;
    int d7;
    uint8_t b;
    int found = 0;

    r->a[7] = sp - 4u;                                  /* 0x03A3B8 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    b = (uint8_t)~rd8(m, r->a[5] + 0x6209u);            /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi */
        a1 = 0x00418A08u;                               /* 0x03A3DE */
        d7 = 0x2F;
        for (;;) {
            a1 -= 0x180u;                               /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) {                    /* 0x03A3EC tst.w (a1) */
                found = 1;
                break;
            }
            d7--;
            if (d7 < 0) {
                break;
            }
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 */
        d7 = 0x2F;
        for (;;) {
            if (rd16(m, a1) == 0u) {                    /* 0x03A3CA tst.w (a1) */
                found = 1;
                break;
            }
            a1 += 0x180u;                               /* 0x03A3CE */
            d7--;
            if (d7 < 0) {
                break;
            }
        }
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A3D6 / 0x03A3F4 */
    r->a[7] += 4u;
    if (!found) {
        r->a[1] = 0u;                                   /* 0x03A3D8 suba.l a1,a1 */
        return 0;                                       /* 0x03A3DC tst.l a1 ; rts */
    }
    /* 0x03A3FC */
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 0x04u,
         rd32(m, 0x0003904Cu + (r->d[3] & 0xFFFFu) * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 0x08u, r->d[0]);                       /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                       /* 0x03A40C */
    wr32(m, a1 + 0x3Cu, 0u);                            /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                            /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                            /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                       /* 0x03A41C */
    wr16(m, a1 + 0x26u, 0x07FFu);                       /* 0x03A422 */
    r->a[1] = a1;
    return 0;                                           /* 0x03A42C rts */
}

/* ---- ROM 0x03BBAA: spawn object type D3=0x0B at A4+0x46 (= D0.w) through
 * 0x03A3B8, with A0 as its sprite table and A4+8 as its source. ---------- */
static int Gl_03BBAA_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[4] = rd32(m, r->a[4] + 0x46u);                 /* 0x03BBAA move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x03BBAE move.w d0,d4 */
    r->d[3] = 0x0Bu;                                    /* 0x03BBB0 moveq #$b,d3 */
    push_long(m, r, 0x03BBB8u);                         /* 0x03BBB2 jsr 0x3A3B8 */
    if (Gl_03A3B8_(m, r) < 0) {
        return -1;
    }
    if (r->a[1] == 0u) {                                /* 0x03BBB8 beq */
        r->a[7] = sp + 4u;                              /* 0x03BBC6 rts */
        return 0;
    }
    wr32(m, r->a[1] + 0x64u, r->a[0]);                  /* 0x03BBBA move.l a0,$64(a1) */
    r->a[0] = r->a[4] + 0x08u;                          /* 0x03BBBE */
    wr32(m, r->a[1] + 0x60u, r->a[0]);                  /* 0x03BBC2 */
    r->a[7] = sp + 4u;                                  /* 0x03BBC6 rts */
    return 0;
}

/* ---- ROM 0x0619B0: pick the sprite/flag pair for part A2 from the 8-byte
 * tables at 0x0619E2 / 0x0619E6 and hand them to 0x03BBAA. -------------- */
static int Gl_0619B0_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint32_t off;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2);    /* 0x0619B0 move.w (a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 3); /* 0x0619B2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x0038u); /* 0x0619B4 */
    off = r->d[0] & 0xFFFFu;
    r->a[0] = rd32(m, 0x0619E2u + off);                 /* 0x0619B8 movea.l */
    r->d[0] = rd32(m, 0x0619E6u + off);                 /* 0x0619BC move.l */
    r->a[7] = sp - 24u;                                 /* 0x0619C0 movem.l d3-d7/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[3]);
    wr32(m, r->a[7] + 4u, r->d[4]);
    wr32(m, r->a[7] + 8u, r->d[5]);
    wr32(m, r->a[7] + 12u, r->d[6]);
    wr32(m, r->a[7] + 16u, r->d[7]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    push_long(m, r, 0x0619CAu);                         /* 0x0619C4 jsr 0x3BBAA */
    if (Gl_03BBAA_(m, r) < 0) {
        return -1;
    }
    r->d[3] = rd32(m, r->a[7] + 0u);                    /* 0x0619CA movem.l (a7)+ */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                      /* 0x0619CE rts */
    return 0;
}

/* ---- ROM 0x0614E6: re-pick the 4 frame words of part A2 from the mask of
 * its remaining hitbox words and install the matching frame table. -------- */
static void Gl_0614E6_set(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t base)
{
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] << 3); /* asl.w #3,d2 */
    wr32(m, a2 + 0x04u,
         base + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 2u); /* lea (a3,d2.w*2),a3 */
}

static int Gl_0614E6_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int d3;

    r->d[2] = 0u;                                       /* 0x0614E6 moveq #0,d2 */
    r->d[4] = 0u;                                       /* 0x0614E8 moveq #0,d4 */
    r->d[3] = 3u;                                       /* 0x0614EA moveq #3,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a2 + 0x08u); /* 0x0614EC */
    d3 = 3;
    for (;;) {
        uint32_t a0 = a2 + 0x14u;                       /* 0x0614F0 lea $14(a2),a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[5]; /* 0x0614F4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                  | rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u); /* 0x0614F6 */
        if ((r->d[0] & 0x8000u) != 0u) {                /* 0x0614FA bpl */
            uint8_t b = (uint8_t)r->d[4];               /* 0x0614FC bset.b d2,d4 */
            b |= (uint8_t)(1u << ((uint16_t)r->d[2] & 7u));
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
        }
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                  | (uint16_t)(((uint16_t)r->d[5] + 1u) & 3u); /* 0x0614FE..0x061500 */
        r->d[2] = (r->d[2] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)r->d[2] + 1u); /* 0x061504 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(d3 - 1); /* 0x061506 dbra d3 */
        d3 = (int)(uint16_t)r->d[3];
        if ((uint16_t)r->d[3] == 0xFFFFu) {
            break;
        }
    }
    /* 0x06150A */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a2 + 0x08u);
    if ((uint16_t)r->d[5] != 0u) {                      /* 0x06150E bne */
        r->d[2] = 4u;                                   /* 0x061514 moveq #4,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[5]); /* 0x061516 */
    } else {
        r->d[2] = 0u;                                   /* 0x061510 moveq #0,d2 */
    }
    switch ((uint16_t)r->d[4]) {
    case 1:  Gl_0614E6_set(m, r, a2, 0x00061630u); return 0; /* 0x06151E */
    case 5:  Gl_0614E6_set(m, r, a2, 0x000616A0u); return 0; /* 0x061534 */
    case 3:  Gl_0614E6_set(m, r, a2, 0x00061710u); return 0; /* 0x06154A */
    case 7:  Gl_0614E6_set(m, r, a2, 0x00061780u); return 0; /* 0x061560 */
    case 0xF: Gl_0614E6_set(m, r, a2, 0x000617F0u); return 0; /* 0x061576 */
    case 9:  Gl_0614E6_set(m, r, a2, 0x00061860u); return 0; /* 0x06158C */
    case 0xB: Gl_0614E6_set(m, r, a2, 0x000618D0u); return 0; /* 0x0615A2 */
    case 0xD: Gl_0614E6_set(m, r, a2, 0x00061940u); return 0; /* 0x0615B8 */
    default:                                            /* 0x0615C8 */
        wr16(m, a2 + 0x14u, 0xFFFFu);
        wr16(m, a2 + 0x16u, 0xFFFFu);
        wr16(m, a2 + 0x18u, 0xFFFFu);
        wr16(m, a2 + 0x1Au, 0xFFFFu);
        Gl_0614E6_set(m, r, a2, 0x000617F0u);           /* 0x0615E0 */
        return 0;
    }
}

/* ---- ROM 0x025676: `jsr 0x257EA ; bra.w 0x25930` (8 bytes, not in
 * gl_auto.h). ------------------------------------------------------------- */
static int Gl_025676_(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                         /* 0x025676 jsr 0x256AA */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                             /* 0x02567A bra.w 0x25930 */
}

/* ---- ROM 0x0613E0: per-part switch through the offset table at 0x061418
 * (0x00CC = bare rts, 0x0008 / 0x0046 / 0x0096 = handlers; the handlers'
 * callees 0x0424AE / 0x03A3B8 wrapper are not translated). --------------- */
static int Gl_0613E0_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];
    int idx;

    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) {             /* 0x0613E0 */
        r->a[7] = sp + 4u;                              /* 0x0613E6 rts */
        return 0;
    }
    if ((rd8(m, a2 + 0x0Fu) & 0x80u) != 0u) {           /* 0x0613E8 tst.b $f(a2) ; bpl */
        wr16(m, a2 + 0x0Eu, 0u);                        /* 0x0613EE clr.w $e(a2) */
        r->a[7] = sp + 4u;                              /* 0x0613F2 rts */
        return 0;
    }
    if ((int16_t)rd16(m, a2 + 0x1Cu) > 0x63) {          /* 0x0613F4 cmpi.w #$63 ; bgt */
        /* 0x061406 */
    } else if (((uint16_t)(rd16(m, a2 + 0x1Cu) - 0x40u) & 0x8000u) != 0u) { /* 0x0613FC bmi */
        /* 0x061406 */
    } else {
        r->a[7] = sp + 4u;                              /* 0x061404 rts */
        return 0;
    }
    /* 0x061406 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (rd16(m, a2 + 0x0Eu) & 3u);
    idx = (int)(uint16_t)rd16(m, 0x061418u + (r->d[0] & 0xFFFFu) * 2u); /* 0x06140E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)idx;
    switch (idx) {
    case 0x00CC:
        r->a[7] = sp + 4u;                              /* 0x0614E4 rts */
        return 0;
    case 0x0008:
        /* 0x061420 */
        r->d[0] = rd32(m, r->a[4] + 0xA0u);
        r->d[1] = rd32(m, r->a[4] + 0xA4u) - 0xA00u;
        r->d[4] = 0u;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x5CF0u);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] + 0x2Cu);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] << 8);
        r->d[4] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4];
        r->d[4] += 0x20000u;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x00C0u;
        r->a[0] = r->a[4] + 0x08u;
        return -1;                                      /* 0x06144E jsr 0x0424AE: not translated */
    case 0x0046:
        /* 0x06145E */
        wr16(m, a2 + 0x0Eu, 0u);
        r->d[0] = rd32(m, r->a[4] + 0xA0u) - rd32(m, r->a[5] - 0x2968u);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);    /* 0x06146A asr.l #8 */
        if ((r->d[0] & 0x8000u) != 0u) {
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | (uint16_t)(0u - (uint16_t)r->d[0]); /* 0x061470 neg.w */
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x6C) {        /* 0x061472 cmpi.w #$6c ; ble */
            r->a[7] = sp + 4u;                          /* 0x061478 rts */
            return 0;
        }
        r->d[0] = rd32(m, r->a[4] + 0xA0u) + 0x100u;
        r->d[1] = rd32(m, r->a[4] + 0xA4u) - 0x800u;
        r->d[2] = 0u;
        r->d[4] = 0u;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x003Bu;
        r->a[0] = r->a[4] + 0x08u;
        return -1;                                      /* 0x061498 jsr 0x03A3B8 wrapper: not translated */
    case 0x0096:
        /* 0x0614AE */
        wr16(m, a2 + 0x0Eu, 0u);
        r->d[0] = rd32(m, r->a[4] + 0xA0u) + 0x100u;
        r->d[1] = rd32(m, r->a[4] + 0xA4u) - 0x800u;
        r->d[2] = 0u;
        r->d[4] = 1u;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x003Bu;
        r->a[0] = r->a[4] + 0x08u;
        return -1;                                      /* 0x0614D0 jsr 0x03A3B8 wrapper: not translated */
    default:
        return -1;
    }
}

/* ---- ROM 0x0612CA: draw one part slot at A2. --------------------------- */
static int Gl_0612CA_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint32_t a0;

    wr32(m, a4 + 0xA8u, r->d[3]);                       /* 0x0612CA move.l d3,$a8(a4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + 0x08u); /* 0x0612CE */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] << 3); /* 0x0612D2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[2] + rd16(m, a2 + 0x0Cu)); /* 0x0612D4 */
    a0 = rd32(m, a2 + 0x04u);                           /* 0x0612D8 movea.l $4(a2),a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
              | rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 2u); /* 0x0612DC */
    wr16(m, a4 + 0xACu, (uint16_t)r->d[5]);             /* 0x0612E0 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a2);    /* 0x0612E4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | rd16(m, 0x061376u + (r->d[6] & 0xFFFFu) * 2u); /* 0x0612E6 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x0612EC */
    r->d[0] <<= 8;                                      /* 0x0612EE */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | rd16(m, 0x061386u + (r->d[6] & 0xFFFFu) * 2u); /* 0x0612F0 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x0612F6 */
    r->d[1] <<= 8;                                      /* 0x0612F8 */
    r->d[0] += rd32(m, a4 + 0x08u);                     /* 0x0612FA */
    r->d[1] += rd32(m, a4 + 0x0Cu);                     /* 0x0612FE */
    r->d[1] += rd32(m, a4 + 0xCCu);                     /* 0x061302 */
    wr32(m, a4 + 0xA0u, r->d[0]);                       /* 0x061306 */
    wr32(m, a4 + 0xA4u, r->d[1]);                       /* 0x06130A */
    r->a[0] = 0x000C2C6Eu;                              /* 0x06130E */

    if (rd8(m, a4 + 0x86u) != 0u && rd32(m, a4 + 0x10u) == 0u) { /* 0x061314..0x06131E */
        r->a[7] = sp - 12u;                             /* 0x061320 movem.l d7/a1-a2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[7]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        wr32(m, r->a[7] + 8u, r->a[2]);
        push_long(m, r, 0x06132Au);                     /* 0x061324 jsr 0x2DD84 */
        if (Gl_02DD84(m, r) < 0) {
            return -1;
        }
        r->d[7] = rd32(m, r->a[7] + 0u);                /* 0x06132A movem.l (a7)+ */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_long(m, r, 0x061332u);                     /* 0x06132E jsr 0x0613E0 */
        if (Gl_0613E0_(m, r) < 0) {
            return -1;
        }
    } else {
        r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;         /* 0x061334..0x061338 */
        r->a[7] = sp - 12u;                             /* 0x06133E */
        wr32(m, r->a[7] + 0u, r->d[7]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        wr32(m, r->a[7] + 8u, r->a[2]);
        push_long(m, r, 0x061348u);                     /* 0x061342 jsr 0x29B76 */
        if (Gl_029B76(m, r) < 0) {
            return -1;
        }
        r->d[7] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
    }
    /* 0x06134C */
    r->d[0] = rd32(m, a4 + 0xA0u);
    r->d[1] = rd32(m, a4 + 0xA4u);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = rd32(m, a4 + 0xA8u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0xACu);
    r->a[0] = 0x000C2C6Eu;
    r->a[7] = sp - 12u;                                 /* 0x061366 */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    push_long(m, r, 0x061370u);                         /* 0x06136A jsr 0x2BC2C */
    if (Gl_02BC2C(m, r) < 0) {
        return -1;
    }
    r->d[7] = rd32(m, r->a[7] + 0u);                    /* 0x061370 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x061374 rts */
    return 0;
}

int Gl_061174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int d7;

    r->a[2] = a4 + 0x160u;                              /* 0x061174 lea $160(a4),a2 */
    r->d[7] = 7u;                                       /* 0x061178 moveq #7,d7 */
    r->d[6] = 0u;                                       /* 0x06117A moveq #0,d6 */
    d7 = 7;
    for (;;) {
        if (rd8(m, r->a[2] + 0x0Au) != 0u) {            /* 0x06117C tst.b $a(a2) */
            goto next_slot;
        }
        if (rd8(m, a4 + 0x86u) == 0u) {                 /* 0x061184 */
            goto tail;
        }
        if ((int16_t)rd16(m, r->a[2] + 0x1Cu) > 0x63) { /* 0x06118C cmpi.w #$63 ; bgt */
            goto at_611d2;
        }
        if ((int16_t)rd16(m, r->a[2] + 0x1Cu) < 0x63) { /* 0x061194 bmi */
            goto at_611ae;
        }
        /* 0x06119C */
        wr16(m, r->a[2] + 0x08u, (uint16_t)((rd16(m, r->a[2] + 0x08u) + 1u) & 3u));
        wr16(m, r->a[2] + 0x0Cu, 0u);
        wr16(m, r->a[2] + 0x02u, 0u);
    at_611ae:
        /* 0x0611AE */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[2] + 0x1Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 0x40u);
        if (((uint16_t)r->d[0] & 0x8000u) != 0u) {      /* 0x0611B6 bmi */
            goto at_611d2;
        }
        r->d[1] = 0x23u;                                /* 0x0611B8 moveq #$23,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[0]); /* 0x0611BA */
        if ((int16_t)(uint16_t)r->d[1] >= 5) {          /* 0x0611BC cmpi.w #$5 ; bpl */
            uint32_t num = r->d[1];                     /* 0x0611C6 divu.w #$5,d1 */
            r->d[1] = ((uint32_t)(uint16_t)(num % 5u) << 16) | (uint16_t)(num / 5u);
        } else {
            r->d[1] = 0u;                               /* 0x0611C2 moveq #0,d1 */
        }
        wr16(m, r->a[2] + 0x0Cu, (uint16_t)r->d[1]);    /* 0x0611CA */
        goto tail;                                      /* 0x0611CE jmp $612a6 */

    at_611d2:
        /* 0x0611D2 */
        r->a[1] = r->a[2] + 0x14u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (rd16(m, r->a[2] + 0x08u) & 3u);
        r->d[2] = (r->d[2] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2]); /* 0x0611DE */
        r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2];
        if ((rd16(m, r->a[1]) & 0x8000u) != 0u) {       /* 0x0611E4 tst.w (a1) ; bmi */
            goto tail;
        }
        if ((int16_t)rd16(m, r->a[2] + 0x1Cu) > 0x63) { /* 0x0611EA cmpi.w #$63 ; bgt */
            /* 0x0611FE */
        } else if (((uint16_t)(rd16(m, r->a[2] + 0x1Cu) - 0x40u) & 0x8000u) == 0u) { /* 0x0611F4 bpl */
            goto tail;
        }
        if (rd32(m, a4 + 0x10u) != 0u) {                /* 0x0611FE tst.l $10(a4) */
            goto tail;
        }
        {
            uint16_t mask;

            r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, r->a[2]); /* 0x061206 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | rd16(m, 0x061376u + (r->d[6] & 0xFFFFu) * 2u); /* 0x061208 */
            r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x06120E */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | (uint16_t)((uint16_t)r->d[0] << 8); /* 0x061210 asl.w #8 */
            r->d[2] = rd32(m, a4 + 0x08u) + r->d[0];    /* 0x061212..0x061216 */
            wr32(m, a4 + 0xA0u, r->d[2]);               /* 0x061218 */
            r->d[3] = r->d[2];                          /* 0x06121C */
            r->d[2] = (uint32_t)((int32_t)r->d[2] - 0x400); /* 0x06121E subi.l #$400 */
            r->d[3] = r->d[3] + 0x400u;                 /* 0x061224 addi.l #$400 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | rd16(m, 0x061386u + (r->d[6] & 0xFFFFu) * 2u); /* 0x06122A */
            r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x061230 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | (uint16_t)((uint16_t)r->d[0] << 8); /* 0x061232 asl.w #8 */
            r->d[4] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xCCu) + r->d[0]; /* 0x061234..0x06123C */
            wr32(m, a4 + 0xA4u, r->d[4]);               /* 0x06123E */
            r->d[5] = r->d[4];                          /* 0x061242 */
            r->d[4] = (uint32_t)((int32_t)r->d[4] - 0x600); /* 0x061244 */
            r->d[5] = r->d[5] + 0x600u;                 /* 0x06124A */

            r->a[7] = sp - 12u;                         /* 0x061250 movem.l d6-d7/a2,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[6]);
            wr32(m, r->a[7] + 4u, r->d[7]);
            wr32(m, r->a[7] + 8u, r->a[2]);
            push_long(m, r, 0x06125Au);                 /* 0x061254 jsr 0x25676 */
            if (Gl_025676_(m, r) < 0) {
                return -1;
            }
            r->d[6] = rd32(m, r->a[7] + 0u);            /* 0x06125A movem.l (a7)+ */
            r->d[7] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            mask = (uint16_t)((uint16_t)r->d[1] & 0x3FFFu); /* 0x06125E..0x061260 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | mask;
            if (mask == 0u) {                           /* 0x061264 beq */
                goto tail;
            }
            r->a[1] = r->a[2] + 0x14u;                  /* 0x061266 */
            r->d[2] = rd16(m, r->a[2] + 0x08u) & 3u;      /* 0x06126A move.w ; 0x06126E andi.l #$3 (clears the high word) */
            r->d[2] = (r->d[2] & 0xFFFF0000u)
                      | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2]); /* 0x061274 */
            r->a[1] += r->d[2];                         /* 0x061276 adda.l d2,a1 */

            for (;;) {
                wr16(m, r->a[1],
                     (uint16_t)((uint16_t)rd16(m, r->a[1]) - mask)); /* 0x061278 */
                if ((rd16(m, r->a[1]) & 0x8000u) == 0u) { /* 0x06127A bpl */
                    if (rd16(m, r->a[2] + 0x1Eu) & 0x8000u) { /* 0x06129A tst.w $1e(a2) */
                        wr16(m, r->a[2] + 0x1Eu, 1u); /* 0x0612A0 move.w #$1,$1e(a2) */
                        break;
                    }
                    continue;
                }
                /* destroyed (0x06127C) */
                r->d[0] = 0x00001000u;                  /* 0x06127C move.l #$1000,d0 */
                r->d[1] = (r->d[1] & 0xFFFF0000u)
                          | ((uint16_t)r->d[1] & 0xC000u); /* 0x061282 andi.w #$c000 */
                push_long(m, r, 0x06128Cu);             /* 0x061286 jsr 0x1F24 */
                if (Gl_001F24(m, r) < 0) {
                    return -1;
                }
                wr16(m, r->a[5] - 0x4732u,
                     (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u)); /* 0x06128C */
                push_long(m, r, 0x061294u);             /* 0x061290 jsr 0x0619B0 */
                if (Gl_0619B0_(m, r) < 0) {
                    return -1;
                }
                push_long(m, r, 0x061298u);             /* 0x061294 jsr 0x0614E6 */
                if (Gl_0614E6_(m, r) < 0) {
                    return -1;
                }
                break;                                  /* 0x061298 bra $612a6 */
            }
        }

    tail:
        /* 0x0612A6 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[2] + 0x1Eu);
        if (((uint16_t)r->d[0] & 0x8000u) == 0u) {      /* 0x0612AE bmi */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0612B0 subq.w #1 */
            wr16(m, r->a[2] + 0x1Eu, (uint16_t)r->d[0]);
            if (((uint16_t)r->d[0] & 0x8000u) == 0u) {  /* 0x0612B6 bmi */
                r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u; /* 0x0612B8 moveq #2,d3 */
            }
        }
        push_long(m, r, 0x0612BEu);                     /* 0x0612BA jsr 0x0612CA */
        if (Gl_0612CA_(m, r) < 0) {
            return -1;
        }

    next_slot:
        /* 0x0612BE */
        r->a[2] += 0x20u;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(d7 - 1); /* 0x0612C4 dbra d7 */
        d7 = (int)(uint16_t)r->d[7];
        if ((uint16_t)r->d[7] == 0xFFFFu) {
            break;
        }
    }
    r->a[7] = sp + 4u;                                  /* 0x0612C8 rts */
    return 0;
}
