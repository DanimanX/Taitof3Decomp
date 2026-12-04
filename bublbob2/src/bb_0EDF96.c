/* ROM 0x0EDF96: convert an array of packed HSV colors into RGB longs. */
#include "bb_auto.h"

/* ROM 0x0EE066: interpolate a color component between D6 and 0x100. */
static int interpolate_component(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[7] = (uint32_t)(int32_t)(int16_t)r->d[7];            /* 0x0EE066 */
    r->d[3] = (r->d[4] >> 8) & 0xFFu;                      /* 0x0EE068 */
    r->d[7] = (uint32_t)((int32_t)r->d[7] * (int32_t)r->d[3]); /* 0x0EE06C */
    r->d[7] >>= 8;                                         /* 0x0EE06E */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + r->d[6])); /* 0x0EE070 */
    r->a[7] += 4u;                                         /* 0x0EE072 rts */
    return 0;
}

/* ROM 0x0EE074: apply the value byte to the three color components and pack RGB. */
static int pack_rgb(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[3] = r->d[4] & 0xFFu;                             /* 0x0EE074-0x0EE078 */
    r->d[0] = (uint32_t)((int16_t)r->d[0] * (int32_t)r->d[3]); /* 0x0EE07C */
    r->d[0] <<= 8;                                         /* 0x0EE07E */
    r->d[1] = (uint32_t)((int16_t)r->d[1] * (int32_t)r->d[3]); /* 0x0EE080 */
    r->d[2] = (uint32_t)((int16_t)r->d[2] * (int32_t)r->d[3]); /* 0x0EE082 */
    r->d[2] >>= 8;                                         /* 0x0EE084 */
    r->d[1] &= 0xFFFFFF00u;                                /* 0x0EE086 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);          /* 0x0EE08A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu);  /* 0x0EE08C */
    r->a[7] += 4u;                                         /* 0x0EE08E rts */
    return 0;
}

static int hsv_to_rgb(const f3mem_t *m, f3regs_t *r)
{
    uint32_t hue = (r->d[4] >> 16) & 0xFFFu;                /* 0x0EDFC4 */
    unsigned varying;
    uint32_t phase;
    uint32_t resume;

    r->d[0] = set_word(r->d[0], 0u);                       /* 0x0EDFBE */
    r->d[1] = set_word(r->d[1], 0u);                       /* 0x0EDFC0 */
    r->d[2] = set_word(r->d[2], 0u);                       /* 0x0EDFC2 */
    r->d[7] = hue;                                         /* 0x0EDFC4 */
    if (hue < 0x100u || hue >= 0x500u)                    /* 0x0EDFC8-0x0EDFD8 */
        r->d[0] = set_word(r->d[0], 0x100u);              /* 0x0EDFDA */
    else if (hue < 0x300u)
        r->d[1] = set_word(r->d[1], 0x100u);              /* 0x0EDFE0 */
    else
        r->d[2] = set_word(r->d[2], 0x100u);              /* 0x0EDFE6 */

    r->d[5] = (r->d[4] >> 8) & 0xFFu;                     /* 0x0EDFEE */
    r->d[6] = set_word(r->d[6], (uint16_t)(0x100u - r->d[5])); /* 0x0EDFEA-0x0EDFF2 */
    if (hue < 0x200u)                                     /* 0x0EDFF4-0x0EDFF8 */
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[6]);    /* 0x0EE004 */
    else if (hue < 0x400u)                                /* 0x0EDFFA-0x0EDFFE */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);    /* 0x0EE008 */
    else
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);    /* 0x0EE000 */

    if (hue < 0x100u) {                                   /* 0x0EE00A-0x0EE00E */
        phase = hue;
        varying = 1u;
        resume = 0x0EE036u;                               /* 0x0EE034-0x0EE038 */
    } else if (hue < 0x200u) {                            /* 0x0EE010-0x0EE014 */
        phase = 0x200u - hue;                             /* 0x0EE03A-0x0EE03C */
        varying = 0u;
        resume = 0x0EE042u;                               /* 0x0EE040-0x0EE044 */
    } else if (hue < 0x300u) {                            /* 0x0EE016-0x0EE01A */
        phase = hue - 0x200u;                             /* 0x0EE046 */
        varying = 2u;
        resume = 0x0EE04Cu;                               /* 0x0EE04A-0x0EE04E */
    } else if (hue < 0x400u) {                            /* 0x0EE01C-0x0EE020 */
        phase = 0x400u - hue;                             /* 0x0EE050-0x0EE052 */
        varying = 1u;
        resume = 0x0EE058u;                               /* 0x0EE056-0x0EE05A */
    } else if (hue < 0x500u) {                            /* 0x0EE022-0x0EE026 */
        phase = hue - 0x400u;                             /* 0x0EE05C */
        varying = 0u;
        resume = 0x0EE062u;                               /* 0x0EE060-0x0EE064 */
    } else {
        phase = 0x600u - hue;                             /* 0x0EE028-0x0EE02A */
        varying = 2u;
        resume = 0x0EE030u;                               /* 0x0EE02E-0x0EE032 */
    }
    r->d[7] = set_word(r->d[7], (uint16_t)phase);
    push_long(m, r, resume);
    interpolate_component(m, r);
    r->d[varying] = set_word(r->d[varying], (uint16_t)r->d[7]);
    return pack_rgb(m, r);                                 /* tail branch to 0x0EE074 */
}

int Bb_0EDF96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    push_movem(m, r, 0x02FEu);                             /* 0x0EDF96 movem.l D1-D7/A1 */
    uint32_t saved_sp = r->a[7];
    uint16_t count = rd16(m, frame + 0x0Cu);              /* 0x0EDF9A */

    if (count != 0u) {                                    /* 0x0EDF9E */
        r->d[7] = set_word(r->d[7], (uint16_t)(count - 1u)); /* 0x0EDFA0 */
        r->a[0] = rd32(m, frame + 0x12u);                  /* 0x0EDFA2 */
        r->a[1] = rd32(m, frame + 0x0Eu);                  /* 0x0EDFA6 */
        uint16_t remaining;
        do {
            push_word(m, r, (uint16_t)r->d[7]);            /* 0x0EDFAA */
            r->d[4] = rd32(m, r->a[0]);                    /* 0x0EDFAC */
            r->a[0] += 4u;
            push_long(m, r, 0x0EDFB0u);                   /* 0x0EDFAE */
            hsv_to_rgb(m, r);
            wr32(m, r->a[1], r->d[0]);                     /* 0x0EDFB0 */
            r->a[1] += 4u;
            remaining = rd16(m, r->a[7]);         /* 0x0EDFB2 */
            r->a[7] += 2u;
            r->d[7] = set_word(r->d[7], (uint16_t)(remaining - 1u)); /* 0x0EDFB4 */
        } while (remaining != 0u);
    }
    for (unsigned i = 1; i <= 7u; ++i)                     /* 0x0EDFB8 movem.l */
        r->d[i] = rd32(m, saved_sp + 4u * (i - 1u));
    r->a[1] = rd32(m, saved_sp + 28u);
    r->a[7] = saved_sp + 36u;                             /* 0x0EDFBC rts */
    return 0;
}
