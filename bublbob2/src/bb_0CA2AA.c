/* ROM 0x0CA2AA: if +0x72 is set, trigger jump via 0x01C16C (direction -1 if +0x66 != 0 else 1) and clear +0x72. */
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

int Bb_0CA2AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x72u) != 0u) {                    /* 0x0CA2AA-0x0CA2AE */
        push_long(m, r, a6);                           /* 0x0CA2B0 */
        push_word(m, r, rd8(m, a6 + 0x66u) != 0u ? 0xFFFFu : 1u); /* 0x0CA2B2-0x0CA2BE */
        push_long(m, r, 0x000CA2C8u);                  /* 0x0CA2C2 jsr $1c16c */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0CA2C8 */
        wr8(m, a6 + 0x72u, 0u);                        /* 0x0CA2CC */
    }
    r->a[7] += 4u;                                     /* 0x0CA2D0 rts */
    return 0;
}
