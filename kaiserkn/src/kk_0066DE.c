/* ROM 0x0066DE: advance a fighter's animation script (A4) one step and run one frame of it: velocity, screen limits,
 * sprites, shadow and hit boxes, then the frame wait. Frozen frames ($1A or $64 of A2, or every other frame while
 * $13A9 bit 0 is set) redraw without advancing. A script entry is time, tile, attribute, flags, two box pointers
 * (0x1A bytes when it carries an attack box, else 0x10); a negative time is a command: -1 end ($5E = -1), -2 jump to
 * the long that follows, less = go back one entry and hold it.
 *
 * It yields inside itself. A caller that sets r->pc = 0x0066DE (or resumes at 0x00690A) gets r->pc = 0x000A86 back at
 * the yield, else the return address; other callers get -1 at the yield. */
#include "kk_auto.h"

/* A new script entry whose attack box restarts the hit identity: clear $54(A2). */
static void new_entry(const f3mem_t *m, const f3regs_t *r)
{
    if (rd8(m, r->a[4] + 0x10u) & 4u)
        wr16(m, r->a[2] + 0x54u, 0u);
}

/* Clamp to the screen (0x007A12); true when it moved the fighter (Z clear). */
static int clamp_x(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xFCu);
    r->d[1] = 0x00120000u;
    push_long(m, r, ret);
    if (Kk_007A12(m, r) < 0)
        return -1;
    return !(r->sr & 4u);
}

int Kk_0066DE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2], a5 = r->a[5];
    const int task = r->pc == 0x0066DEu || r->pc == 0x00690Au;
    uint32_t opp;
    uint16_t w;
    int moved;

    if (r->pc == 0x00690Au)
        goto L_690A;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u) + 1u);      /* 0x0066DE..0x0066E2 */
L_66E4:
    wr16(m, a2 + 0x62u, (uint16_t)r->d[0]);                     /* 0x0066E4 */
L_66E8:
    w = rd16(m, r->a[4]);                                       /* 0x0066E8 */
    r->d[1] = set_word(r->d[1], w);
    if (w & 0x8000u) {                                          /* 0x0066EA */
        w = (uint16_t)-w;                                       /* 0x0066EC */
        r->d[1] = set_word(r->d[1], w);
        if (w == 2u) {                                          /* 0x0066EE..0x0066F2 */
            r->d[0] = 0u;                                       /* 0x006700 */
            r->a[4] = rd32(m, r->a[4] + 2u);                    /* 0x006702 */
            new_entry(m, r);                                    /* 0x006706..0x006712 */
            goto L_66E4;
        }
        if ((int16_t)w > 2) {                                   /* 0x0066F4 */
            r->d[0] = set_word(r->d[0], 0x1F4u);                /* 0x006714 */
            r->d[2] = rd32(m, r->a[4] - 4u);                    /* 0x006718 */
            if (r->d[2] != 0u) {                                /* 0x00671C */
                r->a[4] -= 0x1Au;                               /* 0x00671E */
                new_entry(m, r);                                /* 0x006722..0x00672E */
            } else {
                r->a[4] -= 0x10u;                               /* 0x006730 */
                new_entry(m, r);                                /* 0x006734..0x006740 */
            }
            goto L_66E4;
        }
        wr16(m, a2 + 0x5Eu, 0xFFFFu);                           /* 0x0066F6..0x0066FC */
        goto L_69D0;
    }

    if ((int16_t)r->d[0] > (int16_t)w) {                        /* 0x006742..0x006744 */
        r->d[2] = rd32(m, r->a[4] + 0xCu);                      /* 0x006746 */
        if (r->d[2] != 0u) {                                    /* 0x00674A */
            r->a[4] += 0x1Au;                                   /* 0x00674C */
            if (!(rd16(m, r->a[4]) & 0x8000u))                  /* 0x006750..0x006752 */
                new_entry(m, r);                                /* 0x006754..0x006760 */
        } else {
            r->a[4] += 0x10u;                                   /* 0x006762 */
            if (!(rd16(m, r->a[4]) & 0x8000u)) {                /* 0x006766..0x006768 */
                r->d[2] = rd32(m, r->a[4] + 0xCu);              /* 0x00676C */
                if (r->d[2] != 0u)                              /* 0x006770 */
                    new_entry(m, r);                            /* 0x006774..0x006782 */
            }
        }
        goto L_66E8;
    }

    wr8(m, a2, rd8(m, r->a[4] + 7u));                           /* 0x006786 */
    if (rd16(m, a2 + 0x64u) == 0u) {                            /* 0x00678C..0x006790 */
        r->d[2] = rd32(m, a2 + 0x7Cu);                          /* 0x006794: push-back speed and its friction */
        if (r->d[2] != 0u) {                                    /* 0x006798 */
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);       /* 0x00679A */
            r->d[1] = r->d[2] + rd32(m, a2 + 0x80u);            /* 0x00679E..0x0067A0 */
            r->d[2] ^= r->d[1];                                 /* 0x0067A4 */
            if (r->d[2] & 0x80000000u) {                        /* 0x0067A6: it changed sign, stop */
                r->d[1] = 0u;                                   /* 0x0067A8 */
                wr32(m, a2 + 0x80u, 0u);                        /* 0x0067AA */
            }
            wr32(m, a2 + 0x7Cu, r->d[1]);                       /* 0x0067AE */
            moved = clamp_x(m, r, 0x0067C2u);                   /* 0x0067B2..0x0067BE */
            if (moved < 0)
                return -1; /* passes on the failure of a callee */
            if (moved) {                                        /* 0x0067C2: at the edge, push the opponent instead */
                wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);   /* 0x0067C4 */
                if (!(rd8(m, a2 + 1u) & 0x10u)) {               /* 0x0067C8..0x0067CE */
                    opp = rd32(m, a2 + 0x6Cu);
                    r->d[0] = set_word(r->d[0], ((rd8(m, opp + 1u) | rd8(m, a2 + 1u)) & 3u) - 3u); /* 0x0067D0..0x0067E0 */
                    if ((uint16_t)r->d[0] != 0u)                /* 0x0067E2 */
                        wr32(m, opp + 4u, rd32(m, opp + 4u) + r->d[2]); /* 0x0067E4 */
                }
            }
        }
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + rd32(m, a2 + 0x34u)); /* 0x0067EC..0x0067F0 */
        wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + rd32(m, a2 + 0x38u)); /* 0x0067F4..0x0067F8 */
        wr32(m, a2 + 8u, rd32(m, a2 + 8u) + rd32(m, a2 + 0x3Cu)); /* 0x0067FC..0x006800 */
        if (rd32(m, a2 + 8u) & 0x80000000u)                     /* 0x006804 */
            wr32(m, a2 + 8u, 0u);                               /* 0x006806 */
    }
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + rd32(m, a2 + 0x40u)); /* 0x00680A..0x00680E */
    r->d[6] = 0u;                                               /* 0x006812: shake offset */

L_6814:
    moved = clamp_x(m, r, 0x006824u);                           /* 0x006814..0x006820 */
    if (moved < 0)
        return -1; /* passes on the failure of a callee */
    if (moved)                                                  /* 0x006824 */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);           /* 0x006826 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 2u) + rd16(m, a2 + 0x16u)); /* 0x00682A..0x00682E */
    wr16(m, a2 + 0x18u, (uint16_t)r->d[0]);                     /* 0x006832 */

    push_long(m, r, r->d[7]);                                   /* 0x006836: up to 4 attached sprites */
    r->a[3] = rd32(m, a2 + 0xAAu);                              /* 0x00683A */
    r->d[7] = 3u;                                               /* 0x00683E */
    opp = rd32(m, a2 + 0x6Cu);
    if (rd16(m, opp + 0x1Au) != 0u && (rd8(m, a5 + 0x13A9u) & 1u)) /* 0x006840..0x006850: the first one blinks */
        goto next_sprite;
    do {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));          /* 0x006852 */
        if ((uint16_t)r->d[0] != 0u) {                          /* 0x006854 */
            r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 2u) + rd16(m, a2 + 4u)); /* 0x006856..0x00685A */
            r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 4u) + rd16(m, a2 + 8u)); /* 0x00685E..0x006862 */
            r->d[4] = rd16(m, r->a[3] + 6u);                    /* 0x006866..0x006868 */
            r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 8u)); /* 0x00686C */
            push_long(m, r, 0x006874u);                         /* 0x006870 */
            if (Kk_003E34(m, r) < 0)
                return -1;
        }
next_sprite:
        r->a[3] += 0xAu;                                        /* 0x006874 */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);              /* 0x00687A */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->d[7] = rd32(m, r->a[7]);                                 /* 0x00687E */
    r->a[7] += 4u;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x18u));           /* 0x006882: the fighter itself */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u) + r->d[6]);    /* 0x006886..0x00688A */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));              /* 0x00688C */
    r->d[4] = rd16(m, a2 + 0x10u);                              /* 0x006890..0x006892 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 4u));         /* 0x00689E */
    r->d[5] = set_word(r->d[5], (rd16(m, a2 + 0x12u) | rd16(m, a2 + 0xCu)) ^ r->d[1]); /* 0x006896..0x0068A2 */
    push_long(m, r, 0x0068A8u);                                 /* 0x0068A4 */
    if (Kk_003E34(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));           /* 0x0068A8: its shadow */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0xCu));            /* 0x0068AC */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));              /* 0x0068B0 */
    push_long(m, r, 0x0068B8u);                                 /* 0x0068B4 */
    if (Kk_0075CC(m, r) < 0)
        return -1;
    if (rd8(m, a5 + 0x3C24u) == 0u && (rd8(m, a2 + 2u) & 4u)) { /* 0x0068B8..0x0068C4: and the held opponent's */
        opp = rd32(m, a2 + 0x6Cu);
        r->d[0] = set_word(r->d[0], rd16(m, opp + 0x56u));      /* 0x0068C6 */
        r->d[1] = set_word(r->d[1], rd16(m, opp + 0xCu));       /* 0x0068CE */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));       /* 0x0068D6 */
        push_long(m, r, 0x0068DEu);                             /* 0x0068DA */
        if (Kk_0075CC(m, r) < 0)
            return -1;
    }
    if (!(rd8(m, a2) & 4u)) {                                   /* 0x0068DE..0x0068E4 */
        r->a[0] = r->a[4];                                      /* 0x0068E6 */
        push_long(m, r, 0x0068EEu);                             /* 0x0068E8 */
        if (Kk_03C558(m, r) < 0)
            return -1;
    }
    if (rd8(m, a2) & 0x20u) {                                   /* 0x0068EE..0x0068F4 */
        r->a[0] = r->a[4];                                      /* 0x0068F6 */
        push_long(m, r, 0x0068FEu);                             /* 0x0068F8 */
        if (Kk_03C5DE(m, r) < 0)
            return -1;
    }
    wr8(m, a5 + 0x3C24u, 0xFFu);                                /* 0x0068FE */
    if (!task)          /* callers without r->pc = 0x0066DE do the two pushes and the yield themselves */
        return -1; /* contract: a caller that did not set r->pc does the pushes and the yield itself */
    push_word(m, r, 1u);                                        /* 0x006902 */
    push_long(m, r, 0x00690Au);                                 /* 0x006906 */
    r->pc = 0x000A86u;
    return 0;

L_690A:
    r->a[7] += 2u;                                              /* 0x00690A */
    if (rd8(m, a5 + 0x13A9u) & 1u)                              /* 0x00690C..0x006912 */
        goto L_6814;
    if (rd16(m, a2 + 0x1Au) == 0u) {                            /* 0x006916..0x00691A */
        if (rd16(m, a2 + 0x64u) == 0u)                          /* 0x00691C..0x006920 */
            goto L_69B4;
        wr16(m, a2 + 0x64u, rd16(m, a2 + 0x64u) - 1u);          /* 0x006924: hit stop */
        if (rd8(m, a2 + 1u) & 0x20u)                            /* 0x006928..0x00692E */
            goto L_6814;
        if (!(rd8(m, a2) & 1u))                                 /* 0x006932..0x006938 */
            goto L_6814;
        push_long(m, r, r->d[7]);                               /* 0x00693C: commands are still read */
        push_long(m, r, 0x006944u);                             /* 0x006940 */
        if (Kk_006A32(m, r) < 0)
            return -1;
        push_long(m, r, 0x006948u);                             /* 0x006944 */
        if (Kk_0074EE(m, r) < 0)
            return -1;
        r->d[7] = rd32(m, r->a[7]);                             /* 0x006948..0x00694C */
        r->a[7] += 4u;
        goto L_6814;
    }
    if (!(rd8(m, a2 + 3u) & 0x20u) && (rd8(m, a2) & 0x80u)) {   /* 0x006950..0x00695E: thrown through the air */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x34u));       /* 0x006960 */
        push_long(m, r, 0x00696Au);                             /* 0x006964 */
        if (Kk_048A9C(m, r) < 0)
            return -1;
        if (r->d[0] != 0u) {                                    /* 0x00696A: hit the wall (carry comes with D0 = 0xFFFF0000) */
            wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 0x20u);           /* 0x00696C */
            push_long(m, r, r->d[0]);                           /* 0x006972 */
            r->d[0] = set_word(r->d[0], 0xB4u);                 /* 0x006976 */
            push_long(m, r, 0x006980u);                         /* 0x00697A */
            if (Kk_007C16(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, r->a[7]);                         /* 0x006980 */
            r->a[7] += 4u;
            if (rd16(m, a2 + 0x64u) == 0u)                      /* 0x006984..0x006988 */
                wr16(m, a2 + 0x64u, 0xCu);                      /* 0x00698A */
        }
    }
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x64u));           /* 0x006990 */
    if ((uint16_t)r->d[0] != 0u) {                              /* 0x006994 */
        r->d[0] = set_word(r->d[0], r->d[0] - 1u);              /* 0x006996 */
        wr16(m, a2 + 0x64u, (uint16_t)r->d[0]);                 /* 0x006998 */
        if (rd8(m, a2) & 0x80u) {                               /* 0x00699C..0x0069A2 */
            r->d[6] = 0u;                                       /* 0x0069A4..0x0069A6 */
        } else {
            r->d[0] = set_word(r->d[0], r->d[0] * 2u);          /* 0x0069AA */
            r->d[6] = set_word(r->d[6], rd16(m, 0x0069EAu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0069AC..0x0069B0: hit shake */
        }
        goto L_6814;
    }

L_69B4:
    w = rd16(m, a2 + 0x86u);                                    /* 0x0069B4: the dizzy counter decays */
    if (w & 0x8000u)                                            /* 0x0069B8 */
        wr16(m, a2 + 0x86u, w + 1u);                            /* 0x0069C2 */
    else if (w != 0u)                                           /* 0x0069BA */
        wr16(m, a2 + 0x86u, w - 1u);                            /* 0x0069BC..0x0069C0 */
    if ((int16_t)rd16(m, a2 + 0xA6u) > 0)                       /* 0x0069C6..0x0069CA */
        wr16(m, a2 + 0xA6u, rd16(m, a2 + 0xA6u) - 1u);          /* 0x0069CC */
L_69D0:
    r->a[3] = rd32(m, a2 + 0xAAu);                              /* 0x0069D0: drop the attached sprites */
    if (rd8(m, a5 - 0x1E92u) == 0u)                             /* 0x0069D4..0x0069D8 */
        wr16(m, r->a[3], 0u);                                   /* 0x0069DA */
    wr16(m, r->a[3] + 0xAu, 0u);                                /* 0x0069DC */
    wr16(m, r->a[3] + 0x14u, 0u);                               /* 0x0069E0 */
    wr16(m, r->a[3] + 0x1Eu, 0u);                               /* 0x0069E4 */
    r->pc = rd32(m, r->a[7]);                                   /* 0x0069E8 */
    r->a[7] += 4u;
    return 0;
}
