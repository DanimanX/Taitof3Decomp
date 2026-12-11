/* ROM 0x0A61E8: queue sprite/overlay entries for active slot pairs (A2-0x1A/-0x18 and A2-0x1E/-0x1C) via 0x02C944 and 0x02CC44. */
#include "gl_auto.h"

static int queue_entry(const f3mem_t *m, f3regs_t *r, uint32_t ptr_off,
                       uint32_t cnt_off, uint32_t limit)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - ptr_off);                   /* 0x02C944 / 0x02CC44 */

    r->a[1] = a1;
    if (a1 >= limit) {                                     /* 0x02C948..0x02C94E (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - cnt_off, (uint16_t)(rd16(m, a5 - cnt_off) + 1u)); /* 0x02C950 / 0x02CC50 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8); /* 0x02C954..0x02C958 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);           /* 0x02C95A / 0x02CC5A */

    wr16(m, a1 + 0u, 0u);                                  /* 0x02C95C / 0x02CC5C */
    wr16(m, a1 + 2u, 0u);                                  /* 0x02C95E / 0x02CC5E */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);                   /* 0x02C960 / 0x02CC60 */
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);                   /* 0x02C962 / 0x02CC62 */
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);                   /* 0x02C964 / 0x02CC64 */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);                  /* 0x02C966 / 0x02CC66 */
    wr32(m, a1 + 12u, r->a[0]);                            /* 0x02C968 / 0x02CC68 */
    wr32(m, a1 + 16u, 0x00032542u);                        /* 0x02C96A / 0x02CC6A */
    a1 += 20u;
    r->a[1] = a1;
    wr32(m, a5 - ptr_off, a1);                             /* 0x02C970 / 0x02CC70 */
    r->a[7] += 4u;                                         /* 0x02C974 / 0x02CC74 rts */
    return 0;
}

/* ROM 0x02C944: append primary overlay entry at A5-0x1CC8. */
static int sub_02C944(const f3mem_t *m, f3regs_t *r)
{
    return queue_entry(m, r, 0x1CC8u, 0x1CC4u, 0x004065BEu);
}

/* ROM 0x02CC44: append secondary overlay entry at A5-0x1A42. */
static int sub_02CC44(const f3mem_t *m, f3regs_t *r)
{
    return queue_entry(m, r, 0x1A42u, 0x1A3Eu, 0x00406664u);
}

int Gl_0A61E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t v;

    v = rd32(m, a2 - 0x1Au);                               /* 0x0A61E8 */
    r->d[0] = v;
    if (v != 0u) {                                         /* 0x0A61EC */
        r->a[0] = 0x000C6FB6u;                             /* 0x0A61EE */
        r->d[0] = (uint32_t)((int32_t)(int16_t)rd16(m, a2 - 0x18u) << 8); /* 0x0A61F4..0x0A6200 */
        r->d[1] = (uint32_t)((int32_t)(int16_t)rd16(m, a2 - 0x1Au) << 8); /* 0x0A61F8..0x0A6202 */
        r->d[3] = set_word(r->d[3], 0x0120u);              /* 0x0A6204 */
        r->d[5] = 0u;                                      /* 0x0A6208 */
        push_long(m, r, 0x000A6210u);                      /* 0x0A620A jsr $2c944.l */
        if (sub_02C944(m, r) < 0)
            return -1;
        if ((rd8(m, a2 - 9u) & 0x08u) != 0u) {             /* 0x0A6210..0x0A6216 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 4u)); /* 0x0A6218 */
            r->d[0] <<= 8;                                 /* 0x0A621A */
            r->d[1] <<= 8;                                 /* 0x0A621C */
            r->d[5] = 1u;                                  /* 0x0A621E */
            push_long(m, r, 0x000A6226u);                  /* 0x0A6220 jsr $2cc44.l */
            if (sub_02CC44(m, r) < 0)
                return -1;
        }
    }

    v = rd32(m, a2 - 0x1Eu);                               /* 0x0A6226 */
    r->d[0] = v;
    if (v != 0u) {                                         /* 0x0A622A */
        r->a[0] = 0x000C6FC2u;                             /* 0x0A622C */
        r->d[0] = (uint32_t)((int32_t)(int16_t)rd16(m, a2 - 0x1Cu) << 8); /* 0x0A6232..0x0A623E */
        r->d[1] = (uint32_t)((int32_t)(int16_t)rd16(m, a2 - 0x1Eu) << 8); /* 0x0A6236..0x0A6240 */
        r->d[3] = set_word(r->d[3], 0x0120u);              /* 0x0A6242 */
        r->d[5] = 0u;                                      /* 0x0A6246 */
        push_long(m, r, 0x000A624Eu);                      /* 0x0A6248 jsr $2c944.l */
        if (sub_02C944(m, r) < 0)
            return -1;
        if ((rd8(m, a2 - 9u) & 0x08u) == 0u) {             /* 0x0A624E..0x0A6254 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 4u)); /* 0x0A6256 */
            r->d[0] <<= 8;                                 /* 0x0A6258 */
            r->d[1] <<= 8;                                 /* 0x0A625A */
            r->d[5] = 1u;                                  /* 0x0A625C */
            push_long(m, r, 0x000A6264u);                  /* 0x0A625E jsr $2cc44.l */
            if (sub_02CC44(m, r) < 0)
                return -1;
        }
    }

    r->a[7] += 4u;                                         /* 0x0A6264 rts */
    return 0;
}
