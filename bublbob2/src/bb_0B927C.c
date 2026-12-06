/* ROM 0x0B927C: boss aerial barrage state: bail to A5+0x6E24 if a live player is not targeted, fire projectile group 0x49 every 64 ticks via 0x042694 (0x0B9B54), and step 0x0B9486 until +0x64 underflows. */
/* Stack fidelity: 0x0D1788 helper (jsr return 0x0D179C, handler D0/A0/A1), the
 * 0x0174FE movem save in 0x0B035C (d0-d2/a0 at a7-16..-4) and 0x0BDC16's
 * d0-d4/a0-a2 save at a7-32..-4. */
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
    d4 = rd8(m, a5 + 0x6F1Au);                           /* 0x0D17B0-0x0D17B6 */
    state = rd8(m, a5 + 0x6F0Eu);                        /* 0x0D1792 */
    push_long(m, r, 0x000D179Cu);                        /* 0x0D1796 */
    if (state == 0u) {                                   /* 0x0D17D4 */
        uint8_t cnt = rd8(m, a5 + 0x6F0Fu);
        wr8(m, a5 + 0x6F0Fu, (uint8_t)(cnt - 1u));       /* 0x0D17D4 */
        if (((uint8_t)(cnt - 1u) & 0x80u) != 0u) {       /* 0x0D17D8 bpl */
            wr8(m, a5 + 0x6F0Fu, 8u);                    /* 0x0D17DC */
            d0 = rd8(m, a5 + 0x6F16u);                   /* 0x0D17E4 */
            if (d4 != 0u)                                /* 0x0D17E8 */
                d0 = (d4 >= 16u) ? 0u : (uint16_t)(d0 << d4); /* 0x0D17EC */
            r->d[0] = d0;                                /* moveq #0,d0 ; move.b */
            if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D17EE-0x0D17F2 */
                if (rd8(m, a5 + 0x6F14u) == 0u)          /* 0x0D17F4 */
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u); /* 0x0D17FA */
                wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1802 */
            } else {
                uint32_t dest = rd32(m, a5 + 0x6F10u);
                uint32_t src = (rd8(m, a5 + 0x6F14u) == 0u) ? 0x00084C22u : 0x00084C1Eu; /* 0x0D1808-0x0D183A */
                r->a[0] = dest;                          /* 0x0D180E/0x0D1836 movea.l (a5),a0 */
                r->a[1] = src;                           /* 0x0D1812/0x0D183A movea.l #src,a1 */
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

/* ROM 0x0B035C: allocate and clear an effect in A5-0x60B8 (returns slot in A3, carry on failure). */
static uint32_t h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], slot;

    push_long(m, r, a5 - 0x60B8u);                       /* 0x0B035C */
    push_word(m, r, 0x0040u);                            /* 0x0B0360 */
    push_word(m, r, 0x002Bu);                            /* 0x0B0364 */
    push_long(m, r, 0u);                                 /* 0x0B0368 */
    push_long(m, r, 0x000B0374u);                        /* 0x0B036E jsr 0x0174FE */
    wr32(m, r->a[7] - 16u, r->d[0]);                     /* 0x0174FE movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    Bb_0174FE(m, r);
    slot = rd32(m, r->a[7]);                             /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                                      /* 0x0B0376 */
    if (slot == 0u) {                                    /* 0x0B037A */
        r->sr |= 1u;                                     /* 0x0B0382 */
    } else {
        wr32(m, slot, 0u);                               /* 0x0B0388 */
        wr8(m, slot, 0x8Cu);                             /* 0x0B038A */
        wr16(m, slot + 4u, 0u);                          /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                          /* 0x0B0392 */
        wr32(m, slot + 0x0Au, 0u);                       /* 0x0B0396 */
        wr8(m, slot + 0x0Eu, 0u);                        /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);                       /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);                  /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);                        /* 0x0B03A8 */
        r->sr &= (uint16_t)~1u;                          /* 0x0B03AC */
    }
    r->a[7] += 4u;                                       /* 0x0B0386/0x0B03B0 rts */
    return slot;
}

/* ROM 0x0B9C52: play shot SFX 0x56 (if allowed) and spawn sparkle item 0x134 above effect A3. */
static int h_0B9C52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3 = r->a[3];
    uint16_t d1 = (uint16_t)r->d[1];

    if (rd8(m, a5 - 0x7E62u) != 0u ||
        rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0B9C52-0x0B9C64 */
        wr16(m, a5 - 0x32B4u, 0x0056u);                  /* 0x0B9C74 */
        push_word(m, r, 0x0056u);                        /* 0x0B9C7A */
        push_long(m, r, 0x000B9C84u);                    /* 0x0B9C7E jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0B9C84 */
    }
    r->a[0] = a3;                                        /* 0x0B9C86 */
    push_word(m, r, 0x0134u);                            /* 0x0B9C88 */
    push_word(m, r, rd16(m, a3 + 6u));                   /* 0x0B9C8C */
    push_word(m, r, d1);                                 /* 0x0B9C90 */
    push_long(m, r, 0x000B9C98u);                        /* 0x0B9C92 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x0B9C98 */
    if ((r->sr & 1u) == 0u) {                            /* 0x0B9C9C bcs */
        uint32_t na3 = r->a[3];
        wr16(m, na3 + 0x2Cu, 0u);                        /* 0x0B9C9E */
        wr16(m, na3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 1u)); /* 0x0B9CA2-0x0B9CA8 */
    }
    r->a[7] += 4u;                                       /* 0x0B9CAC rts */
    return 0;
}

/* ROM 0x0B9B54: initialize 4 aimed boss projectiles (group 0x49). */
static int h_0B9B54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d7 = r->d[7];
    uint32_t sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t a1;

    r->a[7] = sp - 20u;                                  /* 0x0B9B54 movem.l d0-d1/d7/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d7);
    wr32(m, r->a[7] + 12u, sv_a0);
    wr32(m, r->a[7] + 16u, sv_a3);
    r->a[0] = rd32(m, r->a[7] + 0x26u);                  /* 0x0B9B58 */
    a1 = rd32(m, a5 + 0x6CFCu);                          /* 0x0B9B5C */
    r->a[1] = a1;
    if (a1 != 0xFFFFFFFFu) {                             /* 0x0B9B60-0x0B9B66 */
        uint16_t ang, spd;
        uint32_t vy;

        push_long(m, r, rd32(m, a1 + 6u));               /* 0x0B9B6A */
        push_long(m, r, rd32(m, a1 + 0x0Au));            /* 0x0B9B6E */
        push_long(m, r, rd32(m, a6 + 6u));               /* 0x0B9B72 */
        push_long(m, r, rd32(m, a6 + 0x0Au));            /* 0x0B9B76 */
        push_word(m, r, 0u);                             /* 0x0B9B7A */
        push_long(m, r, 0u);                             /* 0x0B9B7E */
        push_long(m, r, 0x000B9B8Au);                    /* 0x0B9B84 jsr 0x0BDC16 */
        wr32(m, r->a[7] - 32u, r->d[0]);                 /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
        wr32(m, r->a[7] - 28u, r->d[1]);
        wr32(m, r->a[7] - 24u, r->d[2]);
        wr32(m, r->a[7] - 20u, r->d[3]);
        wr32(m, r->a[7] - 16u, r->d[4]);
        wr32(m, r->a[7] - 12u, r->a[0]);
        wr32(m, r->a[7] - 8u, r->a[1]);
        wr32(m, r->a[7] - 4u, r->a[2]);
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0B9B8A-0x0B9B94 */
        r->a[7] += 0x16u;                                /* 0x0B9B8E */
        spd = rd16(m, 0x000B9CC6u + (uint32_t)(ang >> 3) * 2u); /* 0x0B9B98-0x0B9B9C */
        r->d[0] = ang;
        r->d[1] = set_word(r->d[1], spd);
        push_word(m, r, ang);                            /* 0x0B9BA2 */
        push_word(m, r, spd);                            /* 0x0B9BA4 */
        push_long(m, r, 0u);                             /* 0x0B9BA6 */
        push_long(m, r, 0u);                             /* 0x0B9BAC */
        push_long(m, r, 0x000B9BB8u);                    /* 0x0B9BB2 jsr 0x0BDD3E */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, a5 + 0x6E28u, rd32(m, r->a[7] + 4u));    /* 0x0B9BB8 */
        vy = rd32(m, r->a[7]);                           /* 0x0B9BBE */
        r->a[7] += 12u;                                  /* 0x0B9BC0 */
        if (ang >= 0x80u)                                /* 0x0B9BC4-0x0B9BC8 */
            vy = 0u;                                     /* 0x0B9BCA */
        r->d[2] = vy;
        wr32(m, a5 + 0x6E2Cu, vy);                       /* 0x0B9BCC */
        for (int i = 3; i >= 0; i--) {                   /* 0x0B9BD0, 0x0B9C48 */
            r->d[7] = set_word(r->d[7], (uint16_t)i);
            push_long(m, r, 0x000B9BDAu);                /* 0x0B9BD4 jsr 0x0B035C */
            uint32_t slot = h_0B035C(m, r);
            if ((r->sr & 1u) == 0u) {                    /* 0x0B9BDA bcs */
                wr8(m, slot + 2u, (uint8_t)(rd8(m, slot + 2u) | 0x40u)); /* 0x0B9BDE */
                wr8(m, slot + 3u, (uint8_t)(rd8(m, slot + 3u) | 0x40u)); /* 0x0B9BE4 */
                wr16(m, slot + 4u, rd16(m, 0x000B9CBEu + (uint32_t)i * 2u)); /* 0x0B9BEA */
                wr8(m, slot + 0x27u, rd8(m, 0x000B9B4Eu + (uint32_t)i)); /* 0x0B9BF2 */
                wr8(m, slot + 0x26u, 0u);                /* 0x0B9BFA */
                wr16(m, slot + 0x18u, 0x6C6Cu);          /* 0x0B9C00 */
                wr16(m, slot + 0x16u, 0u);               /* 0x0B9C06 */
                wr32(m, slot + 0x34u, rd32(m, r->a[7] + 0x22u)); /* 0x0B9C0A */
                wr8(m, slot + 0x14u, rd8(m, r->a[7] + 0x19u)); /* 0x0B9C10 */
                wr8(m, slot + 0x22u, 7u);                /* 0x0B9C16 */
                wr8(m, slot + 0x0Eu, 0u);                /* 0x0B9C1C */
                wr32(m, slot + 6u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0B9C20 */
                wr32(m, slot + 0x0Au, rd32(m, r->a[7] + 0x1Au)); /* 0x0B9C26 */
                wr16(m, slot + 0x0Au, (uint16_t)(rd16(m, slot + 0x0Au) - 8u)); /* 0x0B9C2C */
                wr32(m, slot + 0x2Cu, rd32(m, a5 + 0x6E28u)); /* 0x0B9C30 */
                wr32(m, slot + 0x28u, rd32(m, a5 + 0x6E2Cu)); /* 0x0B9C36 */
                r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[7] + 0x1Au) - 0x10u)); /* 0x0B9C3C-0x0B9C40 */
                push_long(m, r, 0x000B9C48u);            /* 0x0B9C44 bsr.w 0x0B9C52 */
                if (h_0B9C52(m, r) < 0)
                    return -1;
            }
        }
    }
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[7] = sv_d7;   /* 0x0B9C4C */
    r->a[0] = sv_a0; r->a[3] = sv_a3;
    r->a[7] = sp + 4u;                                   /* 0x0B9C50 rts */
    return 0;
}

/* ROM 0x042694: dispatch projectile group 0x49 with 0 extra words. */
static int h_042694_49(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t cmd = rd16(m, sp + 4u);
    uint32_t desc = 0x000426DEu + (uint32_t)(int32_t)(int16_t)cmd * 8u;
    uint32_t sv[9];

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2]; sv[3] = r->d[3]; sv[4] = r->d[4];
    sv[5] = r->a[0]; sv[6] = r->a[1]; sv[7] = r->a[2]; sv[8] = r->a[6];
    push_movem(m, r, 0x471Fu);                           /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                          /* 0x042698 */
    r->d[0] = set_word(r->d[0], cmd);                    /* 0x04269C */
    r->a[1] = rd32(m, desc);                             /* 0x0426A4 */
    r->a[0] = desc + 4u;
    r->d[1] = rd32(m, sp + 14u);                         /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                         /* 0x0426AA */
    r->a[2] = sp + 20u;                                  /* 0x0426AE */
    r->d[4] = set_word(r->d[4], 18u);                    /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);                /* 0x0426B8 */
    push_long(m, r, r->a[6]);                            /* 0x0426C8 */
    push_long(m, r, r->a[1]);                            /* 0x0426CA */
    push_long(m, r, r->d[1]);                            /* 0x0426CC */
    push_long(m, r, r->d[2]);                            /* 0x0426CE */
    push_word(m, r, cmd);                                /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                        /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000B9B54u || rd16(m, sp + 18u) != 0u)
        return -1;
    if (h_0B9B54(m, r) < 0)
        return -1;
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3]; r->d[4] = sv[4];
    r->a[0] = sv[5]; r->a[1] = sv[6]; r->a[2] = sv[7]; r->a[6] = sv[8];
    r->a[7] = sp + 4u;                                   /* 0x0426DC rts */
    return 0;
}

int Bb_0B927C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t;

    for (int i = 1; i >= 0; i--) {                       /* 0x0B927C, 0x0B9292 */
        r->d[0] = set_word(r->d[0], (uint16_t)i);
        if (rd8(m, a5 - 0x3280u + (uint32_t)i) == 2u &&  /* 0x0B9280-0x0B9288 */
            (rd8(m, a5 + 0x6D08u) & (1u << i)) == 0u) {  /* 0x0B928A-0x0B928E */
            wr32(m, r->a[4], rd32(m, a5 + 0x6E24u));     /* 0x0B92C8 */
            r->a[7] += 4u;                               /* 0x0B92CC rts */
            return 0;
        }
    }
    t = rd16(m, a6 + 0x64u);                             /* 0x0B9296 */
    r->d[0] = set_word(r->d[0], (uint16_t)(t & 0x3Fu));  /* 0x0B929A */
    if ((t & 0x3Fu) == 0u) {                             /* 0x0B929E */
        push_word(m, r, 0u);                             /* 0x0B92A0 */
        push_long(m, r, rd32(m, a6 + 6u));               /* 0x0B92A4 */
        push_long(m, r, rd32(m, a6 + 0x0Au));            /* 0x0B92A8 */
        push_long(m, r, a6);                             /* 0x0B92AC */
        push_word(m, r, 0x0049u);                        /* 0x0B92AE */
        push_long(m, r, 0x000B92B8u);                    /* 0x0B92B2 jsr 0x042694 */
        if (h_042694_49(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                                /* 0x0B92B8 */
    }
    t = rd16(m, a6 + 0x64u);
    wr16(m, a6 + 0x64u, (uint16_t)(t - 1u));             /* 0x0B92BC */
    if (t == 0u) {                                       /* 0x0B92C0 bcs */
        wr32(m, r->a[4], rd32(m, a5 + 0x6E24u));         /* 0x0B92C8 */
        r->a[7] += 4u;                                   /* 0x0B92CC rts */
        return 0;
    }
    push_long(m, r, 0x000B92C6u);                        /* 0x0B92C2 bsr.w 0x0B9486 */
    if (h_0B9486(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0B92C6 rts */
    return 0;
}
