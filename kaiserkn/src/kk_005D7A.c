/* ROM 0x005D7A: run a throw whose victim (A3) is held through the script and hit on its script frames;
 * leaves through the attacker's state handler ($78(A2)) when the script ends. A1 = the hold offsets. */
#include "kk_auto.h"

/* ROM 0x000C34: replace the task `id` by a fresh one (0x000B56, then 0x000C3E). */
static int respawn_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                     /* 0x000C34 */
    push_long(m, r, 0x000C3Cu);                                 /* 0x000C38 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                              /* 0x000C3C */
    return Kk_000C3E(m, r);
}

int Kk_005D7A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    int16_t dx;
    uint16_t w;

    switch (r->pc) {
    case 0x005DC2u: goto L_5DC2;
    case 0x005EB8u: goto L_5EB8;
    default: break;
    }

    push_long(m, r, 0x005D7Eu);                                 /* 0x005D7A */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, r->d[0]);                                   /* 0x005D7E */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));      /* 0x005D82 */
    push_long(m, r, 0x005D8Cu);                                 /* 0x005D86 */
    if (Kk_007C2E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                 /* 0x005D8C */
    r->a[7] += 4u;
    wr8(m, r->a[3], rd8(m, r->a[3]) | 4u);                      /* 0x005D90 */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) | 4u);                      /* 0x005D96 */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & ~1u);                     /* 0x005D9C */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[2] + 4u));                    /* 0x005DA2 */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x005DA8 */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x005DAC */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x005DB0 */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x005DB4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x005DB8 */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                    /* 0x005DBC */
    r->d[7] = 0u;                                               /* 0x005DC0: 0 = holding, -1 = just released, -2 = over */

L_5DC2:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) {                            /* 0x005DC2..0x005DC6: script finished */
        wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & ~1u);                 /* 0x005DC8 */
        wr16(m, r->a[2] + 0x5Eu, 0u);                                /* 0x005DCE */
        push_long(m, r, 0x005DD6u);                             /* 0x005DD2 */
        if (Kk_0076F6(m, r) < 0)
            return -1;
        r->a[0] = rd32(m, r->a[2] + 0x78u);                          /* 0x005DD6 */
        r->pc = r->a[0];                                        /* 0x005DDA */
        return 0;
    }

    if ((uint16_t)r->d[7] == 0u) {                              /* 0x005DDC..0x005DDE */
        if (rd8(m, r->a[4] + 6u) == 1u) {                       /* 0x005DE2..0x005DE8: release frame */
            if (!(rd8(m, r->a[2] + 3u) & 1u)) {                      /* 0x005DEA..0x005DF0 */
                r->a[0] = r->a[4];                              /* 0x005DF2 */
                push_long(m, r, r->a[1]);                       /* 0x005DF4 */
                r->a[1] = rd32(m, r->a[2] + 0x6Cu);                  /* 0x005DF8 */
                push_long(m, r, 0x005E02u);                     /* 0x005DFC */
                if (Kk_03CF3E(m, r) < 0)
                    return -1;
                r->a[1] = rd32(m, r->a[7]);                     /* 0x005E02 */
                r->a[7] += 4u;
            }
            w = rd16(m, r->a[1] + 4u);                          /* 0x005E06 */
            if (!(rd8(m, r->a[2] + 0xCu) & 1u))                      /* 0x005E0A..0x005E10 */
                w = (uint16_t)-w;                               /* 0x005E12 */
            wr16(m, r->a[3] + 4u, w + rd16(m, r->a[2] + 4u));        /* 0x005E14..0x005E18 */
            wr16(m, r->a[3] + 8u, rd16(m, r->a[2] + 8u) + rd16(m, r->a[1] + 6u)); /* 0x005E1C..0x005E24 */
            r->d[0] = set_word(r->d[0], 0x32u);                 /* 0x005E28 */
            push_long(m, r, 0x005E30u);                         /* 0x005E2C */
            wr16(m, r->a[3] + 0xEAu, rd16(m, r->a[3] + 0xEAu) + 0x32u); /* 0x007C68 */
            r->a[7] += 4u;                                      /* 0x007C6C */
            r->d[0] = set_word(r->d[0], 0x3Cu);                 /* 0x005E30 */
            push_long(m, r, 0x005E38u);                         /* 0x005E34 */
            if (Kk_007C6E(m, r) < 0)
                return -1;
            push_long(m, r, r->a[3]);                           /* 0x005E38 */
            push_word(m, r, rd16(m, r->a[3] + 0x14u));          /* 0x005E3A */
            push_long(m, r, 0x005E42u);                         /* 0x005E3E */
            if (respawn_task(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                      /* 0x005E42 */
            wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));           /* 0x005E44 */
            r->d[7] = 0xFFFFFFFFu;                              /* 0x005E4A */
            wr8(m, a5 + 0x3C25u, 0xFFu);                        /* 0x005E4C */
        }
        if (rd16(m, r->a[4]) == rd16(m, r->a[2] + 0x62u))            /* 0x005E50..0x005E58 */
            r->a[1] += 0xCu;                                    /* 0x005E5A */
        r->a[0] = rd32(m, r->a[2] + 0xAAu);                          /* 0x005E5E */
        dx = (int16_t)(rd16(m, a5 + 0x615Eu) + 0xA0u - rd16(m, r->a[2] + 4u)); /* 0x005E62..0x005E6A */
        r->d[0] = set_word(r->d[0], (uint16_t)dx);
        if (dx > 0x40) {                                        /* 0x005E6E..0x005E72 */
            w = rd8(m, r->a[2] + 0xCu) & 1u ? 10u : 8u;              /* 0x005E84..0x005E8A */
            wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[1] + w));          /* 0x005E8C..0x005E94 */
        } else if (dx < -0x40) {                                /* 0x005E74..0x005E78 */
            w = rd8(m, r->a[2] + 0xCu) & 1u ? 8u : 10u;              /* 0x005E7A..0x005E82 */
            wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[1] + w));          /* 0x005E8C..0x005E94 */
        }
        push_long(m, r, 0x005E9Eu);                             /* 0x005E9A */
        if (Kk_0075F8(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[7] != 0u)                            /* 0x005E9E..0x005EA0 */
            wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));           /* 0x005EA2 */
    }

    push_long(m, r, 0x005EACu);                                 /* 0x005EA8 */
    if (Kk_005ED0(m, r) < 0)
        return -1;
    push_long(m, r, 0x005EB0u);                                 /* 0x005EAC */
    if (Kk_007B8A(m, r) < 0)
        return -1;
    push_long(m, r, r->a[3]);                                   /* 0x005EB0 */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x005EB8u);                                 /* 0x005EB4: animate; 0x0066DE waits for the next frame */
    r->pc = 0x0066DEu;
    return 0;
L_5EB8:
    r->d[6] = rd32(m, r->a[7]);                                 /* 0x005EB8 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] == 0xFFFFu) {                         /* 0x005EBC..0x005EC0 */
        r->d[7] = 0xFFFFFFFEu;                                  /* 0x005EC4 */
        wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & ~4u);                 /* 0x005EC6 */
    }
    goto L_5DC2;                                                /* 0x005ECC */
}
