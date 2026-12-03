/* ROM 0x0D4F38: initialize the enemy after acquiring its graphics slot. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached graphics slot or report exhausted slots. */
static int acquire_graphics(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    int16_t key = (int16_t)rd16(m, sp + 4u);              /* 0x01BC70–0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)key); /* 0x01BC78 */
    if (slot != 0u) {                                   /* 0x01BC7E / 0x01BCCA */
        wr16(m, sp + 4u, (r->d[2] & 0xFF00u) | slot);
    } else {
        uint8_t count = rd8(m, a5 + 0x32Au);             /* 0x01BC80–0x01BC8A */
        if ((uint8_t)(count - 8u) & 0x80u)
            return -1;                                  /* 0x01BC8C–0x01BCC8 (Line-A, no capture reaches it yet) */
        wr16(m, sp + 4u, 0u);                            /* 0x01BCD0 */
    }
    r->a[7] = sp + 4u;                                   /* 0x01BCD6–0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: load two timers from cycling tables. */
static void load_timers(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t table[] = {0x0C94F4u, 0x0C951Eu};
    uint32_t a5 = r->a[5], enemy = r->a[6];

    for (unsigned i = 0; i < 2u; ++i) {
        uint32_t counter = a5 + 0x6EC8u + i;
        uint8_t index = rd8(m, counter);
        if ((int8_t)index > 0x14)                        /* 0x0C95B2–0x0C95C6 */
            index = 0;
        uint16_t timer = rd16(m, table[i] + 2u * index); /* 0x0C95CA–0x0C95D6 / 0x0C95E4–0x0C95F0 */
        if (timer & 0x0080u) {                           /* 0x0C95D8–0x0C95DC / 0x0C95F2–0x0C95F6 */
            index = 0;
            timer = rd16(m, table[i]);
        }
        wr16(m, enemy + 0x7Au - 2u * i, timer);          /* 0x0C95E0 / 0x0C95FA */
        wr8(m, counter, (uint8_t)(index + 1u));           /* 0x0C95FE–0x0C9602 */
    }
    r->a[7] += 4u;                                       /* 0x0C9606–0x0C960A */
}

int Bb_0D4F38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];

    r->a[7] -= 8u;                                       /* 0x0D4F38 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_d1);
    r->a[7] -= 6u;                                       /* 0x0D4F3C–0x0D4F40 */
    wr32(m, r->a[7] + 2u, 0x0D5036u);
    wr16(m, r->a[7], 0x0Bu);
    push_long(m, r, 0x0D4F4Au);                         /* 0x0D4F44 */
    if (acquire_graphics(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                    /* 0x0D4F4A */
    r->a[7] += 6u;                                       /* 0x0D4F4C */
    if (slot == 0u) {                                    /* 0x0D4F50–0x0D4F58 */
        wr32(m, enemy, 0u);
    } else {
        wr8(m, enemy + 0x0Eu, (uint8_t)slot);            /* 0x0D4F5C */
        wr8(m, enemy + 0x5Eu, (uint8_t)slot);            /* 0x0D4F60 */
        wr16(m, enemy + 4u, 0x14u);                      /* 0x0D4F64 */
        wr16(m, enemy + 0x10u, 0u);                      /* 0x0D4F6A */
        uint16_t sequence = rd16(m, a5 + 0x6E7Au);      /* 0x0D4F7C–0x0D4F80 */
        wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0D4F70 / 0x0D4F84 */
        wr16(m, enemy + 0x18u, 0x8081u);                 /* 0x0D4F76 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u)); /* 0x0D4F88 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (sequence & 0x3Fu);
        push_long(m, r, 0x0D4F92u);                     /* 0x0D4F8C */
        load_timers(m, r);

        wr16(m, enemy + 0x76u, 0u);                      /* 0x0D4F92 */
        wr16(m, enemy + 0x62u, 0u);                      /* 0x0D4F9A / 0x0D4FD6 */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D4F9E / 0x0D4FDA */
        wr8(m, enemy + 0x65u, 0x40u);                    /* 0x0D4FA2 / 0x0D4FDE */
        wr8(m, enemy + 0x67u, 0u);                       /* 0x0D4FAA / 0x0D4FD0 */
        wr8(m, enemy + 0x68u, 0x10u);                    /* 0x0D4FAE / 0x0D4FE4 */
        wr16(m, enemy + 0x69u, 0u);                      /* 0x0D4FB2 / 0x0D4FB6 / 0x0D4FEA / 0x0D4FEE */
        wr8(m, enemy + 0x6Bu, 0u);                       /* 0x0D4FBA */
        wr8(m, enemy + 0x6Cu, 0u);                       /* 0x0D4FBE / 0x0D4FF2 */
        wr8(m, enemy + 0x6Du, 0u);                       /* 0x0D4FC2 */
        wr8(m, enemy + 0x6Fu, 0u);                       /* 0x0D4FC6 */
        wr16(m, enemy + 0x70u, 0x1Eu);                   /* 0x0D4FCA */
        uint16_t timer = rd16(m, enemy + 0x7Au);         /* 0x0D4FF6 / 0x0D5000 */
        wr16(m, enemy + 0x60u, (uint16_t)(timer << 2));  /* 0x0D4F96 / 0x0D4FFA–0x0D4FFC */
        wr16(m, enemy + 0x72u, timer >> 1);               /* 0x0D5004–0x0D5006 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (timer >> 1);
        uint8_t direction = (rd8(m, enemy) >> 1) & 1u;    /* 0x0D4FA6 / 0x0D500A–0x0D5014 */
        wr8(m, enemy + 0x66u, direction);
        wr8(m, enemy + 0x6Eu, direction);                 /* 0x0D501A */
        r->a[7] -= 6u;                                   /* 0x0D5020–0x0D5022 */
        wr32(m, r->a[7] + 2u, enemy);
        wr16(m, r->a[7], 1u);
        push_long(m, r, 0x0D502Cu);                      /* 0x0D5026 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0D502C */
    }
    r->d[0] = saved_d0;                                  /* 0x0D5030 */
    r->d[1] = saved_d1;
    r->a[7] = sp + 4u;                                   /* 0x0D5034 */
    return 0;
}
