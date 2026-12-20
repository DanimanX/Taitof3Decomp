/* ROM 0x041D22: animate the stage title sprites across task yields. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_041D22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint32_t angle;
    uint32_t y;
    uint16_t scale;
    uint16_t stage;
    uint8_t control;

    switch (r->pc) {
    case 0x041D22u: break;
    case 0x041DECu: goto resume_041DEC;
    case 0x041E0Cu: goto resume_041E0C;
    case 0x041E70u: goto resume_041E70;
    default: return -1;
    }

    push_long(m, r, frame);                                    /* 0x041D22 */
    frame = r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    r->a[4] = 0x041C74u;                                       /* 0x041D26 */
    r->d[7] = 10u;                                             /* 0x041D2A */
    wr32(m, frame - 0x14u, 0x91u);                             /* 0x041D2C */
    wr16(m, frame - 0x10u, 0xA8u);                             /* 0x041D34 */
    stage = rd16(m, r->a[5] + 0x13A6u);                        /* 0x041D3A, 0x041D40 */
    if (stage == 12u) {
        r->a[4] = 0x041CD0u;                                   /* 0x041D58 */
        r->d[7] = 13u;                                         /* 0x041D5C */
    } else if (stage > 9u) {                                    /* 0x041D42, 0x041D48 */
        r->a[4] = 0x041CA0u;                                   /* 0x041D4A */
        r->d[7] = 11u;                                         /* 0x041D4E */
        wr16(m, frame - 0x10u, 0xA0u);                         /* 0x041D50, 0x041D56 */
    }
    wr16(m, frame - 0x0Eu, 0x342u);                            /* 0x041D5E */
    wr32(m, frame - 0x20u, 0xFE000000u);                        /* 0x041D64 */
    wr16(m, frame - 0x1Cu, 0x1000u);                            /* 0x041D6C */
    wr32(m, frame - 0x18u, 0xA80000u);                         /* 0x041D72 */

animate_in:
    r->d[6] = 7u;                                              /* 0x041D7A */
    angle = rd32(m, frame - 0x20u);                             /* 0x041D82 */
    r->d[0] = (uint32_t)((int32_t)(0x500000u - angle) >> 4);     /* 0x041D7C, 0x041D86, 0x041D88 */
    r->d[1] = angle + r->d[0];                                  /* 0x041D8A */
    if ((int32_t)r->d[1] >= 0) {                               /* 0x041D8C */
        r->d[1] = 0u;                                          /* 0x041D8E */
        r->d[6] &= ~1u;                                         /* 0x041D90 */
    }
    wr32(m, frame - 0x20u, r->d[1]);                            /* 0x041D94 */
    scale = rd16(m, frame - 0x1Cu);                             /* 0x041D9C */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(0xE8u - scale) >> 3)); /* 0x041D98, 0x041DA0, 0x041DA2 */
    scale += (uint16_t)r->d[0];                                 /* 0x041DA4 */
    if ((int16_t)scale <= 0x100) {                             /* 0x041DA6, 0x041DAA */
        scale = 0x100u;                                        /* 0x041DAC */
        r->d[6] &= ~2u;                                         /* 0x041DB0 */
    }
    r->d[1] = set_word(r->d[1], scale);
    wr16(m, frame - 0x1Cu, scale);                              /* 0x041DB4 */
    y = rd32(m, frame - 0x18u);                                 /* 0x041DBE */
    r->d[0] = (uint32_t)((int32_t)(0xD80000u - y) >> 4);         /* 0x041DB8, 0x041DC2, 0x041DC4 */
    r->d[1] = y + r->d[0];                                      /* 0x041DC6 */
    if ((int32_t)r->d[1] >= 0xD00000) {                         /* 0x041DC8, 0x041DCE */
        r->d[1] = 0xD00000u;                                    /* 0x041DD0 */
        r->d[6] &= ~4u;                                         /* 0x041DD6 */
    }
    wr32(m, frame - 0x18u, r->d[1]);                            /* 0x041DDA */
    push_long(m, r, r->d[6]);                                   /* 0x041DDE */
    push_long(m, r, 0x041DE4u);                                 /* 0x041DE0 */
    if (Kk_041E7E(m, r) < 0)
        return -1;
    return yield_frame(m, r, 0x041DECu);                         /* 0x041DE4, 0x041DE8 */

resume_041DEC:
    r->a[7] += 2u;                                             /* 0x041DEC */
    r->d[6] = rd32(m, r->a[7]);                                 /* 0x041DEE */
    r->a[7] += 4u;
    if (r->d[6] != 0u)                                        /* 0x041DF0 */
        goto animate_in;
    if (r->a[4] == 0x041CD0u)                                  /* 0x041DF2, 0x041DF8 */
        wr16(m, frame - 0x0Eu, 0x3F2u);                         /* 0x041DFA */

display:
    push_long(m, r, 0x041E04u);                                 /* 0x041E00 */
    if (Kk_041E7E(m, r) < 0)
        return -1;
    return yield_frame(m, r, 0x041E0Cu);                         /* 0x041E04, 0x041E08 */

resume_041E0C:
    r->a[7] += 2u;                                             /* 0x041E0C */
    control = rd8(m, r->a[5] + 0x4561u);                        /* 0x041E0E */
    if (control == 0u)                                         /* 0x041E12 */
        goto display;
    if ((int8_t)control > 0) {                                 /* 0x041E14 */
        if (r->a[4] != 0x041C44u)                              /* 0x041E16, 0x041E1C */
            goto display;
        push_long(m, r, 0x041D22u);                             /* 0x041E1E */
        push_word(m, r, 10u);                                   /* 0x041E24 */
        push_long(m, r, 0x041E2Cu);                             /* 0x041E28 */
        if (Kk_000C56(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                         /* 0x041E2C */
    }
    if (r->a[4] == 0x041CD0u)                                  /* 0x041E2E, 0x041E34 */
        goto display;
    r->d[2] = 0u;                                              /* 0x041E36 */
    r->d[3] = 2u;                                              /* 0x041E38 */

animate_out:
    r->d[2] += 0x20000u;                                       /* 0x041E3A */
    r->d[1] = 0x100000u;                                       /* 0x041E40 */
    if ((int32_t)r->d[2] > (int32_t)r->d[1])                    /* 0x041E46, 0x041E48 */
        r->d[2] = r->d[1];                                     /* 0x041E4A */
    wr32(m, frame - 0x20u, rd32(m, frame - 0x20u) + r->d[2]);   /* 0x041E4C */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 2u));       /* 0x041E50 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[3] >> 3)); /* 0x041E52, 0x041E54 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + r->d[0]));  /* 0x041E56 */
    wr16(m, frame - 0x1Cu, rd16(m, frame - 0x1Cu) + (uint16_t)r->d[3]); /* 0x041E58 */
    push_long(m, r, r->d[3]);                                   /* 0x041E5C */
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x041E64u);                                 /* 0x041E60 */
    if (Kk_041E7E(m, r) < 0)
        return -1;
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x041E64 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return yield_frame(m, r, 0x041E70u);                         /* 0x041E68, 0x041E6C */

resume_041E70:
    r->a[7] += 2u;                                             /* 0x041E70 */
    if ((int16_t)rd16(m, frame - 0x1Cu) < 0x1400)                /* 0x041E72, 0x041E78 */
        goto animate_out;
    push_long(m, r, 0x041E7Eu);                                 /* 0x041E7A */
    r->a[6] = rd32(m, 0x40E162u);                               /* 0x000CFE */
    wr16(m, r->a[6] - 2u, 0u);                                  /* 0x000D04 */
    r->pc = 0x000A92u;                                         /* 0x000D08 */
    return 0;
}
