/* ROM 0x03FE68: Initialize the enemy's movement, animation, and initial approach. */
#include "gl_auto.h"

/* ROM 0x047DEA: Initialize the animation script from the selected ROM tables. */
static void init_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t animation = r->a[3];
    wr16(m, animation, 0xFFFFu);                     /* 0x047DEA */
    wr32(m, animation + 12u, rd32(m, 0x047ECCu + 4u * (uint16_t)r->d[1])); /* 0x047DEE */
    r->a[0] = rd32(m, 0x047EECu + 4u * (uint16_t)r->d[0]); /* 0x047DF6 */
    wr32(m, animation + 8u, rd32(m, r->a[0]));        /* 0x047DFC */
    r->a[0] += 4u;
    wr16(m, animation + 2u, rd16(m, r->a[0]));        /* 0x047E00 */
    r->a[0] += 2u;
    wr32(m, animation + 4u, r->a[0]);                /* 0x047E04 */
    r->a[7] += 4u;                                   /* 0x047E08 */
}

/* ROM 0x03FF70: Steer toward the approach angle. */
/* ROM 0x03FFAE: Tighten the turn and advance the movement state when aligned. */
static int approach(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, object + 0x60u); /* 0x03FF70 */
    r->d[1] = set_word(r->d[1], 0x100u);             /* 0x03FF74 */
    r->d[0] = set_word(r->d[0], rd16(m, object + 0x38u)); /* 0x03FF78 */
    push_long(m, r, 0x03FF82u);                      /* 0x03FF7C */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, object + 0x38u, r->d[0]);                /* 0x03FF82 */
    r->d[0] = rd32(m, object + 8u);                  /* 0x03FF86 */
    r->d[1] = r->d[0];                               /* 0x03FF8A */
    r->d[1] = (int32_t)r->d[1] >> 1;                 /* 0x03FF8C */
    r->d[0] += r->d[1];                              /* 0x03FF8E */
    r->d[0] = (int32_t)r->d[0] >> 8;                 /* 0x03FF90 */
    if ((uint16_t)r->d[0] <= 0x20u) {                /* 0x03FF92–0x03FF9A */
        wr32(m, object + 4u, 0x03FFAEu);             /* 0x03FF9C */
        r->d[0] = rd32(m, object + 0x64u);           /* 0x03FFA4 */
        r->d[0] = (int32_t)r->d[0] >> 2;             /* 0x03FFA8 */
        wr32(m, object + 0x64u, rd32(m, object + 0x64u) + r->d[0]); /* 0x03FFAA */

        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, object + 0x60u); /* 0x03FFAE */
        r->d[1] = set_word(r->d[1], 0x400u);         /* 0x03FFB2 */
        r->d[0] = set_word(r->d[0], rd16(m, object + 0x38u)); /* 0x03FFB6 */
        push_long(m, r, 0x03FFC0u);                  /* 0x03FFBA */
        if (Gl_03A982(m, r) < 0)
            return -1;
        wr16(m, object + 0x38u, r->d[0]);            /* 0x03FFC0 */
        r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8); /* 0x03FFC4 */
        uint8_t delta = r->d[0] - rd8(m, object + 0x60u); /* 0x03FFC6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | delta;
        if (delta == 0u)                            /* 0x03FFCA */
            wr32(m, object + 4u, 0x03FFE6u);         /* 0x03FFCC */
    }
    r->d[2] = rd32(m, object + 0x64u);               /* 0x03FFD4 */
    r->d[6] = 0u;                                    /* 0x03FFD8 */
    r->d[6] = rd8(m, object + 0x38u);                /* 0x03FFDA */
    push_long(m, r, 0x03FFE2u);                      /* 0x03FFDE */
    if (Gl_040942(m, r) < 0)
        return -1;
    return Gl_0409BA(m, r);                          /* 0x03FFE2 */
}

int Gl_03FE68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5];
    r->d[0] = set_word(r->d[0], rd16(m, object + 0x42u)); /* 0x03FE68 */
    r->d[0] = set_word(r->d[0], r->d[0] & 7u);       /* 0x03FE6C */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03FE58u + 2u * (uint16_t)r->d[0])); /* 0x03FE70 */
    r->d[0] = (int16_t)r->d[0];                      /* 0x03FE74 */
    wr32(m, object + 0xB0u, r->d[0]);                /* 0x03FE76 */
    r->a[3] = object + 0xE0u;                        /* 0x03FE7A */
    r->d[0] = 3u;                                    /* 0x03FE7E */
    r->d[1] = 6u;                                    /* 0x03FE80 */
    push_long(m, r, 0x03FE88u);                      /* 0x03FE82 */
    init_animation(m, r);

    wr16(m, object + 0xD6u, 0u);                     /* 0x03FE88 */
    wr16(m, object + 0xD0u, 0u);                     /* 0x03FE8C */
    wr16(m, object + 0xD2u, 0u);                     /* 0x03FE90 */
    wr16(m, object + 0x8Au, 0u);                     /* 0x03FE94 */
    wr16(m, object + 0x6Eu, 0u);                     /* 0x03FE98 */
    wr16(m, object + 0x68u, 0u);                     /* 0x03FE9C */
    wr16(m, object + 0x46u, 0x2Cu);                  /* 0x03FEA0 */
    if (rd8(m, object + 0x40u) != 0u)               /* 0x03FEA6–0x03FEAA */
        wr16(m, object + 0x46u, 0x3Eu);              /* 0x03FEAC */

    r->d[0] = set_word(r->d[0], rd16(m, globals - 0x5CF0u)); /* 0x03FEB2 */
    r->d[1] = set_word(r->d[1], r->d[0]);            /* 0x03FEB6 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[1]);  /* 0x03FEB8 */
    r->d[1] = (int16_t)r->d[1];                      /* 0x03FEBA */
    r->d[1] += 0x2C0u;                              /* 0x03FEBC */
    wr32(m, object + 0x64u, r->d[1]);                /* 0x03FEC2 */
    wr32(m, object + 0x80u, r->d[1]);                /* 0x03FEC6 */
    r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 1); /* 0x03FECA */
    r->d[0] = set_word(r->d[0], r->d[0] + 8u);       /* 0x03FECC */
    wr16(m, object + 0x36u, r->d[0]);                /* 0x03FECE */
    r->d[0] = rd32(m, object + 8u);                  /* 0x03FED2 */
    wr8(m, object + 0x70u, 0u);                      /* 0x03FED6 */
    r->d[2] = set_word(r->d[2], 0x8000u);            /* 0x03FEDA */
    wr32(m, object + 0x18u, 0xFFFFFE80u);             /* 0x03FEDE */
    if ((int32_t)r->d[0] < 0) {                     /* 0x03FEE6–0x03FEE8 */
        r->d[2] = 0u;                                /* 0x03FEEA */
        wr8(m, object + 0x70u, 0xFFu);               /* 0x03FEEC */
        wr32(m, object + 0x18u, 0x180u);             /* 0x03FEF0 */
    }
    wr16(m, object + 0x60u, r->d[2]);                /* 0x03FEF8 */
    wr16(m, object + 0x38u, r->d[2]);                /* 0x03FEFC */
    wr16(m, object + 0x6Au, 0u);                     /* 0x03FF00 */
    wr16(m, object + 0x62u, 0u);                     /* 0x03FF04 */
    wr16(m, object + 0x76u, 0u);                     /* 0x03FF08 */
    r->d[2] = 0x8100u;                               /* 0x03FF0C */
    wr32(m, object + 0x10u, r->d[2]);                /* 0x03FF12 */
    r->d[0] = 0x1000u;                               /* 0x03FF16 */
    r->d[1] = 0x1000u;                               /* 0x03FF1C */
    wr32(m, object + 0x28u, r->d[0]);                /* 0x03FF22 */
    wr32(m, object + 0x2Cu, r->d[1]);                /* 0x03FF26 */
    r->d[0] = 0u;                                    /* 0x03FF2A */
    wr32(m, object + 0x1Cu, r->d[0]);                /* 0x03FF2C */
    wr32(m, object + 0x20u, r->d[0]);                /* 0x03FF30 */
    wr16(m, object + 0x3Au, 0xFFFFu);                /* 0x03FF34 */
    wr32(m, object + 0x3Cu, 0u);                     /* 0x03FF3A */
    wr8(m, object + 0x6Cu, 0xFFu);                   /* 0x03FF3E */
    wr8(m, object + 0x6Du, 0u);                      /* 0x03FF42 */
    wr16(m, object + 0x88u, 0x40u);                  /* 0x03FF46 */
    wr16(m, object + 0x60u, 0x4000u);                /* 0x03FF4C */
    wr32(m, object + 4u, 0x0400D2u);                 /* 0x03FF52 */
    if (rd8(m, object + 0x41u) == 0u)               /* 0x03FF5A–0x03FF5E */
        return Gl_0400D2(m, r);
    wr32(m, object + 4u, 0x03FF70u);                 /* 0x03FF62 */
    wr16(m, object + 0x60u, 0xC000u);                /* 0x03FF6A */
    return approach(m, r);
}
