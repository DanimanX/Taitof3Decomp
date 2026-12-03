/* ROM 0x0B9D7C: spawn an effect slot via 0x0B035C, populate it from stack
 * args (byte +4, Y +6, X +0xA, long +0xE, parent +0x12) and A5+0x6E28/+0x6E2C,
 * then dispatch shot 0x47 via 0x042694 -> 0x0B997E. */
#include "bb_auto.h"

/* ROM 0x0174FE: backward free-slot scan (count+1 slots of stride from base). */
static void h_0174FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv[4] = { r->d[0], r->d[1], r->d[2], r->a[0] };
    uint32_t a0 = rd32(m, sp + 0x0Cu);             /* 0x017502 */
    uint16_t d0 = rd16(m, sp + 8u);                 /* 0x017506 */
    uint16_t d1 = rd16(m, sp + 0x0Au);              /* 0x01750A */
    uint16_t d2 = (uint16_t)(d1 * d0 - d1);         /* 0x01750E-0x017512 */

    r->a[7] -= 16u;                                 /* 0x0174FE movem.l d0-d2/a0,-(a7) */
    for (int i = 0; i < 4; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    a0 += (uint32_t)(int32_t)(int16_t)d2;           /* 0x017514 */
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                /* 0x017518-0x01751C */
            wr8(m, a0, 0u);                         /* 0x01751E */
            wr8(m, a0 + 1u, 0u);                    /* 0x017522 */
            wr8(m, a0 + 2u, 0u);                    /* 0x017528 */
            wr8(m, a0 + 3u, 0u);                    /* 0x01752E */
            wr8(m, a0 + 0x0Fu, 0u);                 /* 0x017534 */
            wr32(m, sp + 4u, a0);                   /* 0x01753A */
            break;
        }
        a0 -= (uint32_t)(int32_t)(int16_t)d1;       /* 0x017540 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x017542 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->a[0] = sv[3]; /* 0x017546 */
    r->a[7] = sp + 4u;                              /* 0x01754A rts */
}

/* ROM 0x0B035C: allocate an effect slot from A5-0x60B8 (44 x 0x40), returning
 * it in A3 with carry clear, or carry set if full. */
static void h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3;

    push_long(m, r, a5 - 0x60B8u);                  /* 0x0B035C */
    push_word(m, r, 0x0040u);                       /* 0x0B0360 */
    push_word(m, r, 0x002Bu);                       /* 0x0B0364 */
    push_long(m, r, 0u);                            /* 0x0B0368 */
    push_long(m, r, 0x000B0374u);                   /* 0x0B036E */
    h_0174FE(m, r);
    a3 = rd32(m, r->a[7]);                          /* 0x0B0374 */
    r->a[7] += 0x0Cu;                               /* 0x0B0376 */
    r->a[3] = a3;
    if (a3 == 0u) {                                 /* 0x0B037A-0x0B0380 */
        r->sr |= 1u;                                /* 0x0B0382 */
        r->a[7] += 4u;                              /* 0x0B0386 rts */
        return;
    }
    wr32(m, a3, 0u);                                /* 0x0B0388 */
    wr8(m, a3, 0x8Cu);                              /* 0x0B038A */
    wr16(m, a3 + 4u, 0u);                           /* 0x0B038E */
    wr32(m, a3 + 6u, 0u);                           /* 0x0B0392 */
    wr32(m, a3 + 0x0Au, 0u);                        /* 0x0B0396 */
    wr8(m, a3 + 0x0Eu, 0u);                         /* 0x0B039A */
    wr16(m, a3 + 0x10u, 0u);                        /* 0x0B039E */
    wr16(m, a3 + 0x12u, 0xFE00u);                   /* 0x0B03A2 */
    wr8(m, a3 + 0x26u, 0u);                         /* 0x0B03A8 */
    r->sr &= ~1u;                                   /* 0x0B03AC */
    r->a[7] += 4u;                                  /* 0x0B03B0 rts */
}

/* ROM 0x0B997E: shot 0x47 handler, spawns paired effect + sparkle. */
static int h_0B997E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv[4] = { r->d[0], r->d[1], r->a[0], r->a[3] };
    uint32_t a0, a3;

    r->a[7] -= 16u;                                 /* 0x0B997E movem.l d0-d1/a0/a3,-(a7) */
    for (int i = 0; i < 4; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    a0 = rd32(m, r->a[7] + 0x22u);                  /* 0x0B9982 */
    r->a[0] = a0;
    push_long(m, r, 0x000B998Cu);                   /* 0x0B9986 jsr 0x0B035C */
    h_0B035C(m, r);
    if (r->sr & 1u)                                 /* 0x0B998C bcs */
        goto out;

    a3 = r->a[3];
    wr32(m, a3 + 0x30u, a0);                        /* 0x0B9990 */
    wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) | 0x40u)); /* 0x0B9994 */
    wr16(m, a3 + 0x18u, 0x6C6Cu);                   /* 0x0B999A */
    wr16(m, a3 + 0x16u, 0u);                        /* 0x0B99A0 */
    wr32(m, a3 + 0x34u, rd32(m, r->a[7] + 0x1Eu));  /* 0x0B99A4 */
    wr8(m, a3 + 0x14u, rd8(m, r->a[7] + 0x15u));    /* 0x0B99AA */
    wr8(m, a3 + 0x22u, 7u);                         /* 0x0B99B0 */
    wr32(m, a3 + 6u, rd32(m, r->a[7] + 0x1Au));     /* 0x0B99B6 */
    wr32(m, a3 + 0x0Au, rd32(m, r->a[7] + 0x16u));  /* 0x0B99BC */
    wr16(m, a3 + 0x2Cu, 1u);                        /* 0x0B99C2 */
    wr16(m, a3 + 0x28u, rd16(m, a5 + 0x6E30u));     /* 0x0B99C8 */
    wr16(m, a3 + 0x2Eu, 4u);                        /* 0x0B99CE */
    wr8(m, a5 + 0x6E3Eu, (uint8_t)((rd8(m, a5 + 0x6E3Eu) + 1u) & 1u)); /* 0x0B99D4-0x0B99D8 */
    wr32(m, a3 + 0x38u, rd8(m, a5 + 0x6E3Eu) == 0u ? 0x000B89CCu : 0x000B89E0u); /* 0x0B99DE-0x0B99EC */
    wr16(m, a3 + 0x3Eu, 0xFFFFu);                   /* 0x0B99F4 */
    wr16(m, a3 + 0x3Cu, 0u);                        /* 0x0B99FA */
    push_long(m, r, a3);                            /* 0x0B99FE */
    push_long(m, r, 0x000B9A06u);                   /* 0x0B9A00 jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x0B9A06 */

    r->a[0] = a3;                                   /* 0x0B9A0A */
    push_word(m, r, 0x0134u);                       /* 0x0B9A0C */
    push_word(m, r, rd16(m, a3 + 6u));              /* 0x0B9A10 */
    push_word(m, r, rd16(m, a3 + 0x0Au));           /* 0x0B9A14 */
    push_long(m, r, 0x000B9A1Eu);                   /* 0x0B9A18 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                  /* 0x0B9A1E */
    if (!(r->sr & 1u)) {                            /* 0x0B9A22 bcs */
        wr16(m, r->a[3] + 0x2Cu, 9u);               /* 0x0B9A24 */
        wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, r->a[0] + 0x12u) - 1u)); /* 0x0B9A2A-0x0B9A30 */
    }
out:
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->a[0] = sv[2]; r->a[3] = sv[3]; /* 0x0B9A34 */
    r->a[7] = sp + 4u;                              /* 0x0B9A38 rts */
    return 0;
}

/* ROM 0x042694: dispatch shot command 0x47 -> 0x0B997E. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d[5] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4] };
    uint32_t sv_a[3] = { r->a[0], r->a[1], r->a[2] };
    uint32_t sv_a6 = r->a[6];
    uint16_t cmd = rd16(m, sp + 4u);                /* 0x04269C */
    uint32_t desc = 0x000426DEu + (uint32_t)(int32_t)(int16_t)cmd * 8u; /* 0x0426A0 */
    uint32_t fn = rd32(m, desc + 4u);

    r->a[7] -= 36u;                                 /* 0x042694 movem.l d0-d4/a0-a2/a6,-(a7) */
    for (int i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (int i = 0; i < 3; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)i * 4u, sv_a[i]);
    wr32(m, r->a[7] + 32u, sv_a6);

    r->a[6] = rd32(m, sp + 6u);                     /* 0x042698 */
    r->d[0] = set_word(r->d[0], cmd);
    r->a[1] = rd32(m, desc);                        /* 0x0426A4 */
    r->a[0] = desc + 4u;
    r->d[1] = rd32(m, sp + 0x0Eu);                  /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0x0Au);                  /* 0x0426AA */
    r->a[2] = sp + 0x14u;                           /* 0x0426AE, 0x0426B6 */
    uint16_t count = rd16(m, sp + 0x12u);
    for (unsigned i = count; i != 0u; --i)
        push_word(m, r, rd16(m, sp + 0x14u + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));

    push_long(m, r, r->a[6]);                       /* 0x0426C8 */
    push_long(m, r, r->a[1]);                       /* 0x0426CA */
    push_long(m, r, r->d[1]);                       /* 0x0426CC */
    push_long(m, r, r->d[2]);                       /* 0x0426CE */
    push_word(m, r, cmd);                           /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                   /* 0x0426D2 */
    if (fn != 0x000B997Eu)
        return -1;
    if (h_0B997E(m, r) < 0)
        return -1;

    for (int i = 0; i < 5; i++)
        r->d[i] = sv_d[i];
    for (int i = 0; i < 3; i++)
        r->a[i] = sv_a[i];
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                              /* 0x0426DC rts */
    return 0;
}

int Bb_0B9D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv[4] = { r->d[0], r->d[1], r->a[0], r->a[3] };
    uint32_t a0, a3;

    r->a[7] -= 16u;                                 /* 0x0B9D7C movem.l d0-d1/a0/a3,-(a7) */
    for (int i = 0; i < 4; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    push_long(m, r, 0x000B9D86u);                   /* 0x0B9D80 jsr 0x0B035C */
    h_0B035C(m, r);
    if (r->sr & 1u)                                 /* 0x0B9D86 bcs */
        goto out;

    a3 = r->a[3];
    a0 = rd32(m, r->a[7] + 0x22u);                  /* 0x0B9D8A */
    r->a[0] = a0;
    wr32(m, a3 + 0x30u, a0);                        /* 0x0B9D8E */
    wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) | 0x40u)); /* 0x0B9D92 */
    wr16(m, a3 + 0x18u, 0x6C6Cu);                   /* 0x0B9D98 */
    wr16(m, a3 + 0x16u, 6u);                        /* 0x0B9D9E */
    wr32(m, a3 + 0x34u, rd32(m, r->a[7] + 0x1Eu));  /* 0x0B9DA4 */
    wr8(m, a3 + 0x14u, rd8(m, r->a[7] + 0x15u));    /* 0x0B9DAA */
    wr8(m, a3 + 0x22u, 0u);                         /* 0x0B9DB0 */
    wr32(m, a3 + 6u, rd32(m, r->a[7] + 0x1Au));     /* 0x0B9DB6 */
    wr32(m, a3 + 0x0Au, rd32(m, r->a[7] + 0x16u));  /* 0x0B9DBC */
    wr32(m, a3 + 0x2Cu, rd32(m, a5 + 0x6E28u));     /* 0x0B9DC2 */
    wr32(m, a3 + 0x28u, rd32(m, a5 + 0x6E2Cu));     /* 0x0B9DC8 */

    push_word(m, r, 0u);                            /* 0x0B9DCE */
    push_long(m, r, rd32(m, a3 + 6u));              /* 0x0B9DD2 */
    push_long(m, r, rd32(m, a3 + 0x0Au));           /* 0x0B9DD6 */
    push_long(m, r, a3);                            /* 0x0B9DDA */
    push_word(m, r, 0x0047u);                       /* 0x0B9DDC */
    push_long(m, r, 0x000B9DE6u);                   /* 0x0B9DE0 jsr 0x042694 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                               /* 0x0B9DE6 */

out:
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->a[0] = sv[2]; r->a[3] = sv[3]; /* 0x0B9DEA */
    r->a[7] = sp + 4u;                              /* 0x0B9DEE rts */
    return 0;
}
