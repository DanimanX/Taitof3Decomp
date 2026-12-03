/* ROM 0x0A7E04: check player 2 (0x4049C8) proximity and either set +0x6C = 5 or jump toward/away via 0x01C16C; returns 1/0 in D0.b. */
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

int Bb_0A7E04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a3 = 0x004049C8u;                         /* 0x0A7E04 */
    uint16_t d0, d1;

    r->a[3] = a3;
    if (rd8(m, a5 - 0x327Fu) != 2u) {                  /* 0x0A7E0A-0x0A7E10 */
        r->d[0] &= 0xFFFFFF00u;                        /* 0x0A7E12 clr.b d0 */
        r->a[7] += 4u;                                 /* 0x0A7E14 rts */
        return 0;
    }
    d0 = rd16(m, a3 + 0x0Au);                          /* 0x0A7E16 */
    d1 = (uint16_t)(rd16(m, a6 + 0x0Au) - d0);         /* 0x0A7E1A-0x0A7E1E */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d1 < 0) {                             /* 0x0A7E20 bge */
        d1 = (uint16_t)(0u - d1);                      /* 0x0A7E22 neg.w d1 */
        r->d[1] = set_word(r->d[1], d1);
        if ((int16_t)d1 > 0x20) {                      /* 0x0A7E24-0x0A7E28 ble */
            r->d[0] &= 0xFFFFFF00u;                    /* 0x0A7EB2 */
            r->a[7] += 4u;                             /* 0x0A7EB4 rts */
            return 0;
        }
    } else {
        r->d[1] = set_word(r->d[1], d1);
        if ((int16_t)d1 > 0x20) {                      /* 0x0A7E2E-0x0A7E32 ble */
            if ((int16_t)d1 > 0x40) {                  /* 0x0A7E34-0x0A7E38 ble */
                r->d[0] &= 0xFFFFFF00u;                /* 0x0A7EB2 */
                r->a[7] += 4u;                         /* 0x0A7EB4 rts */
                return 0;
            }
            d0 = rd16(m, a3 + 0x06u);                  /* 0x0A7E3C */
            d1 = (uint16_t)(rd16(m, a6 + 0x06u) - d0); /* 0x0A7E40-0x0A7E44 */
            if ((int16_t)d1 < 0)                       /* 0x0A7E46 bge */
                d1 = (uint16_t)(0u - d1);              /* 0x0A7E48 neg.w d1 */
            r->d[0] = set_word(r->d[0], d0);
            r->d[1] = set_word(r->d[1], d1);
            if ((int16_t)d1 > 0x10) {                  /* 0x0A7E4A-0x0A7E4E bgt */
                r->d[0] &= 0xFFFFFF00u;                /* 0x0A7EB2 */
                r->a[7] += 4u;                         /* 0x0A7EB4 rts */
                return 0;
            }
            wr8(m, a6 + 0x6Cu, 5u);                    /* 0x0A7E50 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;    /* 0x0A7E56 */
            r->a[7] += 4u;                             /* 0x0A7E5A rts */
            return 0;
        }
    }
    /* 0x0A7E5C */
    r->d[2] &= 0xFFFFFF00u;                            /* 0x0A7E5C clr.b d2 */
    d0 = rd16(m, a3 + 0x06u);                          /* 0x0A7E5E */
    d1 = (uint16_t)(rd16(m, a6 + 0x06u) - d0);         /* 0x0A7E62-0x0A7E66 */
    if ((int16_t)d1 < 0) {                             /* 0x0A7E68 bge */
        d1 = (uint16_t)(0u - d1);                      /* 0x0A7E6A neg.w d1 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | 1u;        /* 0x0A7E6C */
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)d1 > 0x20) {                          /* 0x0A7E70-0x0A7E74 bgt */
        r->d[0] &= 0xFFFFFF00u;                        /* 0x0A7EB2 */
        r->a[7] += 4u;                                 /* 0x0A7EB4 rts */
        return 0;
    }
    if ((uint8_t)r->d[2] == 0u) {                      /* 0x0A7E76-0x0A7E78 */
        push_long(m, r, a6);                           /* 0x0A7E7A */
        push_word(m, r, 0xFFFFu);                      /* 0x0A7E7C */
        push_long(m, r, 0x000A7E86u);                  /* 0x0A7E80 jsr $1c16c */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0A7E86 */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) | 0x01u)); /* 0x0A7E8A */
    } else {
        push_long(m, r, a6);                           /* 0x0A7E96 */
        push_word(m, r, 1u);                           /* 0x0A7E98 */
        push_long(m, r, 0x000A7EA2u);                  /* 0x0A7E9C jsr $1c16c */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0A7EA2 */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) & ~0x01u)); /* 0x0A7EA6 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 1u;            /* 0x0A7E90 / 0x0A7EAC */
    r->a[7] += 4u;                                     /* 0x0A7E94 / 0x0A7EB0 rts */
    return 0;
}
