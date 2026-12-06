/* ROM 0x0B8F62: boss patrol state: dive-slam (0x0B905C) if target player is directly below, reverse on wall bit 1 of +1, advance X by +0x68 until +0x64 hits 0x0B9006[phase], then rise (0x0B9018->0x0B9028) at screen edges or dash-prep (0x0B9074). */
/* Fix (stack): 0x0D1788 now sets A0/A1/D0 and pushes return PC 0x0D179C, so the
 * 0x01B434 movem save and the dispatcher frame match the ROM. */
#include "bb_auto.h"

/* ROM 0x0B090E: request player reselection if current target is inactive. */
static void h_0B090E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t p = rd8(m, a5 + 0x6D0Au);                    /* 0x0B090E */

    r->d[0] = p;
    if (rd8(m, a5 - 0x3280u + p) != 2u)                  /* 0x0B0914-0x0B091C */
        wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) | 8u)); /* 0x0B091E */
    r->a[7] += 4u;                                       /* 0x0B0924 */
}

/* ROM 0x0B0926: rotate target player and save previous target. */
static void h_0B0926(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t p = rd8(m, a5 + 0x6D09u);

    wr8(m, a5 + 0x6D0Au, p);                             /* 0x0B0926 */
    wr32(m, a5 + 0x6D00u, rd32(m, a5 + 0x6CFCu));        /* 0x0B092C */
    p ^= 1u;
    wr8(m, a5 + 0x6D09u, p);                             /* 0x0B0932 */
    if (rd8(m, a5 - 0x3280u + p) != 2u) {                /* 0x0B0938-0x0B0946 */
        p ^= 1u;                                         /* 0x0B0948 */
        if (rd8(m, a5 - 0x3280u + p) != 2u) {            /* 0x0B094C-0x0B0954 */
            r->d[0] = p;
            wr32(m, a5 + 0x6CFCu, 0xFFFFFFFFu);          /* 0x0B0964 */
            r->a[7] += 4u;                               /* 0x0B096C */
            return;
        }
        wr8(m, a5 + 0x6D09u, p);                         /* 0x0B0956 */
    }
    r->d[0] = p;
    wr32(m, a5 + 0x6CFCu, rd32(m, 0x000B089Cu + (uint32_t)p * 4u)); /* 0x0B095A */
    r->a[7] += 4u;                                       /* 0x0B0962 */
}

/* ROM 0x0B096E: rebuild eligible-player bits in A5+0x6D08. */
static void h_0B096E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) & 0xFCu)); /* 0x0B096E */
    for (int p = 1; p >= 0; p--) {                       /* 0x0B0974, 0x0B0994 */
        r->a[0] = rd32(m, 0x000B089Cu + (uint32_t)p * 4u); /* 0x0B0978 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)p) == 2u &&  /* 0x0B097E-0x0B0986 */
            (rd8(m, r->a[0] + 1u) & 0x80u) == 0u)        /* 0x0B0988-0x0B098E */
            wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) | (1u << p))); /* 0x0B0990 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] += 4u;                                       /* 0x0B0998 */
}

/* ROM 0x0B08D0: update player selection and eligible-player mask. */
static void h_0B08D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint8_t mode;

    push_long(m, r, sv_a0);                              /* 0x0B08D0 movem.l d0/a0,-(a7) */
    push_long(m, r, sv_d0);
    push_long(m, r, 0x000B08D8u);                        /* 0x0B08D4 */
    h_0B090E(m, r);
    mode = (uint8_t)((rd8(m, a5 + 0x6D08u) >> 2) & 3u);  /* 0x0B08D8 */
    r->d[0] = mode;
    push_long(m, r, 0x000B08E4u);                        /* 0x0B08DE */
    if (mode == 1u) {
        uint16_t t = rd16(m, a5 + 0x6D04u);
        wr16(m, a5 + 0x6D04u, (uint16_t)(t - 1u));       /* 0x0B08F0 */
        if (t == 0u) {                                   /* 0x0B08F4 */
            push_long(m, r, 0x000B08FAu);                /* 0x0B08F6 */
            h_0B0926(m, r);
            wr16(m, a5 + 0x6D04u, rd16(m, a5 + 0x6D06u)); /* 0x0B08FA */
        }
    } else if (mode != 0u) {
        wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) & ~8u)); /* 0x0B0902 */
        push_long(m, r, 0x000B090Cu);                    /* 0x0B0908 */
        h_0B0926(m, r);
    }
    r->a[7] += 4u;
    push_long(m, r, 0x000B08E8u);                        /* 0x0B08E4 */
    h_0B096E(m, r);
    r->d[0] = sv_d0;                                     /* 0x0B08E8 */
    r->a[0] = sv_a0;
    r->a[7] += 12u;                                      /* 0x0B08E8-0x0B08EC */
}

/* ROM 0x0D1788: update the boss HP bar tilemap display. */
static int h_0D1788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[11];
    uint16_t d4, d0;
    uint8_t state;

    for (int i = 0; i < 6; i++) sv[i] = r->d[i];
    for (int i = 0; i < 5; i++) sv[6 + i] = r->a[i];
    r->a[7] -= 44u;                                      /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
    for (int i = 0; i < 11; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);
    /* 0x0D17B0 moveq #0,d0 ; move.b $6f1a(a5),d0 ; move.w d0,d4 ;
     * move.w $d17c2(pc,d0.w),d5 (the bsr saves 0x0D1790 at $d1788-4). */
    r->d[0] = rd8(m, a5 + 0x6F1Au);
    d4 = (uint16_t)r->d[0];
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x000D17C2u + d4 * 2u);
    push_long(m, r, 0x000D1790u);                        /* 0x0D178C bsr.w $d17b0 */
    r->a[7] += 4u;                                       /* 0x0D17C0 rts */
    state = rd8(m, a5 + 0x6F0Eu);                        /* 0x0D1790 moveq #0,d0 ; move.b $6f0e(a5),d0 */
    r->d[0] = state;
    push_long(m, r, 0x000D179Cu);                        /* 0x0D1796 jsr ([$d17a4,pc,d0.w*4]) */
    if (state == 0u) {                                   /* 0x0D17D4 */
        uint8_t cnt = rd8(m, a5 + 0x6F0Fu);
        wr8(m, a5 + 0x6F0Fu, (uint8_t)(cnt - 1u));       /* 0x0D17D4 */
        if (((uint8_t)(cnt - 1u) & 0x80u) != 0u) {       /* 0x0D17D8 bpl */
            wr8(m, a5 + 0x6F0Fu, 8u);                    /* 0x0D17DC */
            d0 = rd8(m, a5 + 0x6F16u);                   /* 0x0D17E4 */
            if (d4 != 0u)                                /* 0x0D17E8 */
                d0 = (uint16_t)(d0 << d4);               /* 0x0D17EC */
            if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D17EE-0x0D17F2 */
                if (rd8(m, a5 + 0x6F14u) == 0u)          /* 0x0D17F4 */
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u); /* 0x0D17FA */
                wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1802 */
            } else {
                uint32_t dest = rd32(m, a5 + 0x6F10u);
                uint32_t src = (rd8(m, a5 + 0x6F14u) == 0u) ? 0x00084C22u : 0x00084C1Eu; /* 0x0D1808-0x0D183A */
                r->a[0] = dest;                  /* 0x0D180E movea.l $6f10(a5),a0 */
                r->a[1] = src;                   /* 0x0D1812 movea.l #$84c22,a1 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; /* 0x0D17E2-0x0D17EC d0 = digit << d4 */
                push_long(m, r, src);
                push_word(m, r, 0x0056u);
                push_long(m, r, dest);
                push_long(m, r, (src == 0x00084C22u) ? 0x000D1826u : 0x000D184Eu);
                Bb_01B434_copy(m, r);
                r->a[7] += 10u;
                wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u)); /* 0x0D182A/0x0D1852 */
                wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) + 1u)); /* 0x0D1830/0x0D1858 */
                if (src == 0x00084C1Eu)
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) + 4u); /* 0x0D185C */
            }
        }
    } else if (state == 2u) {                            /* 0x0D18D6 */
        wr8(m, a5 + 0x6F14u, 0u);
    } else {
        return -1; /* 0x0D1866 (no capture reaches it yet, not counted) */
    }
    for (int i = 0; i < 6; i++) r->d[i] = sv[i];         /* 0x0D179E */
    for (int i = 0; i < 5; i++) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                                   /* 0x0D17A2 rts */
    return 0;
}

/* ROM 0x0B9486: common boss tick: update player target, HP bar, color flash, and hit flag. */
static int h_0B9486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int16_t flash;

    push_long(m, r, 0x000B948Cu);                        /* 0x0B9486 jsr 0x0B08D0 */
    h_0B08D0(m, r);
    push_long(m, r, 0x000B9492u);                        /* 0x0B948C jsr 0x0D1788 */
    if (h_0D1788(m, r) < 0)
        return -1;
    flash = (int16_t)rd16(m, a6 + 0x66u);                /* 0x0B9492 */
    if (flash == 0) {
        wr8(m, a6 + 0x0Eu, rd8(m, a5 + 0x6E3Bu));        /* 0x0B94A6 */
    } else if (flash > 0) {                              /* 0x0B9498 bmi */
        wr8(m, a6 + 0x0Eu, 0xB2u);                       /* 0x0B949A */
        wr16(m, a6 + 0x66u, (uint16_t)(flash - 1));      /* 0x0B94A0 */
    }
    if ((rd8(m, a6 + 3u) & 0x10u) != 0u) {               /* 0x0B94AC bclr #4,$3(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u));
        return -1; /* 0x0B94B6 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                       /* 0x0B94B4 rts */
    return 0;
}

/* ROM 0x0B8EC8: select boss animation and compute velocity (+0x68/+0x6C) via 0x0BDD3E. */
static int h_0B8EC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd8(m, a5 + 0x6E38u) & 3u); /* 0x0B8EC8-0x0B8ECC */
    uint16_t d1 = (uint16_t)((rd8(m, a5 + 0x6E39u) & 7u) << 2); /* 0x0B8ED0-0x0B8ED8 */
    uint32_t anim = rd32(m, 0x000B8E48u + (uint32_t)(int32_t)(int16_t)(d0 + d1) * 4u); /* 0x0B8EDC */
    uint8_t ang;
    uint16_t spd;

    r->d[0] = anim;
    wr32(m, a6 + 0x26u, anim);                           /* 0x0B8EE2 */
    wr32(m, a6 + 0x2Au, anim);                           /* 0x0B8EE6 */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0B8EEA */
    ang = rd8(m, a5 + 0x6E3Au);                          /* 0x0B8EEE */
    r->d[0] = set_word(r->d[0], ang);                    /* 0x0B8EF2 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u));   /* 0x0B8EF6 */
    if (ang < 0x40u || ang >= 0xC0u)                     /* 0x0B8EFC-0x0B8F06 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0B8F08 */
    d1 = (uint16_t)(rd8(m, a5 + 0x6E39u) & 7u);          /* 0x0B8F0E-0x0B8F12 */
    spd = rd16(m, 0x000B8F42u + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0B8F16 */
    r->d[1] = set_word(r->d[1], spd);
    push_word(m, r, ang);                                /* 0x0B8F1C */
    push_word(m, r, spd);                                /* 0x0B8F1E */
    push_long(m, r, 0u);                                 /* 0x0B8F20 */
    push_long(m, r, 0u);                                 /* 0x0B8F26 */
    push_long(m, r, 0x000B8F32u);                        /* 0x0B8F2C jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));          /* 0x0B8F32 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));               /* 0x0B8F38 */
    r->a[7] += 16u;                                      /* 0x0B8F3C-0x0B8F40 */
    return 0;
}

/* ROM 0x0B8E2C: common boss tick or dash-interrupt check on bit 3 of A5+0x6E3D. */
static int h_0B8E2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t fl = rd8(m, a5 + 0x6E3Du);

    wr8(m, a5 + 0x6E3Du, (uint8_t)(fl & ~8u));           /* 0x0B8E2C */
    if ((fl & 8u) != 0u)                                 /* 0x0B8E32 */
        return -1; /* 0x0B8E3C (no capture reaches it yet, not counted) */
    push_long(m, r, 0x000B8E3Au);                        /* 0x0B8E36 bsr.w 0x0B9486 */
    if (h_0B9486(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0B8E3A rts */
    return 0;
}

/* ROM 0x0B905C: trigger boss ground-slam prep (entered from 0x0B8F90). */
static int h_0B905C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr32(m, a5 + 0x6E24u, 0x000B9068u);                  /* 0x0B905C */
    wr32(m, a6 + 0x26u, 0x000B8A18u);                    /* 0x0B920C */
    wr32(m, a6 + 0x2Au, 0x000B8A18u);                    /* 0x0B9214 */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0B921C */
    wr8(m, a5 + 0x6E3Cu, rd8(m, a5 + 0x6E3Bu));          /* 0x0B9220 */
    wr32(m, r->a[4], 0x000B922Cu);                       /* 0x0B9226 */
    push_long(m, r, 0x000B9230u);                        /* 0x0B922C bsr.w 0x0B9486 */
    if (h_0B9486(m, r) < 0)
        return -1;
    if ((rd8(m, a6 + 2u) & 0x80u) != 0u) {               /* 0x0B9230-0x0B9236 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u));
        return -1; /* 0x0B923A (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                       /* 0x0B9238 rts */
    return 0;
}

/* ROM 0x0B9028: boss vertical rise state (entered from 0x0B9018 fall-through). */
static int h_0B9028(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a1;
    uint16_t dy;

    if ((rd8(m, a6 + 2u) & 1u) != 0u)                    /* 0x0B9028 */
        return -1; /* 0x0B8DEE (no capture reaches it yet, not counted) */
    a1 = rd32(m, a5 + 0x6CFCu);                          /* 0x0B9032 */
    r->a[1] = a1;
    if (a1 == 0xFFFFFFFFu)                               /* 0x0B9036-0x0B903C */
        return -1; /* 0x0B8DEE (no capture reaches it yet, not counted) */
    dy = (uint16_t)(rd16(m, a1 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0B9040-0x0B9044 */
    r->d[0] = set_word(r->d[0], dy);
    if (dy < 8u)                                         /* 0x0B9048-0x0B904C */
        return -1; /* 0x0B8DEE (no capture reaches it yet, not counted) */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - 0x8000u);  /* 0x0B9050 */
    return h_0B8E2C(m, r);                               /* 0x0B9058 */
}

/* ROM 0x0B9074: boss dash-prep state (entered from 0x0B9004). */
static int h_0B9074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0, a1;
    uint8_t cnt;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u)); /* 0x0B9074 */
    a0 = rd32(m, a5 + 0x6CFCu);                          /* 0x0B907A */
    r->a[0] = a0;
    if (a0 != 0xFFFFFFFFu) {                             /* 0x0B907E-0x0B9084 */
        uint16_t x_t;

        a1 = r->a[1];
        push_long(m, r, rd32(m, a1 + 6u));               /* 0x0B9086 */
        push_long(m, r, rd32(m, a1 + 0x0Au));            /* 0x0B908A */
        push_long(m, r, rd32(m, a6 + 6u));               /* 0x0B908E */
        push_long(m, r, rd32(m, a6 + 0x0Au));            /* 0x0B9092 */
        push_word(m, r, 0u);                             /* 0x0B9096 */
        push_long(m, r, 0u);                             /* 0x0B909A */
        push_long(m, r, 0x000B90A6u);                    /* 0x0B90A0 jsr 0x0BDC16 */
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x0B90A6 */
        r->a[7] += 0x16u;                                /* 0x0B90AA */
        r->d[0] >>= 8;                                   /* 0x0B90AE lsr.l #8,d0 */
        wr8(m, a6 + 0x64u, 0x18u);                       /* 0x0B90B0 */
        wr8(m, a6 + 0x65u, (uint8_t)r->d[0]);            /* 0x0B90B6 */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6D3Cu) & 0x1Fu); /* 0x0B90BA-0x0B90BE */
        wr16(m, a5 + 0x6E30u, rd16(m, 0x000B91CCu + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x0B90C2 */
        x_t = rd16(m, a0 + 6u);                          /* 0x0B90CA */
        r->d[0] = set_word(r->d[0], x_t);
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0B90CE */
        if ((int16_t)x_t > (int16_t)rd16(m, a6 + 6u))    /* 0x0B90D4-0x0B90D8 */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0B90DA */
    }
    wr32(m, a6 + 0x26u, 0x000B8960u);                    /* 0x0B90E0 */
    wr32(m, a6 + 0x2Au, 0x000B8960u);                    /* 0x0B90E8 */
    wr16(m, a6 + 0x2Eu, 0u);                             /* 0x0B90F0 */
    wr32(m, r->a[4], 0x000B90FAu);                       /* 0x0B90F4 */
    push_long(m, r, 0x000B90FEu);                        /* 0x0B90FA bsr.w 0x0B9486 */
    if (h_0B9486(m, r) < 0)
        return -1;
    cnt = rd8(m, a6 + 0x64u);
    wr8(m, a6 + 0x64u, (uint8_t)(cnt - 1u));             /* 0x0B90FE */
    if (cnt == 0u)                                       /* 0x0B9102 bcs */
        return -1; /* 0x0B9106 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                       /* 0x0B9104 rts */
    return 0;
}

int Bb_0B8F62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a1;
    uint16_t d0, d1;

    a1 = rd32(m, a5 + 0x6CFCu);                          /* 0x0B8F62 */
    r->a[1] = a1;
    if (a1 != 0xFFFFFFFFu) {                             /* 0x0B8F66-0x0B8F6C */
        int16_t py = (int16_t)rd16(m, a1 + 0x0Au);       /* 0x0B8F6E */

        r->d[0] = set_word(r->d[0], (uint16_t)py);
        if (py < 0xE0) {                                 /* 0x0B8F72-0x0B8F76 */
            py = (int16_t)(py - 8);                      /* 0x0B8F78 */
            r->d[0] = set_word(r->d[0], (uint16_t)py);
            if (py > (int16_t)rd16(m, a6 + 0x0Au)) {     /* 0x0B8F7A-0x0B8F7E */
                uint16_t dx = (uint16_t)(rd16(m, a1 + 6u) - rd16(m, a6 + 6u)); /* 0x0B8F80-0x0B8F84 */

                if (rd16(m, a1 + 6u) < rd16(m, a6 + 6u)) /* 0x0B8F88 */
                    dx = (uint16_t)-dx;                  /* 0x0B8F8A */
                r->d[0] = set_word(r->d[0], dx);
                if (dx < 0x30u)                          /* 0x0B8F8C-0x0B8F90 */
                    return h_0B905C(m, r);               /* 0x0B8F90 */
            }
        }
    }
    if ((rd8(m, a6 + 1u) & 2u) != 0u) {                  /* 0x0B8F94 */
        wr8(m, a5 + 0x6E3Au, (uint8_t)(rd8(m, a5 + 0x6E3Au) + 0x80u)); /* 0x0B8F9C */
        push_long(m, r, 0x000B8FA6u);                    /* 0x0B8FA2 bsr.w 0x0B8EC8 */
        if (h_0B8EC8(m, r) < 0)
            return -1;
    }
    r->d[0] = rd32(m, a6 + 0x68u);                       /* 0x0B8FA6 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]);        /* 0x0B8FAA */
    d0 = (uint16_t)(rd16(m, a6 + 0x64u) + 1u);           /* 0x0B8FAE */
    wr16(m, a6 + 0x64u, d0);
    r->d[0] = set_word(r->d[0], d0);                     /* 0x0B8FB2 */
    d1 = rd16(m, 0x000B9006u + (uint32_t)(rd8(m, a5 + 0x6E39u) & 7u) * 2u); /* 0x0B8FB6-0x0B8FBE */
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)d0 < (int16_t)d1)                       /* 0x0B8FC4-0x0B8FC6 */
        return h_0B8E2C(m, r);
    a1 = rd32(m, a5 + 0x6CFCu);                          /* 0x0B8FCA */
    r->a[1] = a1;
    if (a1 != 0xFFFFFFFFu && (rd8(m, a1 + 1u) & 0x80u) == 0u) { /* 0x0B8FCE-0x0B8FDC */
        uint16_t py = rd16(m, a1 + 0x0Au);               /* 0x0B8FDE */
        int16_t bx;

        r->d[0] = set_word(r->d[0], py);
        if ((int16_t)py <= (int16_t)rd16(m, a6 + 0x0Au)) { /* 0x0B8FE2-0x0B8FE6 */
            bx = (int16_t)rd16(m, a6 + 6u);
            if (bx <= 0x50 || bx >= 0xF0) {              /* 0x0B8FE8-0x0B8FF8 */
                wr8(m, a5 + 0x6E38u, 1u);                /* 0x0B9018 */
                push_long(m, r, 0x000B9022u);            /* 0x0B901E bsr.w 0x0B8EC8 */
                if (h_0B8EC8(m, r) < 0)
                    return -1;
                wr32(m, r->a[4], 0x000B9028u);           /* 0x0B9022 */
                return h_0B9028(m, r);
            }
        }
    }
    wr32(m, a5 + 0x6E24u, 0x000B8DEEu);                  /* 0x0B8FFC */
    return h_0B9074(m, r);                               /* 0x0B9004 */
}
