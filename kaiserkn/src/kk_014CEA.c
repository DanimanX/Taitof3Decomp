/* ROM 0x014CEA: set animation id 0x58 and run the advancing attack routine at 0x014D00. */
#include "kk_auto.h"

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t next)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, next);
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_014CEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    wr16(m, fighter + 0x5Au, 0x58u);                         /* 0x014CEA move.w #$58, $5a(a2) */
    /* 0x014CF0 bra.b $14d00 */
    push_long(m, r, 0x014D04u);                              /* 0x014D00 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    if (play_sound(m, r, 0x1Du, 0x014D12u) < 0 ||            /* 0x014D04..0x014D12 */
        play_sound(m, r, 0x88u, 0x014D24u) < 0)              /* 0x014D16..0x014D24 */
        return -1;
    wr32(m, fighter + 0x34u, 0x50000u);                      /* 0x014D28 */
    wr32(m, fighter + 0x38u, 0);                             /* 0x014D30 */
    wr32(m, fighter + 0x3Cu, 0);                             /* 0x014D34 */
    wr32(m, fighter + 0x40u, 0);                             /* 0x014D38 */
    wr16(m, fighter + 0x5Cu, 4u);                            /* 0x014D3C */
    wr16(m, fighter + 0x62u, 0);                             /* 0x014D42 */
    wr16(m, fighter + 0x9Au, 0);                             /* 0x014D46 */
    wr16(m, fighter + 0x54u, 0);                             /* 0x014D4A */
    wr16(m, fighter + 0x10u, 0xBu);                           /* 0x014D4E */
    wr16(m, fighter + 0x1Eu, rd16(m, fighter + 0x22u));       /* 0x014D54 */
    push_long(m, r, 0x014D5Eu);                              /* 0x014D5A */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    wr16(m, fighter + 0x6Au, 0xC4u);                         /* 0x014D5E */
    if (rd8(m, fighter + 0xCu) & 1u)                         /* 0x014D64..0x014D6A */
        wr32(m, fighter + 0x34u, 0u - rd32(m, fighter + 0x34u)); /* 0x014D6C */

    while (!rd16(m, fighter + 0x5Eu)) {                      /* 0x014D70..0x014D74 */
        if (rd16(m, fighter + 0x54u)) {                      /* 0x014D78..0x014D7C */
            r->pc = 0x014E3Cu;
            return Kk_014E3C(m, r);
        }
        if (rd8(m, r->a[5] + 0x6175u))                       /* 0x014D80..0x014D84 */
            break;
        uint8_t facing = rd8(m, fighter + 0xCu) & 1u;        /* 0x014D88..0x014D8C */
        uint8_t side = rd8(m, fighter + 1u) & 3u;            /* 0x014D96..0x014D9A */
        uint8_t relative_side = (facing | (facing << 1)) ^ side; /* 0x014D90..0x014DA0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | relative_side;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | side;
        if (relative_side == 2u)                             /* 0x014DA4 */
            break;
        uint16_t tick = rd16(m, fighter + 0x62u);            /* 0x014DA8 */
        r->d[0] = set_word(r->d[0], tick & 7u);              /* 0x014DAC */
        if (!(tick & 7u)) {                                 /* 0x014DB0 */
            r->d[0] = set_word(r->d[0], rd16(m, fighter + 4u)); /* 0x014DB2 */
            push_long(m, r, r->d[0]);                        /* 0x014DB6 */
            push_word(m, r, 0x26u);                          /* 0x014DB8 */
            push_long(m, r, 0x014DC0u);                      /* 0x014DBC */
            if (Kk_000CC4(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                   /* 0x014DC0 */
            tick = rd16(m, fighter + 0x62u);
        }
        if ((int16_t)tick >= 6) {                            /* 0x014DC2..0x014DC8 */
            return -1;                                      /* impossible here: $62(a2) was cleared at 0x014D42, and the loop leaves by the yield or, at the end of the script, by $5e(a2) */
        }
        push_long(m, r, r->d[6]);                            /* 0x014E2C */
        push_long(m, r, r->d[5]);
        push_long(m, r, 0x014E34u);                          /* 0x014E30 */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x014E34 */
        r->d[5] = rd32(m, r->a[7]);                          /* 0x014E34 */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;                                       /* 0x014E38 */
    }
    if (play_sound(m, r, 0x16u, 0x014E62u) < 0 ||            /* 0x014E54..0x014E66 */
        play_sound(m, r, 0x89u, 0x014E88u) < 0)              /* 0x014E7A..0x014E88 */
        return -1;
    wr16(m, fighter + 0x5Au, 0x5Bu);                         /* 0x014E8C */
    push_long(m, r, 0x014E96u);                              /* 0x014E92 */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    wr16(m, fighter + 0x5Eu, 0);                             /* 0x014E96 */
    wr16(m, fighter + 0x54u, 0);                             /* 0x014E9A */
    wr32(m, fighter + 0x34u, 0);                             /* 0x014E9E */
    wr32(m, fighter + 0x38u, 0);                             /* 0x014EA2 */
    wr32(m, fighter + 0x3Cu, 0x60000u);                      /* 0x014EA6 */
    wr32(m, fighter + 0x40u, 0xFFFFB000u);                   /* 0x014EAE */
    wr16(m, fighter + 0x5Cu, 2u);                            /* 0x014EB6 */
    wr16(m, fighter + 0x62u, 0);                             /* 0x014EBC */
    wr16(m, fighter + 0x1Eu, rd16(m, fighter + 0x20u));       /* 0x014EC0 */
    wr16(m, fighter + 0xA8u, 0x30u);                         /* 0x014EC6 */
    wr16(m, fighter + 0x6Au, 0xC4u);                         /* 0x014ECC */
    do {                                                    /* 0x014ED2 */
        push_long(m, r, 0x014EDEu);                          /* 0x014EDA */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x014EDE */
    } while ((int32_t)rd32(m, fighter + 8u) > 0);            /* 0x014EDE, 0x014ED4..0x014ED8 */
    wr16(m, fighter + 0x5Cu, 0);                             /* 0x014EE0 */
    wr16(m, fighter + 0xA8u, 0);                             /* 0x014EE4 */
    r->pc = 0x005A74u;                                      /* 0x014EE8 */
    return 0;
}
