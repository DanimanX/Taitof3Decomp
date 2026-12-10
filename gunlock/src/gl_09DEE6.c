/* ROM 0x09DEE6: Initialize the emitter and spawn type-specific particles while its countdown runs. */
#include "gl_auto.h"

/* ROM 0x03CDCE: Clear the eight particle slots. */
static int clear_particles(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x80u;                        /* 0x03CDCE */
    r->d[1] = 7u;                                     /* 0x03CDD2 */
    r->d[0] = 0u;                                     /* 0x03CDD4 */
    do {
        wr32(m, r->a[0], r->d[0]);                    /* 0x03CDD6 */
        r->a[0] += 0x20u;                             /* 0x03CDD8 */
        r->d[1] = set_word(r->d[1], r->d[1] - 1u);    /* 0x03CDDC */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                    /* 0x03CDE0 */
    return 0;
}

/* ROM 0x009E5E: Look up the signed component for the angle in D0.b. */
static int lookup_component(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                              /* 0x009E5E */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);     /* 0x009E62 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u * (uint16_t)r->d[0])); /* 0x009E66 */
    r->d[0] = (int16_t)r->d[0];                       /* 0x009E6A */
    r->a[7] += 4u;                                    /* 0x009E6C */
    return 0;
}

int Gl_09DEE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5];
    uint8_t type = rd8(m, object + 0x40u);
    int8_t mode = rd8(m, object + 0x6Cu);

    push_long(m, r, 0x09DEECu);                       /* 0x09DEE6 */
    clear_particles(m, r);
    if (type == 1u)                                  /* 0x09DEEC–0x09DEF2 */
        wr32(m, object + 0x1Cu, 0xFFFFFC00u);         /* 0x09DF1A */
    else {
        wr32(m, object + 0x1Cu, 0xFFFFF800u);         /* 0x09DEF4 */
        if (mode >= 0) {                             /* 0x09DEFC–0x09DF00 */
            wr32(m, object + 0x1Cu, 0xFFFFF400u);     /* 0x09DF02 */
            if (type != 0u)                          /* 0x09DF0A–0x09DF0E */
                wr32(m, object + 0x1Cu, 0xFFFFF000u); /* 0x09DF10 */
        }
    }
    wr32(m, object + 4u, 0x09DF2Au);                  /* 0x09DF22 */
    uint8_t timer = rd8(m, object + 0x41u);           /* 0x09DF2A */
    r->d[0] = timer;
    if (timer == 0u) {                               /* 0x09DF2E */
        wr32(m, object + 4u, 0x09DF78u);              /* 0x09DF70 */
        wr8(m, object + 0x41u, 0xFFu);               /* 0x09DF78 */
        if (rd16(m, globals - 0x7F62u) != 0u)        /* 0x09DF7C–0x09DF80 */
            goto paused;
        push_long(m, r, 0x09DF9Eu);                  /* 0x09DF98 */
        if (Gl_03CDE2(m, r) < 0)
            return -1;
        if (r->d[0] == 0u)                           /* 0x09DF9E */
            wr16(m, object, 0u);                      /* 0x09DFA2 */
        r->a[7] += 4u;                               /* 0x09DFA0, 0x09DFA4 */
        return 0;
    }
    r->d[0] = --timer;                               /* 0x09DF30 */
    wr8(m, object + 0x41u, timer);                   /* 0x09DF32 */
    if (rd16(m, globals - 0x7F62u) != 0u)            /* 0x09DF36–0x09DF3A */
        goto paused;
    if (mode < 0 || type != 0u) {                    /* 0x09DF3C–0x09DF48 */
        r->d[0] = rd8(m, object + 0x41u);            /* 0x09DF4C */
        r->d[0] &= 2u;                               /* 0x09DF50 */
        if (r->d[0] != 0u)                           /* 0x09DF54 */
            goto done;
    }

    uint32_t parent = rd32(m, object + 0x28u);        /* 0x09DFA8 */
    r->a[3] = parent;
    if (mode >= 0) {                                 /* 0x09DFAC–0x09DFB2 */
        if (rd8(m, globals - (mode == 0 ? 0x5D1Au : 0x5D18u)) == 0u /* 0x09DFB4–0x09DFC0 */
            || (int8_t)rd8(m, parent + 0x29u) >= 1) /* 0x09DFC2–0x09DFC8 */
            goto done;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, object + 0x42u); /* 0x09DFCA */
    push_long(m, r, 0x09DFD4u);                       /* 0x09DFCE */
    lookup_component(m, r);
    r->d[0] = (int32_t)r->d[0] >> 5;                 /* 0x09DFD4 */
    r->d[3] = r->d[0];                                /* 0x09DFD6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, object + 0x43u); /* 0x09DFD8 */
    wr8(m, object + 0x42u, rd8(m, object + 0x42u) + r->d[0]); /* 0x09DFDC */
    r->d[0] = set_word(r->d[0], rd16(m, object + 2u)); /* 0x09DFE0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 31u);      /* 0x09DFE4 */
    unsigned rotation = r->d[0] & 31u;
    r->d[7] = rd32(m, globals - 0x7F0Au);            /* 0x09DFE8 */
    r->d[7] = (r->d[7] >> rotation) | (r->d[7] << ((32u - rotation) & 31u)); /* 0x09DFEC */
    if (mode < 0) {                                  /* 0x09DFEE–0x09DFF2 */
        r->d[5] = 0u;                                /* 0x09E006 */
        r->d[2] = rd32(m, parent + 0x10u);            /* 0x09E008 */
        r->d[2] += rd32(m, object + 0x68u);           /* 0x09E00C */
    } else {
        r->d[5] = rd32(m, globals - 0x2950u);         /* 0x09DFF4 */
        r->d[5] = 0u - r->d[5];                      /* 0x09DFF8 */
        r->d[2] = rd32(m, globals - 0x4314u);         /* 0x09DFFA */
        r->d[0] = r->d[3];                            /* 0x09DFFE */
        r->d[0] = (int32_t)r->d[0] >> 1;             /* 0x09E000 */
        r->d[3] += r->d[0];                           /* 0x09E002 */
    }
    /* 0x09E010–0x09E01E select the particle geometry. */
    uint32_t random = r->d[7];
    r->d[0] = random >> 16;                           /* 0x09E022–0x09E024, 0x09E07A–0x09E07C, 0x09E0C4–0x09E0C6 */
    r->d[0] &= type == 2u ? 0xFFFu : 0x1FFFu;       /* 0x09E026, 0x09E07E, 0x09E0C8 */
    r->d[0] -= type == 2u ? 0x7FFu : 0xFFFu;        /* 0x09E02C, 0x09E084, 0x09E0CE */
    r->d[0] += rd32(m, parent + 8u);                  /* 0x09E032, 0x09E08A, 0x09E0D4 */
    r->d[0] += rd32(m, object + 0x60u);              /* 0x09E036, 0x09E08E, 0x09E0D8 */
    r->d[1] = random & 0xFFFu;                       /* 0x09E03A–0x09E03C, 0x09E092–0x09E094, 0x09E0DC–0x09E0DE */
    r->d[1] -= 0x7FFu;                                /* 0x09E042, 0x09E09A, 0x09E0E4 */
    r->d[1] += rd32(m, parent + 12u);                 /* 0x09E048, 0x09E0A0, 0x09E0EA */
    r->d[1] += rd32(m, object + 0x64u);              /* 0x09E04C, 0x09E0A4, 0x09E0EE */
    r->d[7] = type == 2u ? 0xFFFFFD00u : 0xFFFFFE00u; /* 0x09E050, 0x09E0A8, 0x09E0F2 */
    r->d[4] = rd32(m, object + 0x1Cu);               /* 0x09E056, 0x09E0AE, 0x09E0F8 */
    r->d[7] -= r->d[4];                               /* 0x09E05A, 0x09E0B2, 0x09E0FC */
    r->d[7] = (int32_t)r->d[7] >> (type == 2u ? 4 : 3); /* 0x09E05C, 0x09E0B4, 0x09E0FE */
    r->d[4] += r->d[7];                               /* 0x09E05E, 0x09E0B6, 0x09E100 */
    wr32(m, object + 0x1Cu, r->d[4]);                /* 0x09E060, 0x09E0B8, 0x09E102 */
    if (type == 1u || type == 2u)                    /* 0x09E0BC, 0x09E106 */
        r->d[6] = 6u;
    else                                            /* 0x09E064–0x09E072 */
        r->d[6] = mode < 0 ? 7u : 8u;
    return Gl_03CDFC(m, r);                          /* 0x09E06C, 0x09E074, 0x09E0BE, 0x09E108 */

paused:
    r->d[0] = rd32(m, rd32(m, object + 0x28u) + 0x10u); /* 0x09DF5A, 0x09DF82 */
    r->d[0] += rd32(m, object + 0x68u);              /* 0x09DF62, 0x09DF8A */
    r->d[1] = set_word(r->d[1], 0x80u);              /* 0x09DF66, 0x09DF8E */
    return Gl_03D044(m, r);                          /* 0x09DF6A, 0x09DF92 */

done:
    r->a[7] += 4u;                                  /* 0x09DF58, 0x09DFA6 */
    return 0;
}
