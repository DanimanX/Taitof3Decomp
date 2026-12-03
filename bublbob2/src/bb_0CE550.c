/* ROM 0x0CE550: boss swoop/circle phase: run substate +0x6C (acquire target, fly to center, circle & reset via 0x0CE402) and handle defeat/explosion (0x0CEC3A). */
#include "bb_auto.h"

/* ROM 0x0D1768: reset boss sub-sprite table state at A5+0x6F0E..0x6F1A. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);                  /* 0x0D1768 */
    wr8(m, a5 + 0x6F0Eu, 0u);                  /* 0x0D176E */
    wr8(m, a5 + 0x6F0Fu, 0u);                  /* 0x0D1772 */
    wr32(m, a5 + 0x6F10u, 0x00610108u);        /* 0x0D1776 */
    wr8(m, a5 + 0x6F14u, 0u);                  /* 0x0D177E */
    wr8(m, a5 + 0x6F16u, 0u);                  /* 0x0D1782 */
    r->a[7] += 4u;                             /* 0x0D1786 rts */
}

/* ROM 0x0CE402: reset boss state, flags, and HP bar, select mode 4, and mark enemies. */
static int h_0CE402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv[10];

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2];
    sv[3] = r->d[3]; sv[4] = r->d[4]; sv[5] = r->d[5];
    sv[6] = r->a[0]; sv[7] = r->a[1]; sv[8] = r->a[2]; sv[9] = r->a[3];
    r->a[7] -= 40u;                            /* 0x0CE402 */
    for (int i = 0; i < 10; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    push_long(m, r, 0x000CE40Cu);              /* 0x0CE406 */
    h_0D1768(m, r);
    wr8(m, a5 + 0x6F1Au, 0u);                  /* 0x0CE40C */
    wr16(m, a5 + 0x6F02u, 0u);                 /* 0x0CE412 */
    wr16(m, a6 + 0x60u, 0u);                   /* 0x0CE416 */
    wr16(m, a6 + 0x62u, 0u);                   /* 0x0CE41A */
    wr32(m, a6 + 0x64u, 0u);                   /* 0x0CE41E */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0CE422 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CE426 */
    wr8(m, a6 + 0x6Du, 0u);                    /* 0x0CE42A */
    wr8(m, a6 + 0x6Eu, 0u);                    /* 0x0CE42E */
    wr8(m, a6 + 0x6Fu, 0u);                    /* 0x0CE432 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0CE436 */
    wr8(m, a6 + 0x75u, 0x70u);                 /* 0x0CE43A */
    wr16(m, a6 + 0x72u, 0u);                   /* 0x0CE440 */
    wr8(m, a6 + 0x74u, 0u);                    /* 0x0CE444 */
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x10u); /* 0x0CE448 */
    wr8(m, a6 + 0x76u, 0u);                    /* 0x0CE44E */
    wr8(m, a5 + 0x1FBu, 1u);                   /* 0x0CE452 */
    wr8(m, a6, rd8(m, a6) & ~4u);              /* 0x0CE458 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);  /* 0x0CE45C */
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x80u);  /* 0x0CE462 */
    wr32(m, a5 + 0x6EF8u, a6);                 /* 0x0CE468 */
    wr8(m, a5 + 0x6EFCu, 0u);                  /* 0x0CE46C */
    wr8(m, a5 + 0x6EFDu, 1u);                  /* 0x0CE470 */
    wr8(m, a5 + 0x6EFEu, 0u);                  /* 0x0CE476 */
    wr8(m, a5 + 0x6EFFu, 0u);                  /* 0x0CE47A */
    wr8(m, a5 + 0x6F00u, 0u);                  /* 0x0CE47E */
    wr16(m, a6 + 4u, 0x14u);                   /* 0x0CE482 */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0CE488 */
    wr16(m, a6 + 0x12u, 0x100u);               /* 0x0CE48E */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0CE494 */
    wr16(m, a6 + 0x18u, 0x2F32u);              /* 0x0CE49A */
    wr8(m, a6 + 0x6Eu, 0u);                    /* 0x0CE4A0 */
    if (rd8(m, a6) & 2u)
        wr8(m, a6 + 0x6Eu, 1u);                /* 0x0CE4AA */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EF0u)); /* 0x0CE4B0 */
    wr16(m, a5 + 0x6F0Cu, rd16(m, a6 + 0x60u)); /* 0x0CE4B6 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CE4BC */
    wr8(m, a6 + 0x6Fu, 0u);                    /* 0x0CE4C0 */

    push_long(m, r, a6);                       /* 0x0CE4C4 */
    push_word(m, r, 4u);                       /* 0x0CE4C6 */
    push_long(m, r, 0x000CE4D0u);              /* 0x0CE4CA */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;

    uint32_t a0 = a5 - 0x3EB8u;                /* 0x0CE4D4 */
    for (int d0 = 0x0F; d0 >= 0; d0--) {
        if ((rd8(m, a0) & 0x80u) && (int8_t)rd8(m, a0 + 0x71u) <= 0x0A)
            wr8(m, a0, rd8(m, a0) | 4u);
        a0 += 0x80u;
    }

    for (int i = 0; i < 6; i++) r->d[i] = sv[i];
    for (int i = 0; i < 4; i++) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                         /* 0x0CE4FA */
    return 0;
}

/* ROM 0x0CE5AE: load horizontal speed D5 from 0x01BCE0[+0x4C]. */
static void h_0CE5AE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[6] + 0x4Cu);    /* 0x0CE5AE */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0CE5B2 */
    r->a[7] += 4u;                             /* 0x0CE5BA */
}

/* ROM 0x0CEB22: compute trajectory from (X,Y) toward (0xA0,0x70), store velocity in +0x64/+0x68, advance +0x6C. */
static int h_0CEB22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6, rd8(m, a6) | 4u);               /* 0x0CEB22 */
    r->d[0] = 0u;                              /* 0x0CEB26 */
    push_long(m, r, 0x00A00000u);              /* 0x0CEB28 */
    push_long(m, r, 0x00700000u);              /* 0x0CEB2E */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CEB34 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CEB38 */
    push_word(m, r, 0u);                       /* 0x0CEB3C */
    push_long(m, r, 0u);                       /* 0x0CEB40 */
    push_long(m, r, 0x000CEB4Cu);              /* 0x0CEB46 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    uint16_t d0 = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0CEB4C-0x0CEB58 */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0CEB50 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 0x16u;                          /* 0x0CEB52 */

    push_word(m, r, d0);                       /* 0x0CEB5C */
    push_word(m, r, 0x20u);                    /* 0x0CEB5E */
    push_long(m, r, 0u);                       /* 0x0CEB62 */
    push_long(m, r, 0u);                       /* 0x0CEB68 */
    push_long(m, r, 0x000CEB74u);              /* 0x0CEB6E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x64u, rd32(m, r->a[7] + 4u)); /* 0x0CEB74 */
    wr32(m, a6 + 0x68u, rd32(m, r->a[7]));    /* 0x0CEB7A */
    r->a[7] += 0x0Cu;                          /* 0x0CEB7E */
    wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CEB82 */
    wr32(m, a6 + 0x26u, 0x000CDF2Cu);          /* 0x0CEB86 */
    wr32(m, a6 + 0x2Au, 0x000CDF2Cu);          /* 0x0CEB8E */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CEB96 */
    r->a[7] += 4u;                             /* 0x0CEB9A */
    return 0;
}

/* ROM 0x0CEB9C: step toward (0xA0,0x73) by +0x64/+0x68; switch to substate 2 with timer 0x258 when within 10 px. */
static void h_0CEB9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - 0xA0u); /* 0x0CEB9C-0x0CEBA0 */
    uint16_t dy;

    if (dx & 0x8000u)
        dx = (uint16_t)(-dx);                  /* 0x0CEBA6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
    if ((int16_t)dx <= 0x0A) {                 /* 0x0CEBA8-0x0CEBAC */
        dy = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x73u); /* 0x0CEBAE-0x0CEBB2 */
        if (dy & 0x8000u)
            dy = (uint16_t)(-dy);              /* 0x0CEBB8 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        if ((int16_t)dy <= 0x0A) {             /* 0x0CEBBA-0x0CEBBE */
            wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CEBC0 */
            wr16(m, a6 + 0x62u, 0x258u);       /* 0x0CEBC4 */
            r->a[7] += 4u;                     /* 0x0CEBCA */
            return;
        }
    }
    r->d[0] = rd32(m, a6 + 0x64u);             /* 0x0CEBCC */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0CEBD0 */
    r->d[0] = rd32(m, a6 + 0x68u);             /* 0x0CEBD4 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]); /* 0x0CEBD8 */
    r->a[7] += 4u;                             /* 0x0CEBDC */
}

/* ROM 0x0CEBDE: circle around using 0x0BDD3E until timer +0x62 expires, then reset via 0x0CE402 and return to 0x0CE4FC. */
static int h_0CEBDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);

    wr16(m, a6 + 0x62u, t);                    /* 0x0CEBDE */
    if (t & 0x8000u) {                         /* 0x0CEBE2 bpl */
        push_long(m, r, 0x000CEBE8u);          /* 0x0CEBE4 */
        if (h_0CE402(m, r) < 0)
            return -1;
        wr32(m, r->a[4], 0x000CE4FCu);         /* 0x0CEBE8 */
        wr8(m, a5 + 0x6EFCu, 0u);              /* 0x0CEBEE */
        wr8(m, a6, rd8(m, a6) & ~4u);          /* 0x0CEBF2 */
    } else if ((int16_t)t <= 0x78) {           /* 0x0CEBF8-0x0CEBFE */
        wr8(m, a6, rd8(m, a6) ^ 4u);           /* 0x0CEBF8 */
    }
    uint32_t ang = rd8(m, a6 + 0x64u);         /* 0x0CEC04-0x0CEC06 */
    r->d[0] = ang;
    push_word(m, r, (uint16_t)ang);            /* 0x0CEC0A */
    push_word(m, r, 0x18u);                    /* 0x0CEC0C */
    push_long(m, r, 0u);                       /* 0x0CEC10 */
    push_long(m, r, 0u);                       /* 0x0CEC16 */
    push_long(m, r, 0x000CEC22u);              /* 0x0CEC1C */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    uint32_t d0 = rd32(m, r->a[7] + 4u);       /* 0x0CEC22 */
    uint32_t d1 = rd32(m, r->a[7]);            /* 0x0CEC26 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 0x0Cu;                          /* 0x0CEC28 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CEC2C */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CEC30 */
    wr8(m, a6 + 0x64u, rd8(m, a6 + 0x64u) + 1u); /* 0x0CEC34 */
    r->a[7] += 4u;                             /* 0x0CEC38 */
    return 0;
}

/* ROM 0x042694: dispatch shot 0x29 to Bb_0C5018. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);
    uint16_t command = rd16(m, sp + 4u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | command;
    uint32_t desc = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    r->a[1] = rd32(m, desc);
    r->a[0] = desc + 4u;
    r->d[1] = rd32(m, sp + 14u);
    r->d[2] = rd32(m, sp + 10u);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(18u + 2u * count);
    push_long(m, r, r->a[6]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[2]);
    push_word(m, r, command);
    push_long(m, r, 0x0426D6u);
    if (rd32(m, r->a[0]) != 0x000C5018u)
        return -1;
    if (Bb_0C5018(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5u; ++i)
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0D18DC: clear boss HP bar tilemap region at 0x610108..0x61015B. */
static void h_0D18DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610108u;                 /* 0x0D18DC */

    for (int d0 = 0x14; d0 >= 0; d0--) {       /* 0x0D18E2..0x0D18E8 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                             /* 0x0D18EC */
}

/* ROM 0x0C97C8: mark active player shots at A5-0x43B8 for cleanup. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv0 = r->d[0], sva0 = r->a[0];
    uint32_t sp = r->a[7], a0 = r->a[5] - 0x43B8u;

    r->a[7] = sp - 8u;                         /* 0x0C97C8 */
    wr32(m, r->a[7], sv0);
    wr32(m, r->a[7] + 4u, sva0);
    for (int d0 = 3; d0 >= 0; d0--) {          /* 0x0C97D0..0x0C97EE */
        if (rd8(m, a0) & 0x80u) {
            wr8(m, a0 + 0x36u, 0u);
            wr8(m, a0 + 0x31u, 1u);
            wr8(m, a0 + 1u, rd8(m, a0 + 1u) | 0x80u);
        }
        a0 += 0x40u;
    }
    r->d[0] = sv0;
    r->a[0] = sva0;
    r->a[7] = sp + 4u;                         /* 0x0C97F6 */
}

/* ROM 0x0CEC3A: trigger boss defeat sequence when bit 1 of +0x3 is set. */
static int h_0CEC3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if (!(rd8(m, a6 + 3u) & 2u)) {             /* 0x0CEC3A-0x0CEC40 */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0CEC44-0x0CEC56 */
        wr16(m, a5 - 0x32B4u, 0x47u);          /* 0x0CEC66 */
        push_word(m, r, 0x47u);                /* 0x0CEC6C */
        push_long(m, r, 0x000CEC76u);          /* 0x0CEC70 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CEC76 */
    }
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);  /* 0x0CEC78 */
    wr8(m, a5 + 0x6ED8u, 1u);                  /* 0x0CEC7E */
    wr32(m, r->a[4], 0x000CE590u);             /* 0x0CEC84 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CEC8A */

    push_word(m, r, 0u);                       /* 0x0CEC8E */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CEC92 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CEC96 */
    push_long(m, r, a6);                       /* 0x0CEC9A */
    push_word(m, r, 0x29u);                    /* 0x0CEC9C */
    push_long(m, r, 0x000CECA6u);              /* 0x0CECA0 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                          /* 0x0CECA6 */

    push_long(m, r, 0x000CECB0u);              /* 0x0CECAA */
    h_0D18DC(m, r);
    push_long(m, r, 0x000CECB6u);              /* 0x0CECB0 */
    h_0C97C8(m, r);
    wr8(m, a5 + 0x6EFFu, 0u);                  /* 0x0CECB6 */
    uint16_t d1 = rd16(m, a5 + 0xF6u);         /* 0x0CECBC-0x0CECBE */
    d1 = (uint16_t)(rd16(m, 0x000CECF2u + (uint32_t)(int32_t)(int16_t)d1 * 2u) + 0x0Fu); /* 0x0CECC2-0x0CECCA */
    r->d[1] = d1;
    r->d[0] = 0u;                              /* 0x0CECBC */
    if (rd16(m, a5 + 0x1E0u) != 0u) {          /* 0x0CECCE-0x0CECD2 */
        uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x1E0u) - 1u); /* 0x0CECD4-0x0CECD8 */
        r->d[0] = d0;
        push_word(m, r, d0);                   /* 0x0CECDA */
        push_word(m, r, d1);                   /* 0x0CECDC */
        push_word(m, r, rd16(m, a6 + 6u));     /* 0x0CECDE */
        push_word(m, r, rd16(m, a6 + 0x0Au));  /* 0x0CECE2 */
        push_long(m, r, 0x000CECECu);          /* 0x0CECE6 */
        if (Bb_0A9F54(m, r) < 0)
            return -1;
        r->a[7] += 8u;                         /* 0x0CECEC */
    }
    r->a[7] += 4u;                             /* 0x0CECF0 */
    return 0;
}

int Bb_0CE550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a5 + 0x6EFCu, 1u);                  /* 0x0CE550 */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0CE556 */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0CE55A */
    wr16(m, a6 + 0x18u, 0x3535u);              /* 0x0CE560 */
    wr32(m, r->a[4], 0x000CE550u);             /* 0x0CE566 */
    push_long(m, r, 0x000CE570u);              /* 0x0CE56C */
    h_0CE5AE(m, r);

    uint32_t d0 = rd8(m, a6 + 0x6Cu);          /* 0x0CE570-0x0CE572 */
    r->d[0] = d0;
    push_long(m, r, 0x000CE57Eu);              /* 0x0CE576 */
    switch (d0) {
    case 0u:
        if (h_0CEB22(m, r) < 0)
            return -1;
        break;
    case 1u:
        h_0CEB9C(m, r);
        break;
    case 2u:
        if (h_0CEBDE(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x000CE582u);              /* 0x0CE57E */
    if (h_0CEC3A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CE582 rts */
    return 0;
}
