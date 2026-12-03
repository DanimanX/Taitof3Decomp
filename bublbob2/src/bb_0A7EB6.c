/* ROM 0x0A7EB6: advance enemy X by D7 if nonzero, or trigger jump via 0x01C16C and update +0x6C/+0x72. */
#include "bb_auto.h"

/* ROM 0x01C1A6: initialize the vertical movement state. */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6], saved_d0 = r->d[0];
    push_movem(m, r, 0x4001u);                         /* 0x01C1A6 */
    uint32_t enemy = rd32(m, sp + 10u);                /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));          /* 0x01C1B4 */
    push_long(m, r, enemy);                            /* 0x01C1BA */
    push_word(m, r, 2u);                               /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);                      /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au));    /* 0x01C1C8 */
    uint16_t direction = rd16(m, sp + 8u);             /* 0x01C1CE */
    wr8(m, enemy + 0x52u, (uint8_t)direction);         /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)direction);         /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                        /* 0x01C1DA */
    r->d[0] = saved_d0;                                /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                 /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: start the jump using the enemy's speed index (+0x4C). */
static int h_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    push_movem(m, r, 0x4003u);                         /* 0x01C16C */
    uint32_t enemy = rd32(m, sp + 6u);                 /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);             /* 0x01C174 */
    int16_t index = (int16_t)rd16(m, enemy + 0x4Cu);   /* 0x01C178 */
    uint32_t velocity = rd32(m, 0x0001BDACu + (uint32_t)(index * 4)); /* 0x01C17C */
    r->a[6] = enemy;
    r->d[0] = set_word(saved_d0, direction);
    r->d[1] = velocity;
    push_long(m, r, enemy);                            /* 0x01C184 */
    push_word(m, r, direction);                        /* 0x01C186 */
    push_long(m, r, velocity);                         /* 0x01C188 */
    push_long(m, r, 0x0001C18Eu);                      /* 0x01C18A */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                    /* 0x01C18E */
    push_long(m, r, enemy);                            /* 0x01C192 */
    push_word(m, r, 2u);                               /* 0x01C194 */
    push_long(m, r, 0x0001C19Cu);                      /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x01C19C */
    r->d[0] = saved_d0;                                /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                 /* 0x01C1A4 */
    return 0;
}

int Bb_0A7EB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (r->d[7] != 0u) {                               /* 0x0A7EB6-0x0A7EB8 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + r->d[7]); /* 0x0A7EBA */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x10u)); /* 0x0A7EBE */
        if (!(rd8(m, a6 + 0x71u) & 0x02u)) {           /* 0x0A7EC4-0x0A7ECA */
            wr8(m, a6 + 0x72u, 0u);                    /* 0x0A7ECC */
            wr8(m, a6 + 0x73u, 0u);                    /* 0x0A7ED0 */
        }
        r->a[7] += 4u;                                 /* 0x0A7ED4 rts */
        return 0;
    }
    if ((int8_t)rd8(m, a6 + 0x77u) >= 0x20) {          /* 0x0A7ED6-0x0A7EDC blt */
        uint8_t cnt = (uint8_t)(rd8(m, a6 + 0x72u) + 1u); /* 0x0A7EDE */
        wr8(m, a6 + 0x72u, cnt);
        if ((int8_t)cnt < 3) {                         /* 0x0A7EE2-0x0A7EE8 bge */
            push_long(m, r, a6);                       /* 0x0A7EEA */
            push_word(m, r, 0u);                       /* 0x0A7EEC */
            push_long(m, r, 0x000A7EF6u);              /* 0x0A7EF0 jsr $1c16c */
            if (h_01C16C(m, r) < 0)
                return -1;
            r->a[7] += 6u;                             /* 0x0A7EF6 */
            r->a[7] += 4u;                             /* 0x0A7EFA rts */
            return 0;
        }
    }
    wr8(m, a6 + 0x72u, 0u);                            /* 0x0A7EFC */
    uint16_t dir;
    uint32_t ret_pc;
    if (rd8(m, a6 + 0x03u) & 0x01u) {                  /* 0x0A7F00-0x0A7F06 */
        dir = 0xFFFFu;                                 /* 0x0A7F0A */
        ret_pc = 0x000A7F14u;
    } else {
        dir = 1u;                                      /* 0x0A7F28 */
        ret_pc = 0x000A7F32u;
    }
    push_long(m, r, a6);                               /* 0x0A7F08 / 0x0A7F26 */
    push_word(m, r, dir);
    push_long(m, r, ret_pc);                           /* 0x0A7F0E / 0x0A7F2C jsr $1c16c */
    if (h_01C16C(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x0A7F14 / 0x0A7F32 */
    if (rd8(m, a6 + 0x65u) & 0x80u)                    /* 0x0A7F18-0x0A7F1E / 0x0A7F36-0x0A7F3C */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0A7F20 / 0x0A7F3E */
    r->a[7] += 4u;                                     /* 0x0A7F24 / 0x0A7F42 rts */
    return 0;
}
