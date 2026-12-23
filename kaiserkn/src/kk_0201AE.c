/* ROM 0x0201AE: spawn three fighter effects on the first animation cue and adjust sprite attributes on later cues. */
#include "kk_auto.h"

static int spawn_effect(const f3mem_t *m, f3regs_t *r,
                        uint32_t field, uint16_t id, uint32_t resume)
{
    uint32_t self = r->a[2];
    uint32_t effect = rd32(m, self + field);                       /* 0x0201CA / 0x02020E / 0x020252 */

    r->a[0] = effect;
    wr32(m, effect + 0x2Cu, self);                                 /* 0x0201CE / 0x020212 / 0x020256 */
    wr8(m, effect + 1u, 0x80u);                                   /* 0x0201D2 / 0x020216 / 0x02025A */
    if (rd16(m, self + 0x14u) != 6u)                              /* 0x0201D8..0x0201DE / 0x02021C..0x020222 / 0x020260..0x020266 cmpi.w #$6, $14(a2) ; beq */
        wr8(m, effect + 1u, 0xC0u);                               /* 0x0201E0 / 0x020224 / 0x020268 */
    wr16(m, effect + 4u, rd16(m, self + 4u));                      /* 0x0201E6 / 0x02022A / 0x02026E */
    wr16(m, effect + 0xCu, rd16(m, self + 0xCu));                  /* 0x0201EC / 0x020230 / 0x020274 */
    wr16(m, effect + 0x12u, rd16(m, self + 0x12u));                /* 0x0201F2 / 0x020236 / 0x02027A */
    wr16(m, effect + 0x14u, id);                                  /* 0x0201F8 / 0x02023C / 0x020280 */
    wr16(m, effect + 0x1Au, 0u);                                  /* 0x0201FE / 0x020242 / 0x020286 */
    push_long(m, r, effect);                                     /* 0x020202 / 0x020246 / 0x02028A */
    push_word(m, r, id);                                          /* 0x020204 / 0x020248 / 0x02028C */
    push_long(m, r, resume);                                      /* 0x020208 / 0x02024C / 0x020290 */
    if (Kk_000C3E(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                /* 0x02020C / 0x020250 / 0x020294 */
    return 0;
}

int Kk_0201AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];

    if (r->pc == 0x0202DCu) goto L_0202DC;                           /* back from the call, which yielded */
    while (rd16(m, self + 0x5Eu) == 0u) {                         /* 0x0201AE..0x0201B2 */
        if (!(rd8(m, self + 2u) & 8u) &&                          /* 0x0201B6..0x0201BC */
            rd8(m, r->a[4] + 6u) == 1u) {                        /* 0x0201C0..0x0201C6 */
            if (spawn_effect(m, r, 0x2Cu, 0x25u, 0x02020Cu) < 0 ||
                spawn_effect(m, r, 0x30u, 0x48u, 0x020250u) < 0 ||
                spawn_effect(m, r, 0xC0u, 0x49u, 0x020294u) < 0)
                return -1;

            wr8(m, self + 2u, rd8(m, self + 2u) | 8u);           /* 0x020296 */
            push_long(m, r, r->d[0]);                            /* 0x02029C */
            r->d[0] = set_word(r->d[0], 0xE3u);                  /* 0x0202A0 */
            push_long(m, r, 0x0202AAu);                          /* 0x0202A4 */
            if (Kk_007C16(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, r->a[7]);                          /* 0x0202AA */
            r->a[7] += 4u;
        }

        if ((uint16_t)r->d[7] == 0u && rd8(m, r->a[4] + 6u) == 2u) { /* 0x0202AE..0x0202B8 */
            wr16(m, self + 0x12u, rd16(m, self + 0x12u) + 4u);    /* 0x0202BA */
            r->d[7] = 1u;                                        /* 0x0202BE */
        }
        if ((uint16_t)r->d[7] != 2u && rd8(m, r->a[4] + 6u) == 3u) { /* 0x0202C0..0x0202CC */
            wr16(m, self + 0x12u, rd16(m, self + 0x12u) - 4u);    /* 0x0202CE */
            r->d[7] = 2u;                                        /* 0x0202D2 */
        }

        push_long(m, r, r->d[6]);                                /* 0x0202D4 */
        push_long(m, r, 0x0202DCu);                              /* 0x0202D8 */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x0202DC */
L_0202DC:
        r->d[6] = rd32(m, r->a[7]);                              /* 0x0202DC */
        r->a[7] += 4u;                                            /* 0x0202E0 */
    }

    wr8(m, self + 2u, rd8(m, self + 2u) & ~8u);                   /* 0x0202E4 */
    wr16(m, self + 0x5Cu, 0u);                                    /* 0x0202EA */
    wr16(m, self + 0x5Eu, 0u);                                    /* 0x0202EE */
    { r->pc = 0x01F228u; return 0; }                                                     /* 0x0202F2 bra.w $1f228 */
}
