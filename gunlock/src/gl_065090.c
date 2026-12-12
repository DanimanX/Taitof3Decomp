/* ROM 0x065090: Direction table followed by the timed type-0x26 spawner at 0x0650B0. */
#include "gl_auto.h"

/* DATA 0x065090-0x0650AF: indexed by 0x064C80/0x064C90 and 0x064F48/0x064F58.
 * The dispatch table entry at 0x0392AC points to 0x0650B0. */

/* ROM 0x03A3B8: Alternate the search direction in the 48-slot object bank. */
static void spawn(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                           /* 0x03A3B8 */
    uint32_t flag = r->a[5] + 0x6209u;
    uint8_t dir = ~rd8(m, flag);                        /* 0x03A3BA */
    wr8(m, flag, dir);
    for (unsigned i = 0; i < 48; ++i) {                 /* 0x03A3BE..0x03A3D2, 0x03A3DE..0x03A3F0 */
        uint32_t a = 0x414208u + ((dir & 128u) ? 47u - i : i) * 0x180u;
        if (rd16(m, a)) continue;
        r->a[1] = a;
        wr16(m, a, r->d[3]);                            /* 0x03A3FC */
        wr32(m, a + 4, rd32(m, 0x03904Cu + 4u * (int16_t)r->d[3])); /* 0x03A3FE */
        for (unsigned j = 0; j < 3; ++j)                /* 0x03A406 */
            wr32(m, a + 8 + 4*j, r->d[j]);
        wr32(m, a + 0x40, r->d[4]);                     /* 0x03A40C */
        wr32(m, a + 0x3C, 0);                           /* 0x03A410 */
        wr16(m, a + 0x34, 0);                           /* 0x03A414 */
        wr16(m, a + 0x3A, 0);                           /* 0x03A418 */
        wr16(m, a + 0x24, 0x7FF);                       /* 0x03A41C */
        wr16(m, a + 0x26, 0x7FF);                       /* 0x03A422 */
        goto done;
    }
    r->a[1] = 0;                                       /* 0x03A3D6..0x03A3DC, 0x03A3F4..0x03A3FA */
done:
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428..0x03A42C */
    r->a[7] += 8u;
}

/* ROM 0x03A8F0: Select the nearest enabled player. */
static int player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[5] - 0x34ECu;
    uint8_t mask = rd8(m, p - 2);                       /* 0x03A8F0 */
    r->d[4] = (r->d[4] & ~255u) | mask;
    if (mask & 2u) {                                   /* 0x03A8F4..0x03A8FA */
        if (!(mask & 1u)) {                            /* 0x03A8FC, 0x03A900 */
            p += 0x100u;
        } else {
            push_long(m, r, r->d[1]);                   /* 0x03A902 */
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, p + 8u);                  /* 0x03A906 */
            r->d[3] = rd32(m, p + 12u);
            push_long(m, r, 0x03A912u);                 /* 0x03A90C */
            if (Gl_00B7B6(m, r) < 0) return -1;
            r->d[4] = set_word(r->d[4], r->d[1]);       /* 0x03A912 */
            r->d[0] = rd32(m, r->a[7]);                 /* 0x03A914 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, p + 0x108u);              /* 0x03A918 */
            r->d[3] = rd32(m, p + 0x10Cu);
            push_long(m, r, 0x03A924u);                 /* 0x03A91E */
            if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) /* 0x03A924, 0x03A926 */
                p += 0x100u;
            else
                r->d[1] = set_word(r->d[1], r->d[4]);   /* 0x03A928 */
        }
    }
    r->a[1] = p;                                       /* 0x03A92A, 0x03A930 */
    r->a[7] += 4u;                                     /* 0x03A92E, 0x03A934 */
    return 0;
}

/* ROM 0x03A790: Choose a spawn abscissa. The existing Gl_03A790 falls
 * through to 0x03A80E even for the early return at 0x03A7B4. */
static void spawn_x(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                           /* 0x03A790 */
    push_long(m, r, r->d[1]);
    uint32_t b = r->a[5], center = rd32(m, b - 0x2968u);
    uint32_t seed = rd16(m, b - 0x7F08u);
    r->d[0] = center + seed - (seed >> 3) - 0x7000u;   /* 0x03A794..0x03A7AA */
    uint8_t active = rd8(m, b - 0x34EEu);              /* 0x03A7AE, 0x03A7B2 */
    uint32_t x1 = rd32(m, b - 0x34E4u), x2 = rd32(m, b - 0x33E4u);
    seed &= 0x7FFFu;
    uint32_t offset = seed - (seed >> 2);
    if (active == 1 || active == 2) {                  /* 0x03A7BA..0x03A7C6 */
        uint32_t x = active == 1 ? x1 : x2;            /* 0x03A882..0x03A888 */
        if (x - r->d[0] + 0x2A00u <= 0x5400u)          /* 0x03A88C..0x03A89C */
            r->d[0] = center + offset + ((int32_t)(x - center) < 0 ?
                0x1000u : -0x7000u);                   /* 0x03A8A4..0x03A8E8 */
    } else if (active && (x1 - r->d[0] + 0x2A00u <= 0x5400u ||
                          x2 - r->d[0] + 0x2A00u <= 0x5400u)) { /* 0x03A7CA..0x03A7F0 */
        int16_t a = rd16(m, b - 0x34C8u), c = rd16(m, b - 0x33C8u);
        if ((a < 0) == (c < 0)) {                      /* 0x03A7F2..0x03A80A */
            r->d[0] = center + offset + (a < 0 ? 0x1000u : -0x7000u);
        } else {
            offset -= 0x3000u;                         /* 0x03A82A..0x03A840 */
            if ((uint16_t)(a + 56) <= 112 || (uint16_t)(c + 56) <= 112) /* 0x03A80E..0x03A828 */
                offset += (int32_t)offset < 0 ? 0x7000u : -0x7000u; /* 0x03A84A..0x03A880 */
            r->d[0] = center + offset;
        }
    }
    r->a[7] += 12u;                                    /* 0x03A7B4, 0x03A7B8 and equivalent returns */
}

int Gl_065090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[4], base = r->a[5];
    wr8(m, a + 0x42, rd8(m, a + 0x42) - 1u);           /* 0x0650B0 */
    for (;;) {
        r->d[4] = 0;                                   /* 0x0650B4 */
        if (!rd8(m, a + 0x42))                         /* 0x0650B6, 0x0650BA */
            r->d[4] = (uint32_t)rd8(m, a + 0x40) << 24; /* 0x0650BC..0x0650C2 */
        uint32_t x = base - 0x2968u;
        if (rd8(m, base - 0x7F07u) & 1u) {             /* 0x0650C4, 0x0650CA */
            r->d[6] = (rd32(m, base - 0x7F0Au) & 0x7FFFu) + 0x2100u; /* 0x0650CE..0x0650D8 */
            for (unsigned side = 0; side < 2; ++side) {
                r->d[5] = rd32(m, x) + (side ? -0x8000u : 0x8000u); /* 0x0650DE, 0x0650E2, 0x065104, 0x065108 */
                r->d[0] = r->d[5];                     /* 0x0650E8, 0x06510E */
                r->d[1] = r->d[6];                     /* 0x0650EA, 0x065110 */
                push_long(m, r, side ? 0x065118u : 0x0650F2u); /* 0x0650EC, 0x065112 */
                if (player(m, r) < 0) return -1;
                r->d[0] = r->d[5];                     /* 0x0650F2, 0x065118 */
                r->d[1] = r->d[6];                     /* 0x0650F4, 0x06511A */
                r->d[2] = rd32(m, r->a[1] + 8);         /* 0x0650F6, 0x06511C */
                r->d[3] = rd32(m, r->a[1] + 12);
                push_long(m, r, side ? 0x065128u : 0x065102u); /* 0x0650FC, 0x065122 */
                if (Gl_00B7B6(m, r) < 0) return -1;
                if (!side) r->d[7] = set_word(r->d[7], r->d[1]); /* 0x065102 */
            }
            int right = (uint16_t)r->d[7] >= (uint16_t)r->d[1]; /* 0x065128, 0x06512A */
            if ((uint16_t)r->d[right ? 7 : 1] > 0x80u) { /* 0x06512C, 0x065130, 0x065140, 0x065144 */
                r->d[0] = rd32(m, x) + (right ? 0x8000u : -0x8000u); /* 0x065132, 0x065136, 0x065146, 0x06514A */
                r->d[1] = r->d[6];                     /* 0x06513C, 0x065150 */
                goto emit;                             /* 0x06513E, 0x065152 */
            }
        }
        push_long(m, r, 0x06515Au);                     /* 0x065154 */
        spawn_x(m, r);
        r->d[1] = 0xB000u;                             /* 0x06515A */
emit:
        r->d[2] = 0;                                   /* 0x065160 */
        r->d[3] = set_word(r->d[3], 0x26);             /* 0x065162 */
        push_long(m, r, 0x06516Cu);                     /* 0x065166 */
        spawn(m, r);
        uint8_t left = rd8(m, a + 0x42) - 1u;           /* 0x06516C */
        wr8(m, a + 0x42, left);
        if (left & 128u) {                             /* 0x065170 */
            wr16(m, a, 0);                             /* 0x065172 */
            break;
        }
        r->d[0] = (uint16_t)(rd8(m, a + 0x43) - 1u);   /* 0x065176..0x06517C */
        if ((int16_t)r->d[0] < 0) continue;            /* 0x06517E */
        wr16(m, a + 0x34, r->d[0]);                    /* 0x065182 */
        wr32(m, a + 4, 0x0650B4u);                     /* 0x065186 */
        break;
    }
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;              /* 0x065174, 0x06518E */
    r->a[7] += 4u;
    return 0;
}
