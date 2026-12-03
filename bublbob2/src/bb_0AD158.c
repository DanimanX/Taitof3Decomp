/* ROM 0x0AD158: item state 0x10: count down +0x26; on underflow set palette
 * 0x443F84 = 0x00FF88FF, dispatch effect 0x0B via 0x042694 (0x0B162C), turn
 * live enemies into item 0xB3 via 0x01B984, and spawn 8 sparkles (0x115) via
 * 0x0AFC24 with velocities from 0x0AD1E8/0x0AD1F8; step animation via 0x0431AE
 * and clear (A4) when bit 7 of +2 is set. */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate and clear an effect in A5-0x60B8 (returns slot in A3, carry on failure). */
static uint32_t h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], slot;

    push_long(m, r, a5 - 0x60B8u);                       /* 0x0B035C */
    push_word(m, r, 0x0040u);                            /* 0x0B0360 */
    push_word(m, r, 0x002Bu);                            /* 0x0B0364 */
    push_long(m, r, 0u);                                 /* 0x0B0368 */
    push_long(m, r, 0x000B0374u);                        /* 0x0B036E jsr 0x0174FE */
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

/* ROM 0x0B162C: initialize effect group 0x0B. */
static void h_0B162C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t effect;

    r->a[7] = sp - 16u;                                  /* 0x0B162C movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a3);
    r->a[0] = rd32(m, r->a[7] + 0x22u);                  /* 0x0B1630 */
    push_long(m, r, 0x000B163Au);                        /* 0x0B1634 jsr 0x0B035C */
    effect = h_0B035C(m, r);
    if ((r->sr & 1u) == 0u) {                            /* 0x0B163A bcs */
        wr8(m, effect + 2u, (uint8_t)(rd8(m, effect + 2u) | 0x40u)); /* 0x0B163C */
        wr16(m, effect + 0x26u, 0u);                     /* 0x0B1642 */
        wr16(m, effect + 0x18u, 0u);                     /* 0x0B1646 */
        wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0B164C */
        wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0B1652 */
        wr8(m, effect + 0x22u, 0u);                      /* 0x0B1658 */
        wr8(m, effect, (uint8_t)(rd8(m, effect) & ~4u)); /* 0x0B165C */
        wr8(m, effect + 0x2Cu, 0x1Du);                   /* 0x0B1660 */
    }
    r->d[0] = sv_d0; r->d[1] = sv_d1;                    /* 0x0B1666 movem.l (a7)+ */
    r->a[0] = sv_a0; r->a[3] = sv_a3;
    r->a[7] = sp + 4u;                                   /* 0x0B166A rts */
}

/* ROM 0x042694: dispatch effect descriptor 0x0B with 0 extra words. */
static int h_042694_0B(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t cmd = rd16(m, sp + 4u);
    uint32_t desc = 0x000426DEu + (uint32_t)((int32_t)(int16_t)cmd * 8);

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
    if (rd32(m, r->a[0]) != 0x000B162Cu)
        return -1;
    h_0B162C(m, r);
    for (int i = 0; i < 5; i++)
        r->d[i] = saved.d[i];
    for (int i = 0; i < 3; i++)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                   /* 0x0426DC rts */
    return 0;
}

int Bb_0AD158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));             /* 0x0AD158 subq.w #1,$26(a4) */
    if (t == 0u) {                                       /* 0x0AD15C bcc */
        uint16_t d1;
        int i;

        wr32(m, 0x00443F84u, 0x00FF88FFu);               /* 0x0AD15E */
        push_word(m, r, 0u);                             /* 0x0AD168 */
        push_long(m, r, 0u);                             /* 0x0AD16C */
        push_long(m, r, 0u);                             /* 0x0AD172 */
        push_long(m, r, a4);                             /* 0x0AD178 */
        push_word(m, r, 0x000Bu);                        /* 0x0AD17A */
        push_long(m, r, 0x000AD184u);                    /* 0x0AD17E jsr 0x042694 */
        if (h_042694_0B(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                                /* 0x0AD184 */
        push_word(m, r, 0x00B3u);                        /* 0x0AD188 */
        push_long(m, r, 0x000AD192u);                    /* 0x0AD18C jsr 0x01B984 */
        if (Bb_01B984(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0AD192 */
        d1 = (uint16_t)(rd16(m, a4 + 0x0Au) + 0x18u);    /* 0x0AD19A..0x0AD19E */
        r->d[1] = set_word(r->d[1], d1);
        for (i = 7; i >= 0; i--) {                       /* 0x0AD196..0x0AD1CC */
            r->d[0] = set_word(r->d[0], (uint16_t)i);
            push_word(m, r, 0x0115u);                    /* 0x0AD1A2 */
            push_word(m, r, rd16(m, a4 + 6u));           /* 0x0AD1A6 */
            push_word(m, r, d1);                         /* 0x0AD1AA */
            push_long(m, r, 0x000AD1B2u);                /* 0x0AD1AC jsr 0x0AFC24 */
            if (Bb_0AFC24(m, r) < 0)
                return -1;
            r->a[7] += 6u;                               /* 0x0AD1B2 */
            if ((r->sr & 1u) == 0u) {                    /* 0x0AD1B6 bcs */
                uint32_t a3 = r->a[3];

                wr16(m, a3 + 0x2Cu, rd16(m, 0x000AD1E8u + (uint32_t)i * 2u)); /* 0x0AD1B8 */
                wr16(m, a3 + 0x28u, rd16(m, 0x000AD1F8u + (uint32_t)i * 2u)); /* 0x0AD1C0 */
                wr16(m, a3 + 0x2Eu, 0u);                 /* 0x0AD1C8 */
            }
        }
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    }
    push_long(m, r, a4);                                 /* 0x0AD1D0 pea (a4) */
    push_long(m, r, 0x000AD1D8u);                        /* 0x0AD1D2 jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0AD1D8 */
    if (rd8(m, a4 + 2u) & 0x80u)                         /* 0x0AD1DC */
        wr32(m, a4, 0u);                                 /* 0x0AD1E4 */
    r->a[7] += 4u;                                       /* 0x0AD1E6 rts */
    return 0;
}
