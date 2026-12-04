/* ROM 0x0DC082: follow the parent, orbit, and set the launch velocity on timeout. */
#include "bb_auto.h"

static int velocity(const f3mem_t *m, f3regs_t *r, uint16_t speed, uint32_t ret)
{
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x0DC13C, 0x0DC1B0 */
    push_word(m, r, speed);                     /* 0x0DC13E, 0x0DC1B2 */
    push_long(m, r, 0);                        /* 0x0DC142, 0x0DC1B6 */
    push_long(m, r, 0);                        /* 0x0DC148, 0x0DC1BC */
    push_long(m, r, ret);                      /* 0x0DC14E, 0x0DC1C2 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);           /* 0x0DC154, 0x0DC1C8 */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0DC158, 0x0DC1CC */
    r->a[7] += 12u;                            /* 0x0DC15A, 0x0DC1CE */
    return 0;
}

int Bb_0DC082(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint32_t saved_a0 = r->a[0], saved_a1 = r->a[1];
    uint32_t parent;
    int16_t x, y;
    uint16_t timer;

    push_movem(m, r, 0x0303u);                 /* 0x0DC082 */
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x40u); /* 0x0DC086 */
    parent = r->a[0] = rd32(m, enemy + 0x6Eu); /* 0x0DC08C */
    r->d[0] = rd32(m, parent + 6u);            /* 0x0DC090 */
    r->d[1] = rd32(m, parent + 0xAu);          /* 0x0DC094 */
    r->d[0] -= rd32(m, a5 + 0x6E98u);         /* 0x0DC098 */
    r->d[1] -= rd32(m, a5 + 0x6E9Cu);         /* 0x0DC09C */
    wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[0]); /* 0x0DC0A0 */
    wr32(m, enemy + 0xAu, rd32(m, enemy + 0xAu) + r->d[1]); /* 0x0DC0A4 */
    wr16(m, enemy + 0x16u, 6u);                /* 0x0DC0A8 */
    x = (int16_t)rd16(m, enemy + 6u);
    y = (int16_t)rd16(m, enemy + 0xAu);
    if (x <= -16 || x >= 0x150 || y <= -16 || y >= 0xF0 ||
        (rd8(m, enemy + 1u) & 3u)) {            /* 0x0DC0AE–0x0DC0DC */
        wr32(m, r->a[4], 0x0DC356u);           /* 0x0DC0DE */
        /* 0x0DC0F8–0x0DC104 compare two unequal constants. */
        if (rd8(m, a5 - 0x7E62u) || !rd8(m, a5 + 0x21Cu) ||
            rd8(m, a5 - 0x326Bu) == 2u) {      /* 0x0DC0E4–0x0DC0F6 */
            wr16(m, a5 - 0x32B4u, 0x8Fu);      /* 0x0DC106 */
            push_word(m, r, 0x8Fu);            /* 0x0DC10C */
            push_long(m, r, 0x0DC116u);        /* 0x0DC110 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0DC116 */
        }
        r->d[0] = rd8(m, enemy + 0x72u);       /* 0x0DC118–0x0DC11A */
        wr32(m, enemy + 0x26u, rd32(m, 0x0DC3E8u + 4u * r->d[0])); /* 0x0DC11E */
        wr32(m, enemy + 0x2Au, rd32(m, enemy + 0x26u)); /* 0x0DC128 */
        wr32(m, enemy + 0x2Eu, 0);             /* 0x0DC12E */
        goto done;                             /* 0x0DC132 */
    }

    r->d[0] = rd8(m, enemy + 0x64u);           /* 0x0DC136–0x0DC138 */
    if (velocity(m, r, 0x30u, 0x0DC154u) < 0)
        return -1;
    wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[0]); /* 0x0DC15E */
    wr32(m, enemy + 0xAu, rd32(m, enemy + 0xAu) + r->d[1]); /* 0x0DC162 */
    wr8(m, enemy + 0x64u, rd8(m, enemy + 0x64u) +
        (rd8(m, enemy + 0x65u) ? -1 : 1));      /* 0x0DC166–0x0DC172 */
    timer = (uint16_t)(rd16(m, enemy + 0x62u) - 1u);
    wr16(m, enemy + 0x62u, timer);              /* 0x0DC176 */
    if (timer & 0x8000u) {                      /* 0x0DC17A */
        wr32(m, r->a[4], 0x0DC1E6u);           /* 0x0DC17C */
        r->a[1] = rd32(m, parent + 0x7Cu);     /* 0x0DC182 */
        push_long(m, r, rd32(m, r->a[1] + 6u)); /* 0x0DC186 */
        push_long(m, r, rd32(m, r->a[1] + 0xAu)); /* 0x0DC18A */
        push_long(m, r, rd32(m, parent + 6u)); /* 0x0DC18E */
        push_long(m, r, rd32(m, parent + 0xAu)); /* 0x0DC192 */
        push_word(m, r, 0);                    /* 0x0DC196 */
        push_long(m, r, 0);                    /* 0x0DC19A */
        push_long(m, r, 0x0DC1A6u);            /* 0x0DC1A0 */
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x0DC1A6 */
        r->a[7] += 0x16u;                     /* 0x0DC1AA */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 8); /* 0x0DC1AE */
        if (velocity(m, r, 0x10u, 0x0DC1C8u) < 0)
            return -1;
        wr32(m, enemy + 0x66u, r->d[0]);        /* 0x0DC1D2 */
        wr32(m, enemy + 0x6Au, r->d[1]);        /* 0x0DC1D6 */
        wr8(m, enemy + 0xEu, 0xAAu);            /* 0x0DC1DA */
    }

done:
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;
    r->a[1] = saved_a1;                        /* 0x0DC1E0 */
    r->a[7] = sp + 4u;                         /* 0x0DC1E4 */
    return 0;
}
